# Fentanyl SDK: «нативно, а не скрипт». Сводный дизайн покрытия, типизации, сахара, fn:: и CRT

Документ собран из пяти углов анализа: coverage, typing, native-sugar, fn-stl и crt-runtime. Все поправки критиков (`review.fix`) учтены. P0 из `docs/sdk_improvement_plan.md` здесь считается предпосылкой и повторно не описывается. Если что-то уже есть в коде, рядом стоит пометка **есть** с местом в коде.

---

## 1. Идея в одном абзаце

«Нативно» означает, что автор плагина работает с **кодогенерированным зеркалом движка**, а не со строками и verb'ами. На каждый schema-класс есть 8-байтный view (`schema::client::C_DOTA_BaseNPC`), на каждое protobuf-сообщение есть `proto::View<M>`, у каждой абилки, модификатора, события, ордера и convar есть свой тип. Принадлежность поля классу, тип цели каста, наличие спешла и обязательные аргументы ордера проверяет компилятор. Поверх зеркала лежат **сильные типы** (Distance, Duration, Speed, Mana, GameTime, PlayerId…) и **сахар без макросов**: корутины `dota::Task`, designated init, consteval-формат, концепты. Каждая конструкция **прозрачно разворачивается** в low-слой: один verb из `DOTA_SDK_API_TABLE(X)` по compile-time FNV-хэшу, без RTTI, исключений и аллокаций. Поэтому один и тот же исходник собирается и как Direct DLL, и как CRT-free COFF `.obj`. Офсеты и слоты в плагин не попадают: их разрешает хост через SchemaSystem и паттерны. Если после патча что-то сломалось, загрузчик выдаёт отчёт, а не правдоподобный ноль.

Три слоя не меняются:
- **L0** — verb'ы 1:1 и `RawAbility()`, `FromRaw()`, `Unsafe*`;
- **core** — сгенерированные view и обёртки;
- **high** — opt-in сахар: `Behavior()`, `WaitFor`, `log::`, `Sampled`.

---

## 2. Как выглядит код автора

### 2.1 Целевой плагин (Lion)

```cpp
#include <dota/script.hpp>
#include <dota/schema/client/C_DOTA_BaseNPC.hpp>     // COV-12: шард на класс, а не schema_fields.gen.hpp на 4.8 МБ

using namespace dota;

struct LionCfg {                                       // RT-09 (этап 2): Persist<LionCfg> -> KV, устойчив к новым полям
  Distance finger_pad = 150_u;                         // есть: consteval-литералы, units.hpp:265-284
  Duration react      = 120_ms;
  bool     use_hex    = true;
};

class LionAI {
public:
  // ST-04: обработчик по типу события. ev::NpcSpawnd -> undeclared identifier
  void On(const ev::NpcSpawned& e) {                   // ← fold по fn::TypeList<ev::...> -> SubscribeTrackedHook(E::kTopic, thunk<E>)
    if (auto c = e.unit.As<schema::client::C_DOTA_Unit_Courier>())   // ← Schema_IsA(h, kMod, kHash): хэш compile-time, иерархию проверяет хост
      log::debug("courier {}", c->m_nCourierState());  // ← FmtLoc consteval + Log_Write(level, "file:line msg")
  }

  // PX-05: coroutine-first вход. Автопривязка через DOTA_HERO_SCRIPT, рестарт после респауна, Cancel() до delete obj
  Task<> Behavior(heroes::Lion me) {
    for (;;) {
      auto foe = co_await WaitFor([&] {                // ← SetWaitPredicate: лямбда переоценивается каждый тик
        return World::Heroes().EnemiesOf(me).Alive()   // PX-01: &&-перегрузки возвращают значение, висячей ссылки нет
               .InRadiusOf(me, me.FingerOfDeath().CastRange() + cfg_.finger_pad)   // ST-08: CastRange() -> Distance
               .LowestEffectiveHP(DamageType::Magical);   // есть: query.hpp:259 -> fn::Option<CHero>
      }, 10_s);                                        // по таймауту fn::Option пуст
      if (!foe) continue;
      co_await Combo(me, *foe);
    }
  }

private:
  Task<> Combo(heroes::Lion me, CHero foe) {
    profiler::ScopedZone z;                            // PX-07/RT-07: source_location, без DOTA_ZONE_*
    auto s = foe.Schema();                             // COV-1: view по значению (8 байт), а не ссылка на память движка
    if (s.m_bIsIllusion()) co_return;                  // ← Schema_ReadField(h, hash(C_DOTA_BaseNPC), hash(m_bIsIllusion)), SEH на хосте
    // s.m_flDuration();                               // ошибка компиляции: такого поля нет у C_DOTA_BaseNPC и его предков

    if (cfg_.use_hex && !foe.HasBuff<buffs::Modifier_LionVoodoo>()) {   // есть: entities.hpp:1777
      auto hex = co_await me.Voodoo().CastOn(foe);     // PX-02: Submit сразу, co_await ждёт фазу/КД; Result<CastDone, CastError>
      if (!hex) { log::warn("hex: {}", hex.Error()); co_return; }       // Vetoed | Interrupted | Timeout
    }
    // me.ToHellAndBack().Cast(foe);                   // ST-03: ошибки нет — Cast у базы protected, у CPassiveAbility его нет
    // me.Voodoo().StunDuration();                     // ST-09: no member (нулевые заглушки больше не генерируются)

    co_await NextTick;                                 // ← inline constexpr WaitTicks NextTick{1}
    const Duration eta = me.DistanceTo(foe) / me.Impale().Speed();   // ST-07/PX-03: Distance / Speed -> Duration
    auto spike = me.Impale().CastAt(foe.Pos(), {.fast = true});      // PX-04: OrderOpts -> OrderBuilder -> Orders_SubmitTagged
    if (!spike) co_return;                                           // [[nodiscard]] Result<OrderReceipt, OrderError>
    co_await (eta + me.Impale().CastPoint());          // ← await_transform(Duration) -> WaitDuration (есть: async.hpp:329)

    if (!co_await WaitUntil{[&] { return foe.IsStunned(); }, 0.5_s}) co_return;   // таймаут явный, не магические 5.0f
    if (auto stun = foe.GetBuff<buffs::Modifier_Stunned>())          // есть: GetBuff, entities.hpp:1784
      log::debug("stun left {}", stun->Remaining());                 // есть: Remaining() -> Duration, entities.hpp:764

    const Damage dmg = me.FingerOfDeath().DamageValue();             // ST-11: текущий уровень, без lvl = -1
    if (foe.EffectiveHP(DamageType::Magical) <= dmg)
      co_await me.FingerOfDeath().CastOn(foe);         // ST-06 (P2): только для TEAM_ENEMY параметр станет Enemy<CNPC>
  }

  LionCfg cfg_;
  ScopedHook hp_watch_ = netvar::OnChanged<schema::client::C_BaseEntity::F::m_iHealth>(   // COV-13 (P3): ScopedHook, а не fn::Defer
      [](CNPC u, int32_t old_v, int32_t new_v) { /* ... */ });
};
DOTA_HERO_SCRIPT(LionAI, heroes::Lion)
```

Во что это разворачивается в целом. Ни одного строкового вызова, ни одного офсета, ни одного `throw`/`typeid`. Внешние символы те же, что у `dota::Task` сейчас, плюс `memcpy`. Каждая строка выше отображается на verb из X-реестра: `Schema_ReadField`, `Schema_IsA`, `Orders_SubmitTagged`, `Log_Write`, `Hook_Subscribe`.

### 2.2 Три коротких «до/после»

**(а) Поле схемы.** Было: имя без класса, тип угадан. Стало: класс проверен, тип из IR.
```cpp
// до
int32_t fx  = abil.ReadField<int32_t>(schema::FieldId::m_nFXIndex);
Handle owner = npc.Field<FieldId::m_hOwnerEntity>();          // Handle без типа цели
// после
auto s = npc.Schema();                                         // schema::client::C_DOTA_BaseNPC
CHandle<schema::client::C_BaseEntity> o = s.m_hOwnerEntity();  // 4-байтный POD
if (auto e = o.Get()) ...                                      // fn::Option<View>
for (auto h : s.m_vecAbilities()) ...                          // UtlVectorView<CHandle<C_DOTABaseAbility>>, не BLOB 24
```

**(б) Ордер.** Было: хвост из bool. Стало: designated init и `Required<T>`.
```cpp
// до
march.CastPosition(pos, false, false, true);
orders::CastTarget(me, voo, foe, tag, prio, 0.05f, true);     // orders_issue.gen.hpp:116, возвращает bool
// после
orders::Submit(orders::CastTargetOrder{.issuer = me, .ability = voo, .target = foe, .queue = true});
// пропустили .target -> Required<CNPC>() = delete -> ошибка компиляции
```

**(в) Лог.** Было: 3–4 строки на сообщение и unchecked printf. Стало: одна строка с проверкой формата.
```cpp
// до
fn::StrBuf<128> msg; msg << "near: " << static_cast<uint32_t>(n); Log::Info(msg.View());
char b[64]; std::snprintf(b, 64, "TINKER [%s] | MP: %.0f", kStateNames[size_t(fsm_)], me.Mana());
// после
log::info("near: {} r={}", n, cfg_.max_range);                // Distance -> "1200u" через ADL FnFormat
log::info("TINKER [{}] | MP: {:.0}", fsm_, me.Mana());        // число {} != sizeof...(A) -> ошибка компиляции
```

---

## 3. Покрытие движка

### 3.1 Что генерировать и откуда

Один вход для генератора: **GameIR** (COV-3 = реализация G-L-01 вместе с P3-B2 плана, не отдельный пункт). `codegen-rs --ir <sharded IR> --emit all`. Каждый эмиттер — чистая функция `&GameIr -> Vec<(Path,String)>`. CUE остаётся только для курируемого слоя: алиасы, исключения, пины.

| Домен | Источник | Что генерируется | Статус сейчас | Пункт |
|---|---|---|---|---|
| Schema-классы (7301 client) | fenv-ir `classes`/`fields` | `schema::<mod>::<Class>` — 8-байтный value-view с наследованием по parent-цепочке; аксессоры с class-квалифицированным хэшем; `ClassInfo<T>{kMod,kHash,Parent}`; `enum class schema::ClassId`; `CHandle<T>`, `UtlVectorView<T>`; field-теги `F::m_x` | FieldId по имени без класса (schema_fields.gen.hpp:12), 369 конфликтов типов, BLOB 24, internal-sdk только для DIRECT | COV-1 + COV-6 + ST-02 + PX-06 + ST-10 — **один генератор** |
| Иерархия для IsA | живая схема в хосте | ничего, проверяет хост | **есть**: Schema_IsA по `ancestor_hashes` (schema_bridge_abi_entities.cpp:411-456) | ST-02: только `IsA(ClassId)`, строковый `IsA` → `[[deprecated]]` |
| Protobuf (3124 сообщения) | fenv-ir `wire` FileDescriptorProto | `proto::View<M>` (скан полей в рантайме), `proto::Writer<M>`, `kMsgId<M>` по правилу плюс CUE-исключения | только номера полей; `Hash(__FUNCSIG__)` fallback (net.hpp:19-27) | COV-5 |
| Game events (276) | gameevents | payload-view; `ev::*` POD с `kTopic` и `fn::TypeList` | **есть** payload и `ListenAs` (events.hpp:327) | ST-04 (=G-T-03) |
| KV абилок/героев/предметов | VPK KV | классы, спешлы, `kSpecials[]`, AbilityUnitTargetTeam/Type/Flags | **есть** классы и спешлы (lion.gen.hpp); нет target team/type (game_database.gen.hpp:88-117) | ST-09, ST-06 |
| Модификаторы | schema CDOTA_Buff, entities_roles, CUE-пины | `kRoles`; `using AbilityT` только при однозначном префиксе или пине | **есть** `GetBuff<>`, `Remaining()` | COV-10 |
| ConVar | fenv-ir `convars` (client-видимые) | `ConVarId` и `CVar<T,Id,Flags>` поверх engine_io | **есть** 53 + engine_io.hpp:196-229 | COV-8 (P2) |
| Интерфейсы | `docs/ida_contracts/interfaces_full.md` §9 (CALLABLE) | таблица (iface, method) → slot **в хосте** с верификацией | **есть** ручные прокси engine_io.hpp:845-900, но `Interface_CallByHash` — заглушка | COV-7 |
| Ассеты | VPK-манифесты | шардированные `ParticleId`/`SoundEventId`; таблица hash→path **в хосте** | `Particle_Create(string_view)` | COV-9 |

### 3.2 Как поле доходит до памяти

- **Базовый путь (оба бэкенда):** аксессор → `Schema_ReadField(h, class_hash, field_hash)` либо (с COV-2) слот офсета плюс новый SEH-guarded verb `Schema_ReadAt(h, off, out, n)`. Verb добавляется через X-реестр с bump `kCurrentApiVersion`. В COFF `__try` недоступен (`__C_specific_handler` нет в белом списке), поэтому разыменование остаётся за хостом.
- **Хост (P0 из COV-2):** `Schema_ResolveOffsetByHash` перестаёт работать «только по кэшу» (schema_bridge_abi_core.cpp:550-567). Таблицу hash→name хост строит из IR/schema_strings и резолвит через существующий `FindDeclaredClass`. Внутреннюю хэш-таблицу `CSchemaSystemTypeScope` не перечисляет.
- **Секция импортов `.fnsch` (P1):** `__declspec(allocate(".fnsch$b"))` на inline static члене шаблона. Загрузчик обходит **все** секции с префиксом `.fnsch`; в DLL — sentinel `$a/$z` и пропуск нулевых записей. Ленивый fallback пишет через `_InterlockedExchange`/`std::atomic_ref`. Обязательны позитивная и негативная фикстуры аудита с проверкой по `dumpbin /headers`.
- **Raw overlay** допустим только в L0: `UnsafeSchema()` под `DOTA_BACKEND_DIRECT` для hot-path.

### 3.3 Метрика покрытия и гейты

`just coverage` — шаг внутри ci-heavy P1-B1 (COV-4), не отдельный пункт. Пишет `tools/ir/coverage.json`, ratchet: каждая метрика должна быть ≥ закоммиченного baseline.

```
schema.classes   7301/7301 typed view     schema.fields  N/M typed (blob K)
schema.utlvector elem-typed               kv.abilities   specials typed %
events           payload / typed On()     proto.messages View / kMsgId mapped / unmapped (отчёт)
convars          client-visible typed     interfaces     CALLABLE verified slots
globals          resolvable               live verbs     NoteLiveDrop: Net_*, CallByHash, Global_Get…
```

Определение «typed» зашито в код генератора, иначе ratchet будет мерить сам себя. Live-часть берётся из `g_Omni.drop_*` через хостовый self-test.

Дополнительные гейты:
- `gen-parity`: повторный рендер побайтово совпадает с закоммиченным;
- размер препроцессированного `first_script.cpp` плюс `/d1reportTime` (COV-12 = P3-B1);
- TU типовых проб (ST-12, §4.3).

### 3.4 Жизнь после патча

1. `just ir` → нормализованный IR, **шардированный по секциям** (`schema/<mod>.json`, `kv/*.json`, `proto/*.json`), или в LFS. Канонический путь один, из двух существующих fenv-ir выбирается один.
2. `just ir-diff old new` (COV-11, P1, закрывает G-L-05). Ключи: (mod,class,field), (ability,special,level), (proto,msg,field_no), (event,key). Классы изменений: added/removed/type-changed/size-changed; offset-only — только информация.
3. Impact на плагины считается по хэшам классов и полей в `.rdata` собранных `.obj` (ID-таблица на сборке), а не только по `.fnsch`, чтобы не зависеть от судьбы COV-2. Для каждого `.obj` даётся RED/GREEN.
4. При загрузке: `lion_ai.obj: 41 schema imports, 41 resolved`, либо список unresolved и статус degraded. Правдоподобных нулей нет.
5. Ручной шаг runbook §2.5 (post-patch-runbook.md:156-167) удаляется.

---

## 4. Система типов

### 4.1 Сущности, хэндлы, касты

| Правило | Механизм | Пункт |
|---|---|---|
| `CHero h = item.Id();` не компилируется | `constexpr CObject() = default;` (не explicit) + `explicit` ctor от Handle. Чтобы закрыть и `CHero(x.Id())`, ctor от Handle делается **protected**, публичный путь — `T::FromRaw(Handle)`. ~44 места в SDK переводятся механически (M) | ST-01, **после P0-25** (8 байт) |
| `sizeof==8 && trivially_copyable` | static_assert в каждом generated-классе, вместе с P0-25 | ST-01 |
| Проверенный даункаст | `As<T>()` → `fn::Option<T>`, ограничен `requires (is_base_of<Self,T> \|\| is_base_of<T,Self>)`; для T с `kSchemaClass` вызывает Schema_IsA (иерархия), иначе текущий NameHash | ST-01/ST-02; **есть** базовый As (entities.hpp:1811) |
| Абилка из героя | `GetAbility<T>()` остаётся null-object (на нём сгенерированные `me.Voodoo()`), добавляется `TryAbility<T>() -> Option<T>` | ST-01 |
| Типизированный хэндл | `CHandle<T>` — 4-байтный POD поверх `dota::CHandle` (types.hpp:505), `Get() -> fn::Option<View>`. Отдельный `EHandle<T>` не нужен | COV-6, ST-10 |
| Обход по классу | `World::All<T>()` через существующий `OfClass`/`Schema_FindEntitiesByClass`; при n > Cap сигнал усечения (FN_ASSERT/Result), а не молчаливый обрез | COV-6 |
| Поля генерируемых баффов и событий | `CHandle< X >` → обёртка по X через FromRaw; `m_fl*Time` → GameTime; `*player*id*` → PlayerId; `entindex*` → обёртка через Entity_FromIndex; damage → Damage по таблице тегов (как special_kinds) | ST-10 (P2) |
| ID | `enum class PlayerId : int32_t`, `EntIndex`, `AbilityLevel : uint8_t`. Перегрузка спешла без аргумента вместо `lvl = -1`; диапазон проверяется FN_ASSERT против `max_level` | ST-11 |

### 4.2 Абилки, спешлы, ордера, события, модификаторы

- **Поведение абилки (ST-03, P0).** `CAbilityBase::Cast(...)` (core_entities.hpp:236-258) уходит в protected. Для пассивок кодоген эмитит базу `CPassiveAbility` без кастов. L0-выход **уже есть**: `RawAbility().Cast(...)` (core_entities.hpp:85). Уточнение нетипизированной абилки: `ab.As<CTargetedUnitAbility>()` по `db::FindAbility(id)->behavior`, с requires-клаузой.
- **Концепты возможностей (PX-12, поднят до P1).** В `traits.hpp` появляются `CastableOn<T>`, `CastableAt`, `Triggerable` как requires-выражения по `CastOn`/`CastAt`/`Trigger` (не через `derived_from`, иначе пролезает CAutoCast). Флаговые концепты называются `IsNukeAbility<A>`. Локальные концепты из tinker_typed_controller.cpp:13-27 переезжают в SDK.
- **Спешлы (ST-09).** Каждый класс получает одну строку `static constexpr SpecialKey kSpecials[]`. `special::get<Key>` ограничен `requires (!requires{ObjT::kSpecials;}) || detail::Contains(ObjT::kSpecials, Key)`. Нулевые униформные алиасы удаляются, substring-эвристика в `codegen-rs/src/classes.rs:351` тоже: сейчас `LionFingerOfDeath::AoERadius()` читает SplashRadiusScepter. Алиас генерируется только при точном совпадении.
- **Ордера (ST-05 + PX-04).** Третьего пространства `order::` не будет. Функции `orders_issue.gen.hpp` заменяются агрегатами `orders::CastTargetOrder` с `Required<T>` и фиксированным порядком полей issuer→ability→target/pos→опции (MSVC требует порядок объявления). Отправка всегда через `orders::Submit` → `Result<OrderReceipt>`. В `OrderBuilder` добавляются `fast`/`push` и пробрасываются в `ToAbi`; ABI не меняется. Core-методы `CastAt/CastOn/MoveTo(…, OrderOpts)` возвращают `[[nodiscard]] Result`, bool-хвосты получают `[[deprecated]]`. Для Move `dedup_window = 0`, на это нужен тест на повтор каждый тик. Самописный `OrderLedger` в `sam68_tinker_farm` удаляется в той же задаче.
- **События (ST-04 = G-T-03, P0).** `void On(const ev::E&)` и `events.on<E>()` используют один тип `E`. Мягкая проверка: если у ScriptT есть хоть один `On`, но ни одно событие не совпало, срабатывает static_assert. Legacy `On*` на мажорный релиз уходят через `[[deprecated]]`-thunk. Regex refgate G7 (refgate.py:420-437) обновляется.
- **Модификаторы (COV-10, P2).** В рантайме `CModifier::Ability()` → CAbility из `m_hAbility` → `.As<abilities::X>()`. Статический `AbilityT` генерируется только при однозначном совпадении или по пину. `kRoles` берётся из entities_roles.
- **Команда цели (ST-06, понижен до P2/L).** Сначала AbilityUnitTargetTeam/Type/Flags добавляются в `AbilitySpec`. Первым дешёвым шагом идут `CastOn(CTree)`/`CastOn(CBuilding)`. `Enemy<T>` — токен на один тик, создаётся только через `EnemyOf(caster)` и не хранится. Для BOTH/CUSTOM остаётся `CastOn(CNPC)`.

### 4.3 Единицы измерения

- **Есть:** Distance, Duration, AngleDeg, Mana, Health, Damage, Percent, Gold с `==default`/`<=>` (units.hpp:12-300); GameTime/EngineTime/RealTime (spaces_types.hpp); `_ms` (units.hpp:270).
- **Новые типы (ST-07/PX-03):** `Speed` (units/s), `ManaRate`, `HpRate`, `Ratio` (0..1). Операторы пишутся вручную: `Distance/Duration→Speed`, `Speed*Duration→Distance`, `Distance/Speed→Duration`, `ManaRate*Duration→Mana`. Делитель ≤0 → `Duration::Never()`. Литерал `_ups` — consteval. Каждый тип объявляет `operator==(const T&) const = default` (AGENTS §4). Damage и Health остаются разными типами.
- **Кодоген:** `SpecialValueKind::Speed` добавляется **в конец** enum (special_kinds.gen.hpp:15-26) с pin-таблицей. Attack speed и `*_pct` не трогаются.
- **Ядро (ST-08):** Mana/CastRange/Cooldown/ManaCost/Health переводятся на сильные типы сразу; MoveSpeed→Speed — после ST-07. HealthPct/ManaPct → `Ratio`. `GetX()` получает `[[deprecated]]` (G-S-02). Слом невелик: friend `<=>(T,float)` сохраняет сравнения.
- **Утечка `.units/.seconds/.value`:** поля остаются публичными (агрегатность и designated init сохраняются). В `plugins/` их использование запрещает refgate-правило с аллоулистом. Объединение Duration/GameDur/Seconds — это P1-D1, здесь не дублируется.
- **Время (RT-10, P2/S):** friend-операторы `Timestamp↔float` (spaces_types.hpp:73-90) получают `[[deprecated]]`. `Every` (script.hpp:239) переходит на GameTime/Duration с `Ready()/Trigger()`. `Ticks{uint32_t}` строится поверх **существующего** `GameRules_GetTick` (bridge_def.hpp:22), без хардкода 30.

### 4.4 Что уходит в compile-time (гейт ST-12, P1, делается первым)

Один TU `tests/static_typing.cpp`, собирается в DIRECT и в COFF, в `just ci-light`. Пробы оформлены **через именованные концепты**: голое `requires` вне шаблона по стандарту ill-formed. Поэтому API ограничиваются requires-клаузами, а не static_assert в теле.

```cpp
template<class A, class B> concept Addable    = requires(A a, B b) { a + b; };
template<class Ab, class T> concept CastableOn = requires(Ab a, T t) { a.CastOn(t); };
template<class Ab, class T> concept RawCastable = requires(Ab a, T t) { a.Cast(t); };
static_assert(!Addable<Distance, Duration>);
static_assert(!std::is_convertible_v<Handle, CHero>);
static_assert(!RawCastable<abilities::LionToHellAndBack, CNPC>);
static_assert(!CastableOn<abilities::TinkerRearm, CHero>);
static_assert(!detail::HasSpecial<abilities::LionFingerOfDeath, SpecialKey::Radius>);
static_assert(!std::is_lvalue_reference_v<decltype(World::Heroes().Alive())>);
static_assert(sizeof(heroes::Lion) == 8 && std::is_trivially_copyable_v<heroes::Lion>);  // после P0-25
```

Список ошибок, которые уходят из рантайма в компиляцию: «не та сущность», Cast пассивки или каст не в тот тип цели, отсутствующий спешл, забытый target ордера, опечатка в событии, Distance+Duration, entindex вместо PlayerId, поле чужого класса, неверный формат лога, отсутствующий `kMsgId` у protobuf-типа (COV-5 шаг 1).

---

## 5. Синтаксический сахар без макросов

| Фича C++ | Как используем | MSVC / COFF | Цена compile-time / Debug |
|---|---|---|---|
| consteval UDL | `600_u`, `0.3_s`, `550_ups` (есть, кроме `_ups`) | 19.29+, символов нет | ~0 / с `[[msvc::forceinline]]` ~0 |
| Designated init + `Required<T>` | `orders::CastTargetOrder{...}`, `OrderOpts{.fast=true}` | 19.21+ (порядок полей = порядку объявления) | ~0 / ~0 |
| Концепты + requires-клаузы | `CastableOn<T>`, `special::get` по `kSpecials`, `As<T>` | 19.28+ | умеренно; ошибки читаемы |
| Корутины + `await_transform` | `co_await 0.3_s`, `co_await NextTick`, `co_await ab.CastOn(t)`; нужна **сквозная** перегрузка `await_transform(A&&)`, иначе ломаются WaitTicks и child-Task | 16.8+; уже работают в COFF со своим аллокатором кадров (async.hpp:35-120); `noexcept`-промисы, без `__CxxFrameHandler4` | кадр в квоте / шагается в отладчике |
| `co_await` над Option/Result | **есть** (option.hpp:126-149, result.hpp:373-475) | — | — |
| ref-qualifiers `&`/`&&` | все ~20 методов цепочки UnitStream; `&&` возвращает значение (memcpy 272–528 Б на шаг — допустимо) | C++20 | ~0 |
| `std::source_location` + consteval FmtLoc | `log::info("{}", x)`, `ScopedZone z;` (шаблонный по N consteval-ctor, `type_identity_t<A>...`) | 17.2+, **проверить** баг default-arg на текущем toolset; `function_name()` только для Zone | разбор строки в CT; `.rdata` растёт → file:line только для Warn+ |
| CTAD | `fn::Defer` (есть) | — | — |
| `fn::Variant` + `Match` + `Overload` | есть (variant.hpp:14, 224-248); `orders::Visit(StructuredOrder&, F&&)` по **форме** аргументов (5–6 view), а не 30 альтернатив — P3 после P2-V2 | — | `/d1reportTime` |
| `std::views` пайпы | `query::Alive \| query::Within(e, Distance)` (есть в arena_soa.hpp:108-122, но Within пока на float) | header-only, проверить отсутствие `_Xlength_error` | заметно в CT |
| Structured bindings | `auto [x,y,z] = pos;` (есть) | — | — |
| NTTP-хэши | `Slot<M,C,F>`, `ClassInfo<T>` | 19.28+ | ~0 |
| `[[nodiscard]]`, `[[deprecated]]` | Result ордеров, CastHandle; миграции `GetX()`, bool-хвостов, `IsA(string_view)`, `Particle_Create(string_view)` | — | — |
| `[[msvc::forceinline]]` (атрибут, **не** макрос `FN_INLINE`) | горячие операторы единиц и хэндлов | свежий MSVC — проверить; макрос вне allowlist §5 | Debug: `/Od /Ob1` схлопывает сахар |
| `__declspec(allocate)` на inline static шаблона | `.fnsch` импорты (P1) | исторически нестабилен для COMDAT → фикстура обязательна | ~0 |
| Агрегатная рефлексия (`__FUNCSIG__`) | этап 1: структурный хэш HotState без имён; этап 2: имена полей, `Persist<Cfg>` | 17.x; риск: odr-use fake-объекта → внешний символ → негативная COFF-фикстура | 32 поля max, static_assert |
| Deducing this | **P3**: только после официального `/std:c++23` на закреплённом тулчейне | `/std:c++latest` нестабилен | — |

Свойства-прокси `me.health` и `__declspec(property)` **не вводятся** (PX-13, ADR P3). Остаётся одно существительное и сильный тип. Конфликт с P2-D1 решается одним выбором: либо `Mana()` возвращает `::dota::Mana`, и внутри SDK тип всегда квалифицируется (правило линтера), либо метод переименовывается. Get*-дубли получают `[[deprecated]]` партиями, линтер начинает с warning только для новых символов.

---

## 6. fn:: STL: что добавить и переделать

| Тип / правка | Зачем | Эскиз API | Приоритет |
|---|---|---|---|
| `fn::Fmt` / `AppendFmt` | уточнение **P2-R1**: проверенный формат, единицы печатаются | `Fmt<N>(FmtString<type_identity_t<A>...>, const A&...)`, ADL `FnFormat`, `Truncated()`; enum без трейтов печатается underlying-числом; `{}` у float даёт prec=2; `StrBuf::Format` → `[[deprecated]]`; refgate против `std::snprintf` в plugins | P1 |
| `Vec::Spare(n)` / `Commit(n)` / `FillFrom(f)` | убирает двойную копию `*Into` (prediction.hpp:283-290) и сырые `T buf[64]` | `s.FillFrom(TrackingInto)`; static_assert на trivially copyable и trivially destructible; дополнение к P1-C3 | P1 |
| `FixedStack::operator std::span` | begin/end у него **есть** (fixed.hpp:434-439) | — | P1 (S) |
| `dota::Sampled<T,N>` + `fn::Ema<T>` | закрывает G-M-02; ручные EMA и кольца (tinker_brain.cpp:634-648, imgui_showcase.cpp:16) | SoA `GameTime t_[N]; T v_[N]`; `At(t)`, `Since(d)`, `Rate(window) -> Option<float>` (Speed после ST-07), `max_abs_rate`; alpha = `1 - NaturalExp(-ln2·dt/hl)` (вынести **существующий** vscript_global.hpp:69 в fn/math) | P1 |
| `RingBuffer` для non-trivial типов | RAII-кольцо ScopedObstacle (safe_auto_farmer.cpp:147) | `union Slot` (constexpr сохраняется), `Emplace` вызывает dtor старейшего; `CopyTo(span) const`; rotate через три `fn::Reverse` (или после P1-R1) | P2 |
| `EnumTraits` / `EnumName` / `EnumArray` | FSM-имена, табличные маппинги без `default: return 2` | кодоген эмитит `kNames` только для плотных enum (сам проверяет плотность), `kCount = k*MemberCount`; для разреженных `EnumName` через switch; пользовательские enum — скан `__FUNCSIG__` до `kLast`/underlying | P2 |
| `InplaceFn<Sig, N=32, Align=16>` | дельта к **P1-V2**: ёмкость и выравнивание | `Fn<Sig>` остаётся алиасом; `rx::SmallFn` заменяется только после grep захватов >48 Б, иначе отдельный `fn::BoxFn` с QuotaPolicy | P2 |
| `EntityMap::PruneStale()` / `RetainIf(pred)` | данные не переходят к новому юниту на том же индексе | stale = `Entity_FromIndex(idx).raw != raw`, **не** IsAlive (герой воскресает); предикат `(CEntity, V&)`; clean_mod_example → `EntityMap<Health>`; refgate-warning на `.Index()` как ключ | P2 |
| `fn::MinBy(range, proj) -> Option` | терминал для views | + `UnitStream::MinBy -> Option` с миграцией arc_warden_micro.cpp:30 | P1 (в PX-01) |
| `Option::GetOrInsertWith(F&&) -> T&` | ленивые члены плагина без `_Init_thread_*` | — | P3 |
| `fn::Expiring<K,N>` | TTL по ключу (safe_auto_farmer.cpp:146) | `FixedMap<K, float until, N>`, время как у Sleeper + перегрузки с явным `now`; ключ `uint32_t`, `CampId` не выдумываем | P3 (P2 при втором потребителе) |
| `fn::Once` (атомарный) | только когда появится потребитель в `fn::par` | `_InterlockedCompareExchange` + `_mm_pause` | P3 |

**Чего НЕ добавлять:**
- Swiss-хэш-мапа (хватает FlatMap/FixedMap, узкое место — хэш ключей, это P0-18);
- интрузивные списки, Any, Box;
- Deque;
- интернирование строк;
- свои Arena/FrameAllocator (есть Scratch/TempVec);
- свои ranges-адаптеры (есть std::views);
- `fn::Generator` (есть `dota::Task`);
- Span2D;
- SlotMap (есть EntityMap);
- `StaticVec` (дубль `Vec<T,N>`);
- общий шаблон размерностей `Q<L,T,…>`;
- `EHandle<T>`;
- `Lazy<T,F>` как член (CTAD нестатического члена запрещён).

---

## 7. CRT-рантайм

### 7.1 Что даёт хост (белый список)

**Есть** (coff_loader.cpp:149-290):
- mem* и str*, snprintf-семья;
- `*f`-математика;
- malloc/free и operator new/delete через квоту модуля;
- `fn::CrtApi` (crt.hpp:11-27): QuotaAlloc/Scratch/NanoTime/GameTime/FormatStr/Panic.

Банлист TLS и EH: `_tls_index`, `__CxxFrameHandler4`, `_Init_thread_*`.

### 7.2 Header-only std: allowlist и гейт (F3 + RT-11, P1/S)

`tools/check/std_coff/`: одна TU на заголовок, сборка с `DOTA_COFF_COMPILER_FLAGS`, затем `FentanylCoffAuditBuffer` (единый аудитор P1-B7). Выход — таблица «заголовок → сущности → внешние символы → размер .rdata». Прогоняются `min/max_element, find, count, reverse, rotate, partial_sort, nth_element` для float, uint32 и Handle при `/O2 /Os`. **Зависимость:** P1-R1 (`-D_USE_STD_VECTOR_ALGORITHMS=0`, удаление сентинелов `__std_*`; в whitelist сейчас только `_1`-варианты). `_ITERATOR_DEBUG_LEVEL=0`, `_HAS_EXCEPTIONS=0`, `_MSVC_STL_HARDENING=1` **уже есть** (dota_rules.bzl:8, 20-22).

| Разрешено (после гейта) | Оговорка |
|---|---|
| `<span> <array> <concepts> <compare> <utility> <tuple> <string_view> <type_traits> <limits> <numbers> <source_location> <coroutine>` | — |
| `<algorithm>`/`<numeric>` без аллокирующих алгоритмов | `stable_sort` уходит в nothrow new, то есть в квоту, а не ломает аудит |
| `<ranges>`: только views | `enumerate`/`zip` — только при c++23, сейчас не обещаем |
| `<bit>`: **только `bit_cast`** | popcount/countl_zero без AVX2 тянут `__isa_available`; для этого есть `fn/bits.hpp` |
| `<atomic>`: lock-free размеры, без wait/notify | wait/notify тянут `__std_atomic_wait_*` |
| `<charconv>`: `from_chars` (вместо ParseFloat, закрывает P2-R2), `to_chars` shortest | fixed-precision `to_chars` для float тянет таблицы Ryu-printf порядка 100 КБ+; для fixed остаётся `fn::FormatFloat` после P0-17 |
| `<new>`: только placement | — |

**Запрещено:** `<vector> <string> <functional> <memory>` (кроме `addressof`/`construct_at`), `<format> <iostream> <regex> <chrono>::now <generator>`, `optional::value`, `visit` (пути `_Raise`/watson), трансцендентные функции `<cmath>` (переходят на fn::math). Чистка дублей в `algo.hpp` идёт отдельным шагом после того, как гейт станет зелёным.

### 7.3 Математика и геометрия

- **`fn::math` (RT-01, P1/M).** `sqrt` в рантайме — `_mm_sqrt_ss`, в consteval — корректно округлённый целочисленный sqrt по битам. Так оба пути совпадают; Ньютон не годится, расходится на 1 ulp. sin/cos/atan2 считаются одним полиномом в обеих ветках, `/fp:precise` без `/fp:contract`. floor/round/trunc — только SSE2, без cpuid. Категория Math в whitelist переходит в deprecated с диагностикой, не удаляется. `Crt_Sin/Cos/Sqrt/Atan2` удаляются вместе с P1-R3 одним бампом. Это даёт `static constexpr Vec3 kDir = dir_from_yaw(30_deg)`.
- **`dota::math::shape` (RT-02, P0/M, закрывает G-M-01).** Circle/Segment/Capsule/Cone/Polygon(span-view)/AABB. Операции: `Contains`, `Distance`, `ClosestPoint`. Две разные функции: `TimeToEnter(static Shape, Circle, vel)` и `TimeOfImpact(LinearProjectile, Circle, vel)` (относительное движение). `Body()` = `Circle{Pos2D, HullRadius()}` через **существующий** `NPC_GetHullRadius` (entities.hpp:1949). Ширина снаряда берётся из SpecialKey способности. InCone (play.hpp:61), dx.hpp:457 и vscript_global.hpp:233 становятся forwarding-обёртками.
- **Линал (RT-03, понижен до P2/M).** QAngle/Mat3x4/`AngleVectors`/`VectorAngles` на fn::math. `render::Camera::Capture()` — один новый verb, POD `{float m[16]; Rect viewport; uint32_t frame;}` с бампом. `Project` повторяет формулу хоста бит-в-бит, это проверяет тест против `Render_WorldToScreen`.
- **Навмеш (RT-13, P2/M).** `GridNav_CopyRegion(center, half, npc_map, hdr*, bits*, bits_cap) -> required_words`, буфер из ScratchAllocSpan. DDA по Amanatides-Woo, для капсулы — supercover.

### 7.4 Время, лог, профайлер, краши, отладка

- **Лог (RT-04, P0/M; одна задача с P2-R1).** `log::{debug,info,warn,error}` с FmtLoc. Порог уровня — constexpr-член трейта плагина, без макроса. Хост: `Log_Write` учитывает level, пишет в фиксированный `char[512]` с префиксом модуля из `tl_DispatchEnv` и в FlightRecorder, без `std::string`. Вместо переноса в Core — отдельный бит `kCapLog`, включённый по умолчанию; ABI не меняется.
- **Профайлер (RT-07 + P1-D4, P1/M).** `ScopedZone(string_view name = {}, source_location = current())`, событие `{file,func,name,line,depth,__rdtsc}` в ring модуля. Хост копирует строки при `Profiler_SubmitBatch` (+1 verb с бампом) и обязательно сбрасывает батч до выгрузки. Вне главного потока (`Jobs_IsMainThread`) зона — no-op. `DOTA_ZONE_*` удаляются, `BeginZone/EndZone` уходят в tombstone.
- **Краши (RT-05, P0/M).** Все 76 `__except` сводятся в один `GuardedCall(env, fn, args...)`. Фильтр только копирует EXCEPTION_RECORD и CONTEXT в предвыделенный слот. Символизация (COFF-символы плюс `UnDecorateSymbolName` под мьютексом) и дамп выполняются вне фильтра. `Crt_Panic` → `RaiseException(code,0,1,&reason)`. Модуль помечается quarantined, отписка через P0-8 `UnsubscribeInRange`. `fn::panic(fmt, ...)` строится поверх RT-04. `__fastfail` используется только в DLL-бэкенде без хоста (согласование с P0-19).
- **Отладочная информация.** RT-06 (P1/M): лоадер не маппит секции с `LNK_REMOVE`/`MEM_DISCARDABLE` (`.debug$*`, `.drectve`); их SECREL/SECTION-релокации проверяет только на ссылки внутри того же `.obj`. Таблица строк строится из `0xF2/0xF4/0xF3` с **символическим** разрешением `offStart/seg`. `/Z7` в COFF-флагах включается после этого, с фикстурой P1-B7. PX-11 (P2/S): Debug-профиль сначала только для DLL: `/Od /Ob1 /Z7 /JMC-`, без `/RTC*` (`__CheckForDebuggerJustMyCode` и `_RTC_*` вне whitelist). Гейт `/d1reportTime` объединяется с P3-B1.
- **Статическая инициализация (RT-08, поднят до P0, S/M).** Сейчас динамический инициализатор **молча остаётся нулём**, лоадер только пишет диагностику (coff_loader.cpp:492-516, 1368-1374). Новый порядок: map → `DotaPluginEntry` (связывание g_Api) → `.CRT$XC*` по суффиксу под SEH → OnLoad. Если инициализатор упал, загрузка отменяется. Per-module atexit выполняется в обратном порядке после OnUnload; это поглощает P1-R1-atexit. `.CRT$XI*/XP*/XT*` отклоняются. Перед включением проверить существующий XCU Scheduler. **Пока runner нет**, ненулевое число XCU-слотов означает отказ загрузки. Плюс refgate против function-local static с динамической инициализацией в plugins.
- **Аллокаторы:** **есть** Quota/Scratch/`fn::Allocator` (mem.hpp:14-183). Добавить нечего.
- **Персист и hot-reload (RT-09, P2).** Этап 1 (S): `HotState` получает тег — FNV по (номер поля, sizeof, alignof, хэш имени типа) вместо `sizeof ^ alignof` (awareness.hpp:82-83). Этап 2 (M/L): имена полей под негативной COFF-фикстурой и `Persist<Cfg>` через ADL-кодек `FnKv(T)` поверх `Storage_Set`.

---

## 8. Дорожная карта

**Фаза 0 — предпосылка (P0 плана, не дублируется):**
- P0-25 — обёртки 8 байт; блокирует ST-01, ST-06 и `sizeof==8`;
- P0-7 и P0-8 — порядок выгрузки и `UnsubscribeInRange`; нужны для PX-05 и RT-05;
- P0-17 — FormatFloat; для RT-04 и F1;
- P0-18 — хэш ключей;
- P0-19 — PanicAbort, согласуется с RT-05;
- P0-1..6 — безопасность хоста.

Параллельно идут P1-B1 (ci-light/ci-heavy) и P1-R1 (`/Zc:threadSafeInit-`, `_USE_STD_VECTOR_ALGORITHMS=0`).

**Фаза A — P0 этого документа (типовой каркас и честность):**
1. ST-12: каркас проб, делается первым.
2. PX-01: UnitStream `&`/`&&`, `MinBy → Option`.
3. ST-03: Cast в protected, `CPassiveAbility`.
4. ST-01: после P0-25.
5. ST-04 = G-T-03.
6. PX-02: CastHandle, await_transform со сквозной перегрузкой, `ChildAwaiter → Option`, `(0,0)`-сентинел удалён.
7. COV-5 шаг 1 (S): убрать `Hash(__FUNCSIG__)` и `static_cast/reinterpret_cast` payload в net.hpp и services.hpp.
8. Крашевая часть: RT-08, RT-05, RT-04.
9. Движок: COV-2 (только хостовый by-hash резолв и отчёт при загрузке), COV-3 (= G-L-01 + P3-B2, шардированный IR), COV-1 (view через хостовое чтение, зависит от COV-3 и COV-2-хост), COV-4 (шаг в P1-B1), RT-02.

**Фаза B — P1:**
- поверх COV-1: COV-6/ST-02 (`ClassId`, `IsA(ClassId)`, `CHandle<T>`), PX-06 (field-теги с реальным Owner; после P3-B1-шардирования, то есть COV-12);
- COV-2 секция `.fnsch` с фикстурами; COV-11 (после COV-3);
- COV-7 (оживить `Interface_CallByHash` по CALLABLE-слотам из interfaces_full.md §9; включает engine_io-прокси; `Global_Get` — отдельно);
- ST-05+PX-04 (ордера), ST-07 → ST-08 (Speed → MoveSpeed), PX-03, ST-09, PX-05 (после PX-02 и P0-7), PX-07/RT-07 (= P1-D4), PX-12;
- COV-5 шаги 2–3 (View/Writer/kMsgId; `net::On<M>` поверх `ScopedNetTap`; live-хук — отдельный пункт с гейтом по паттерну);
- fn: F1 (= P2-R1), F2 (Spare/Commit, к P1-C3), F3+RT-11 (после P1-R1), F5;
- RT-01, RT-06.

**Фаза C — P2:**
- COV-8, COV-9 (сначала хостовая таблица hash→path), COV-10, COV-12 (= P3-B1);
- ST-06 (сначала IR target team/type), ST-10, ST-11;
- PX-10 (`World::Units<C>()` как span в FrameArena, без нового verb), PX-11;
- F4, F7, F8 (дельта P1-V2), F9;
- RT-03, RT-09, RT-10, RT-13.

**Фаза D — P3:** COV-13 (вариант M: хостовый diff watch-set), PX-08 (deducing this после официального c++23), PX-09 (после P2-V2), PX-13 (ADR), F6, F10.

Ключевые зависимости:
- COV-3 → COV-1 → {COV-6, PX-06, ST-10, COV-10, COV-13};
- COV-3 → COV-11;
- P0-25 → ST-01 → ST-12-пробы на 8 байт;
- ST-07 → ST-08(Speed), PX-03, F5(Rate);
- PX-02 → PX-05;
- RT-01 → RT-02 (constexpr) → RT-03, RT-13;
- RT-04 → RT-05 (`fn::panic`);
- P1-R1 → F3/RT-11, F7 (rotate);
- P2-V2 → PX-09;
- P1-B7 → RT-06, гейты COV-2 и RT-09.

---

## 9. Отклонённые идеи и почему

Списки `dropped` у всех углов пустые. Ниже то, что отвергли или переформулировали критики, и сознательные отказы.

| Идея | Почему нет / что вместо |
|---|---|
| Сырой overlay `*static_cast<const T*>(ResolveRawPtr())` в плагине (COV-1) | Нет SEH в COFF, сущность может освободиться (job-потоки), nullptr даёт UB, ссылка живёт дольше тика. Вместо этого value-view и хостовое чтение; overlay только `Unsafe*` в DIRECT |
| `fn::Option<const T&>` (COV-1/6) | Option не хранит ссылки (option.hpp:61-66). Вместо этого `Option<View>` по значению |
| Перечисление type scope хоста по внутренней раскладке (COV-2) | Контракта на раскладку нет. Вместо этого hash→name из IR и `FindDeclaredClass` |
| Ленивая запись офсета без синхронизации | Data race. Только `_InterlockedExchange`/`atomic_ref` |
| Прокси `IEngineClient::GetLocalPlayer/IsInGame`, `CGameEntitySystem` как интерфейс (COV-7) | В контрактах их нет, `Engine_IsInGame` и итерация **уже есть** |
| Запрет записи CHEAT-convar (COV-8) | Ломает главный use-case `dota_camera_distance`. Блокируются только REPLICATED и server-only |
| Enum на все `.vpcf` одним файлом (COV-9) | Раздувает сборку. Только шарды по герою и каталогу |
| `AbilityT` модификатора из KV/Lua (COV-10) | KV не перечисляет модификаторы нативных абилок. Только однозначный префикс или пин |
| C++20 modules / header units (COV-12) | BMI плохо работает с `/Zl` и двумя PCH; шардирование даёт тот же выигрыш |
| Constexpr-таблица предков для рантайм-IsA (ST-02) | Дублирует хост и устаревает после патча. Допустимо только для static_assert (P3) |
| CRTP-ловушка сигнатуры `On(...)` (ST-04) | Скрипты без базового класса. Вместо этого мягкий static_assert «есть `On`, ни одно не совпало» |
| Отдельное пространство `order::` (ST-05) | Третий путь рядом с `orders::`. Агрегаты живут в `orders::` |
| `Enemy<T>` как долгоживущий тип (ST-06) | Отношение относительно наблюдателя, Dominate/Persuasion, CUSTOM-флаги. Только токен на тик, P2 |
| Общий шаблон `Q<L,T,Hp,Mp,G>` (ST-07) | Damage и Health сливаются в один тип, раздувается Rep, ошибки MSVC нечитаемы. Вместо него явные Speed/Rate/Ratio |
| Приватизация `.units` с `[[deprecated]]`-аксессором | Поле нельзя сделать функцией без скобок, теряется агрегатность. Вместо этого refgate |
| `EHandle<T>` (ST-10) | `ReadField<Handle>` уже читает 4-байтный CHandle корректно (schema_proxy.hpp:26-31) |
| consteval-диапазон `AbilityLevel{1..Max}` (ST-11) | Тип не знает абилку. Проверка в рантайме через FN_ASSERT |
| Голые `static_assert(!requires{...})` на уровне namespace (ST-12) | Ill-formed по [expr.prim.req]/5. Только через именованные концепты |
| `.Cast()`-awaitable, отправляющий в `await_suspend` (PX-02) | Без co_await ордер молча не уходит. Отправка в `Cast()`, awaitable — `[[nodiscard]]` |
| «Ждать OrderStageEvent по TagHash» | Это решение до отправки, подтверждения хоста нет. Вместо этого поллинг фазы, КД и маны с дедлайном |
| `WaitFor(<вычисленный UnitStream>)` (PX-05) | Вычисляется один раз и висит. Только лямбда, возвращающая Option |
| `/std:c++latest` ради deducing this сейчас (PX-08) | Нестабильный режим для DLL+COFF. Макрос предметов убирается C++20-слоем `ItemCommon<Base>` (без множественного наследования: MSVC EBO требует `__declspec(empty_bases)` вне allowlist §5) |
| Variant на ~30 альтернатив приказов (PX-09) | Избыточно и неприсваиваемо. Вместо этого `orders::Visit` по форме аргументов |
| Verb `Entities_NextOfClass` (PX-10) | Вызов через ABI на каждую сущность, нестабильный курсор. Вместо этого батч в FrameArena |
| Макрос `FN_INLINE` (PX-11) | Вне allowlist §5. Атрибут пишется напрямую |
| Свойства-прокси `me.health`, `__declspec(property)` (PX-13) | Ломает `auto`, обходит сильные типы, невидим инструментам |
| `StaticVec<T,N>` (F2) | Дубль `fn::Vec<T,N>`. Нужны только Spare/Commit |
| `<bit>` целиком, atomic wait/notify, `to_chars` fixed (F3/RT-11) | Внешние `__isa_available`, `__std_atomic_wait_*`, ~100 КБ+ таблиц |
| Мутирующий `Linearize()` в const-пути отрисовки (F7) | Вместо него `CopyTo(span) const` |
| Наивный алиас `SmallFn = InplaceFn` (F8) | Теряется heap-fallback и alignas(16) |
| Чистка EntityMap по IsAlive (F9) | Мёртвый герой воскресает с тем же хэндлом. Вместо этого PruneStale по serial |
| `fn::Lazy<T,F>` как член с CTAD (F10) | CTAD нестатического члена запрещён. Вместо этого `Option::GetOrInsertWith` |
| Удаление категории Math из whitelist (RT-01) | Ломает существующий `<cmath>`. Только deprecated с диагностикой |
| cpuid-диспетчеризация floor/round | Лишняя ветка; базовой линии SSE2 хватает |
| Безусловный перенос `Log_Write` в Core (RT-04) | Политика скрытности. Вместо этого бит `kCapLog`, включённый по умолчанию |
| Символизация в SEH-фильтре (RT-05) | Стек может быть испорчен, dbghelp не потокобезопасен. Только вне фильтра |
| XCU «до OnLoad» без связывания g_Api (RT-08) | Инициализатор падает на nullptr. Порядок: Entry → XCU → OnLoad |
| `static inline ZoneDesc` в нешаблонном ctor (RT-07) | Не уникален на место вызова. Хватает `source_location` |
| Новый `Clock_GetTick` (RT-10) | `GameRules_GetTick` **уже есть** |

---

Документ собран из данных пяти углов и правок критиков. Почти все пути `файл:строка` взяты из этих данных и сам я их не перепроверял; в репозитории я прочитал только TL;DR `docs/sdk_improvement_plan.md`. Нужно проверить на текущем MSVC: `source_location` в default-аргументе consteval-конструктора, `[[msvc::forceinline]]` и `__declspec(allocate)` на inline static члене шаблона. Если что-то из этого не работает, соответствующие пункты переходят на запасные пути, описанные выше.