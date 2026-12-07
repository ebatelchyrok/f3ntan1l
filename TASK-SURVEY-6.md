# Ты — независимый ревьюер. Раунд 6. Стадия разведки: код НЕ править, вердикт по существу — позже.

Задача SAM-63: [8/8] Нативный DX без фасадов: слои low/core/high, контроль не кастрирован, эталонные скрипты любой сложности
Целевая ветка PR: `dev`. Дифф большой — читать его целиком не нужно и вредно: прочитай ровно столько, сколько нужно ТЕБЕ для уверенного вердикта.

## ⚠ ПОПРАВКА ВЛАДЕЛЬЦА (2026-12-06, обязательна, отменяет противоречащие места ниже)

**Никаких «фасадов» как идеологии SDK.** Владелец прямо отверг фасадный подход: толстые сгенерированные классы-обёртки, прячущие внутренности и сводящие разработку к уровню игрушки, — запрещены как целевая модель. Ниже по тексту слова «фасад/фасады» читать как отменённые; где задача строилась на них — действует эта поправка.

**Целевая модель — компромисс low-level ↔ нормальная разработка, три равноправных публичных слоя:**

1. **Low-level слой — первоклассный, не escape-hatch.** Прямой типизированный доступ ко всему: поля схемы (чтение/запись), verb'ы тонкой обёрткой 1:1, хэндлы и их внутренности, offset'ы и константы из GameIR, сырые структуры событий/сообщений, прямой order emission. Никаких capability-стен и «detail:: за замком» для автора плагина внутри его песочницы: COFF-контракт и безопасность хоста остаются, но API ничего не прячет. Автор может сделать вручную всё, что делает любой верхний слой.
2. **Core-слой нормальной разработки.** Тонкие прозрачные доменные типы и методы: каждый метод — обозримая обёртка над low-level (видно, во что разворачивается; ноль скрытых аллокаций, скрытого состояния и магии), сильные типы и генерируемые данные (enum'ы, ID, аксессоры полей как прямые get/set, спешлы как типизированные данные). Это удобство, а не опека: автор всегда может спуститься слоем ниже в той же строке логики.
3. **High-level помощники — строго opt-in.** Query-цепочки, комбо-примитивы, симуляция, humanizer и т.п. — сахар поверх, никогда не единственный путь. Любая операция верхнего слоя обязана быть разложимой: документация показывает её low-level эквивалент.

**Критерий приёмки по слоям:** эталонный скрипт можно написать (а) целиком на low-level, (б) целиком на core, (в) смесью — без костылей и без борьбы с API в каждом случае.

---

## Цель

Финальная фаза набора: разработка COFF-скрипта ощущается как нативная разработка кода Dota 2. Дизайн — главы 1, 4 и 10 целевого документа ([SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn)). Закрывает эпик.

## Работа

1. **Гигиена поверхности (§4.1).** Из публичных классов уходит всё сырое: `Get(Hash32)`, `ReadField/WriteClientField`, `ReadBlob`, `Raw/RawSchema`, `VCall/CallVFunc`, `*Abi`-структуры в колбэках. Всё это переезжает в `dota::detail::raw(...)` за capability `kCapRaw` (без неё verb-указатели занулены существующим механизмом фильтрации; заголовок `detail/raw.hpp` не включается транзитивно из публичных). Колбэки получают доменные структуры событий. Гейт-линтер: в публичных заголовках запрещены суффикс `Abi`, тип `Hash32`, `void*` вне `detail/`.
2. **Одно каноническое имя (§4.2).** Чтение состояния — существительное (`Mana()`, `Health()`), предикат — `Is/Has/Can`, действие — глагол. Дубли `GetX()` удаляются одним мажорным переходом; линтер запрещает сосуществование `X()` и `GetX()` в одном классе.
3. `umbrella_parity.hpp` **— распустить (§4.3).** Паритет — тест и документ, не заголовок: нужные авторам функции переносятся в канонические доменные места (радиус-запросы — в query, humanizer — в сервис ордеров), чек-лист переезжает в `tools/check/` как верифицируемый список покрытия (пункт Umbrella-API → наш метод или «осознанно не делаем»).
4. **Контроль без кастрации.** Полный контроль автора сохраняется осознанно: `detail::` даёт сырой доступ за capability; сендеры/пул не прячут affinity, приоритеты и бюджеты — они типизированы и настраиваемы; ни одного «магического» пути, который нельзя обойти документированным способом. Полуинициализированные сущности — тип, а не сноска (§4.4): событие создания приходит в фазе `Spawning`, полный доступ — с `onSpawned`, аксессоры возвращают `Option` при отсутствии данных.
5. **Эталонные скрипты — финальный экзамен SDK.** Все эталоны из \[1/8\] реализуются полностью и живут в примерах репозитория: (а) комбо Lion из главы 10 — как есть, без упрощений; (б) farm/last-hit помощник; (в) map-awareness с backpressure-подписками; (г) тяжёлый par-скоринг угроз по снапшоту. Требования к каждому: только публичный SDK (без `detail::`, кроме явно оговорённых мест), ноль строк-имён игры, ноль ручных перечислений сущностей, асинхронность — сендерами/корутинами, параллелизм — `.par()`/scope. Не пишется эталон — это баг SDK, а не эталона: чинится SDK в этой задаче, эталон не упрощается.
6. **Документация автора плагина** (`docs/plugin-authoring.md`) переписывается под итоговый API по эталонам: быстрый старт = эталон (а) целиком с разбором.

## Критерии приёмки (gate эпика)

* Все 4 эталона собираются и проходят MockWorld-тесты; линтеры поверхности зелёны.
* Чек-лист паритета в `tools/check/`: ни одного пункта «есть у них, нет у нас» без решения.
* Gap-карта \[1/8\] закрыта построчно: каждый разрыв — PR этого набора или «осознанно не делаем» от владельца.
* Комментарий в эпике: итоговая сводка набора (что стало идеалом, что осталось на живую проверку владельца).

## Правила для автономного агента (общие для всех задач набора)

* Источник правды по дизайну — целевой документ SDK (777 строк, 13 глав), целиком залитый комментариями в [SAM-35](https://linear.app/samariums/issue/SAM-35/epic-sdk-v2-celevoj-dizajn), файл в репозитории владельца: `docs/` проекта и разборы референсов Umbrella / Melonity / Octarine (wrapper-master) / VScript. Перед работой прочитать релевантные главы целиком, не по оглавлению.
* Архитектура платформы НЕ пересматривается и альтернативы не предлагаются: C++-плагины → COFF → host loader/core → `CoreApiTable`; COFF-контракт как данность: без исключений, без RTTI, без TLS, whitelist externals, квота хипа 16 MiB на модуль, capability-фильтрация таблицы, hot reload. Игровой поток один; сырой ABI и хуки — host-only.
* Дисциплина кода — ponytail (full): наименьшее изменение, полностью решающее задачу; лестница YAGNI → stdlib/`fn::` → существующий механизм платформы → минимум кода. Никаких костылей и заглушек, возвращающих правдоподобные значения: платформа чего-то не умеет — тип это показывает (`Option` / `Result<_, NotProven>` / отсутствие capability).
* Перед работой проверить скиллы в `~/skills/` и следовать подходящим; если скилла под подзадачу нет — искать через мета-скиллы (find-skills / universal-skill-finder), проверять найденное перед установкой.
* Каждый PR: сборка + существующие сьюты зелёны, аудит `.obj` на externals вне whitelist, новые публичные методы — с тестами на MockWorld. Done ставит только владелец; итог задачи — PR + комментарий в issue с тем, что сделано, какими гейтами проверено и что осталось.
* Живая игра агенту недоступна: всё, что требует live-проверки, оформляется как MockWorld/офлайн-гейт + явный пункт «нужна живая проверка владельца» в комментарии, а не как тихая заглушка.

## Комментарии к задаче
### samariums · 2026-12-05
Поправка владельца (2026-12-06): фасадная модель SDK отменена. В начало описания добавлена обязательная поправка: три равноправных публичных слоя (low-level первоклассный и открытый, core — тонкий и прозрачный, high — opt-in сахар), никаких capability-стен вокруг сырого доступа и никаких толстых генерируемых обёрток, прячущих внутренности. При противоречии между поправкой и остальным текстом задачи действует поправка.

---

### samariums · 2026-12-06
Ревью владельца (Muse, 2026-12-06, PR #12): REQUEST_CHANGES, задача возвращена в Todo. Блокеры: (1) PR dirty; сборка и тесты не запускались вообще — нужен зелёный CI. (2) Пересечение эталонных скриптов с SAM-62 (#11, layered_reference) — порядок мержа зафиксировать, конфликты разрулить. (3) По диффу подтвердить: umbrella_parity.hpp — шим совместимости, а не фасад; low:: — строго 1:1 над вербами без скрытой логики.

---

### samariums · 2026-12-06
Проверка 2026-12-06 вечер. PR f3ntan1l #12: dirty, ревью бота — CHANGES_REQUESTED, сборка/тесты не запускались, пересечение эталонов с SAM-62. В Todo.

## Находки прошлых раундов
### Раунд 1
### Часть 1/3
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/entities.hpp:3245 — `GetCastPoint()` удалён канон-миграцией (теперь `CastPoint()`), вызов не обновлён; `CAbility::DeliveryDelay` не соберётся и ломает любой TU, включающий `entities.hpp`.
[major] sdk/include/dota/entities.hpp:514 — `Team()` и `GetTeamNum()` сосуществуют; §4.2 запрещает пару `X()/GetX()` в одном классе, а `tools/check/canon_names.md` ложно фиксирует миграцию как завершённую.
[major] plugins/sam63_farm_assist.cpp:24 — игнорируется `plan->wait` от `farm::BestLastHit`: при `wait>0` эталон всё равно бьёт немедленно и промахивается, комментарий в стр. 23 прямо признаёт несоблюдённый `wait`.
[major] plugins/sam63_threat_par.cpp:34 — `scores_/tagged_` вычисляются `fn::par::par_for`, но никогда не читаются; решение берётся только из `threat::ShouldRetreat`, эталон (г) не является рабочим тяжёлым par-скорингом угроз.
[major] plugins/sam63_map_aware.cpp:28 — backpressure-цикл `for(...){(void)tps[i];}` — пустышка: курсор ни на что не влияет, подписки не обрабатываются, требование эталона (в) не выполнено.
[major] tests/fentanyl_sdk_tests.cpp:11730 — `RunSuite40Sam63` не исполняет `OnUpdate` эталонов, а вручную повторяет цепочки и обходит гарды (`field.score<3`, `wait`, скоры); gate «эталоны проходят MockWorld-тесты» не доказан.
[major] TASK-CONFLICT-1.md:1 — инструкция поллера по merge-конфликту закоммичены в корень репозитория; файл должен исчезнуть, а не ехать в PR.
[minor] sdk/include/dota/low.hpp:16 — каноничный low-эквивалент `GetField<float>(h,"m_flMana")` строковым литералом не соберётся: фактическая сигнатура — `(Handle,Hash32,Hash32)` (то же для `IsA`).

### Часть 2/3
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/entities.hpp:1114 — `Range(){return Distance{CastRange().units};}`: CastRange() возвращает float, у float нет поля units — не компилируется.
[critical] sdk/include/dota/low.hpp:37 — `Offset(string_view,string_view,string_view)` вызывает Schema_ResolveOffset (const char*,const char*,const char*) — string_view не конвертируется в const char*, не компилируется; обещан 1:1, факт — битый вызов.
[critical] tests/fentanyl_sdk_tests.cpp:11825 — RunSuite40Sam63 не имеет `return true;` и закрывающей `}`: дальше идёт определение RunSuite40Sam65 внутри тела — файл не собирается.
[major] sdk/include/dota/entities.hpp:514 — Team() делегирует GetTeamNum(), оба живут в одном классе: канон §4.2 (одно имя, X вместо GetX) и собственный canon_names.md:18-20 нарушены, утверждение о нулевом свипе ложно.
[major] sdk/include/dota/entities.hpp:566 — core-аксессоры (Health/Mana/Pos/…) возвращают дефолты (0/пустой Vector), а не Option при полуинициализированной сущности: требование §4.4 не выполнено, закрыто только комментарием в low.hpp.
[major] sdk/include/dota/umbrella_parity.hpp:27 — §4.3 не сделан: тела trackers/orders/Humanizer/Camps остаются в шиме, канонические дома пусты (ActiveParticlesInto есть только в шиме), распуска нет, условия ревью #3 не выполнено.
[major] tool

### Раунд 2
### Часть 1/6
VERDICT: REQUEST_CHANGES
[critical] plugins/safe_auto_farmer.cpp:422 — `nuke.ability.CastRange().units`: `INuke::ability` это `CAbility` ([traits.hpp](/home/muse/worktrees/SAM-63/sdk/include/dota/traits.hpp:11)), а `CAbility::CastRange()` возвращает `float` ([entities.hpp](/home/muse/worktrees/SAM-63/sdk/include/dota/entities.hpp:1059)) — у `float` нет поля `units`, TU не соберётся; это новая ошибка миграции `GetCastRange()` → `CastRange().units` в этом diff.
[critical] sdk/include/dota/tactical_intelligence.hpp:1123 — `ab.CastRange().units`: `ab` объявлен как `const CAbility&` (стр. 1100), тот же `float`-`CastRange()` — не компилируется (`.units` есть только у `CAbilityBase::CastRange()`, возвращающего `Distance`).
[major] tests/fentanyl_sdk_tests.cpp:11582 — `RunSuite40Sam63` по-прежнему не исполняет `OnUpdate` эталонов: в тестах нет ни одного обращения к `Sam63*` классам, сьют вручную повторяет цепочки (`World::LocalHero` → `As<Lion>` → `Sequencer`, `BestLastHit`, `PathDanger`, par-скоринг) и штатные гарды, поэтому gate «все 4 эталона проходят MockWorld-тесты» не доказан — находка раунда 1 не закрыта.

### Часть 2/6
VERDICT: REQUEST_CHANGES
[major] tests/fentanyl_sdk_tests.cpp:11582 — RunSuite40Sam63 по-прежнему не исполняет Sam63*::OnUpdate, а вручную повторяет цепочки эталонов, поэтому гейт «эталоны проходят MockWorld-тесты» не доказан; проверки (c)/(d) пусты (пустой хвост телепортов проходит тривиально, `verdict.retreat || par_retreat` не доказывает влияние скоринг-вывода, low::EmitOrder выдаётся безусловно).
[major] sdk/include/dota/entities.hpp:562 — §4.4 не закрыт: Health()/Mana()/Pos() по-прежнему возвращают 0/пустой вектор при отсутствии данных (признано комментарием на стр. 595–597), а TryHealth()/TryMana()/TryPos() — второе имя, а не канонический Option-аксессор из задачи.
[minor] sdk/include/dota/core_entities.hpp:753 — плоские алиасы Bottle::GetRuneType/PowerTreads::GetStat/NPC::GetPhysicalArmor и др. дублируют канонные RuneType()/Stat()/GetPhysicalArmor() вторым именем с префиксом Get, вопреки духу §4.2 (одно имя) и поправке владельца о запрете фасадов.
[minor] plugins/sam63_threat_par_low.cpp:70 — «отход» ведёт в Vec3{here.x*2.0f, ...} — зеркалирование собственной позиции через начало координат, а не к фонтану/безопасной точке, поэтому low-эталон (г) не является рабочей декомпозицией core-решения.

### Часть 3/6
VERDICT: REQUEST_CHANGES
[major] tests/fentanyl_sdk_tests.cpp:11582 — RunSuite40Sam63 по-прежнему не исполняет коды эталонов Sam63*::OnUpdate, а вручную повторяет цепочки (LocalHero/As/Sequencer/BestLastHit/PathDanger/par_for), гарды и ветки wait/курсора обходятся копии логики; гейт «эталоны проходят MockWorld-тесты» не доказан.
[major] sdk/include/dota/entities.hpp:598 — Health()/MaxHealth()/Pos()/Mana() по-прежнему возвращают дефолты (0/нулевой вектор) при полуинициализированной сущности, а Option отдаётся лишь в opt-in TryHealth/TryPos/TryMana; требование §4.4 «аксессоры возвращают Option при отсутствии д

### Раунд 3
Ревьюер сам выбрал, что читать: 33 из 65 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/2
VERDICT: REQUEST_CHANGES
[major] sdk/include/dota/entities.hpp:562 — §4.4 по-прежнему не закрыт: Health()/MaxHealth()/Pos() возвращают 0/нулевой вектор при отсутствии данных, а Option отдаётся лишь во втором имени TryHealth()/TryPos() (стр. 598–626, TryMana у CNPC аналогично); канонический аксессуар по задаче должен возвращать Option, а не держать hot-path-дефолт с opt-in обёрткой.
[major] plugins/sam63_lion_combo_low.cpp:1 — low-эталон (а-low) прямо признаёт упрощение: реализован только один родовой шаг «первое готовое заклинание», а не полное комбо Lion Voodoo→Impale→Finger; плюс все касты идут CastTarget (стр. 62), хотя Impale — Point/AoE и требует CastPosition (как делает core Sequencer), то есть эталон пишется целиком на low только костылём вопреки критерию приёмки и запрету упрощений.
[major] plugins/sam63_threat_par_low.cpp:56 — шаг Ньютона для sqrt заведомо неверен: при g=r*0.5 после одной итерации получается ≈0.25r+1 вместо sqrt(r) (многократное завышение дистанции), порог tagged_>0.5 на таком скоринге бессмысленен; low-эталон (г) не является рабочей декомпозицией core par-скоринга, а лишь иллюстрацией с сломанной математикой.

### Часть 2/2
VERDICT: APPROVE

[minor] sdk/include/dota/entities.hpp:562,570,609 — Health()/MaxHealth()/Pos() и CNPC::Mana() по-прежнему возвращают 0/пустой вектор при отсутствии данных (признано комментарием 595–597), а §4.4 требует «аксессоры возвращают Option при отсутствии данных»; Option отдаётся лишь вторым именем TryHealth/TryMaxHealth/TryPos/TryMana (598–626, 1556) + low::GetField. Фаза Spawning/OnNpcSpawned в diff не изменилась.
[minor] sdk/include/dota/core_entities.hpp:753,764-772,789-790,795 — плоские Get-алиасы как второе имя канона (NPC::GetItemById/GetAbilityById/GetModifierById поверх методов CNPC, Ability::GetOwnerNPC поверх CAbility::GetOwnerNPC, Item::GetCost поверх CItem::GetCost) — против духа §4.2 «одно имя», хотя буквального пара X()/GetX() в одном классе нет; Bottle::GetRuneType/PowerTreads::GetStat/Tower::GetAttackTarget/NPC::HasScepter/HasShard/Player::Local из прошлой находки закрыты (только RuneType()/Stat()/AttackTarget()/методы/Players::Local).

### Раунд 4
Ревьюер сам выбрал, что читать: 38 из 67 файлов (остальное по его разведке для вердикта не нужно).

### Часть 1/3
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/script.hpp:235, sdk/include/dota/query.hpp:415,427, sdk/include/dota/arena_soa.hpp:117, sdk/include/dota/channel_state.hpp:68, sdk/include/dota/context.hpp:221, sdk/include/dota/clash.hpp:47, sdk/include/dota/map_aware.hpp:189 — миграция §4.4 на `fn::Option` (`Health()/Pos()/Mana()` возвращают `Option`, без конверсии в значение) неполная: внутренние заголовки SDK по-прежнему передают `me.Pos()`/`target.Pos()` как `Vector`/`WorldPos` без `.ValueOr(...)`; `fn::Option` не конвертируется в `T`, дерево не соберётся (канон в entities.hpp:564,606,1526 закрыт — сломаны именно места вызовов).
[critical] plugins/sam63_threat_par.cpp:29-30, plugins/sam63_map_aware.cpp:36,45 — эталоны (в)/(г) сами не компилируются после смены сигнатур: `static_cast<float>(me.Health())`, `const Vector here = me.Pos()` при `Option`-типах; gate «все 4 эталона собираются» не выполнен.
[major] plugins/sam63_lion_combo_low.cpp:8-10,62 — находка раунда 3 не закрыта: файл сам признаёт упрощение («показан один шаг», полный пул — работа core) и все касты идут `CastTarget`, хотя Impale — Point/AoE и требует `CastPosition`; критерий «эталон целиком на low без костылей» не доказан.
[major] plugins/sam63_threat_par_low.cpp:49-53 — находка раунда 3 не закрыта: «sqrt-free» шаг Ньютона `g=r*0.5; g=0.5*(g+r/g)` после одной итерации даёт ≈0.25r+1 вместо sqrt(r), скоринг завышает дистанцию на порядки и порог `tagged_>0.5` бессмысленен; low-эталон (г) не является рабочей декомпозицией core-решения.
[minor] sdk/include/dota/core_entities.hpp:767-790 — плоские `Get`-алиасы как второе имя канона (`NPC::GetItemById/GetAbilityById/GetModifierById`, `Ability::GetOwnerNPC`, `Item::GetCost`) по-прежнему живут; §4.4 в entities.hpp закрыт (`Health()/Pos()/Mana()` — `Option`, `TryHealth/TryPos/TryMana` удалены).

### Часть 2/3
VERDICT: REQUEST_CHANGES
[critical] sdk/include/dota/traits.hpp:176 — `float mana = Mana();` не соберётся: `Mana()` теперь `fn::Option<float>` (entities.hpp:1527), у Option нет конверсии в float; нужен `Mana().ValueOr(...)` — миграция §4.4 недоделана в SDK-шапке.
[critical] plugins/sam63_threat_par.cpp:29-30 — `static_cast<float>(me.Health())` и `const Vector here = me.Pos();` не соберутся: `Health()/Pos()` возвращают `Option`, эталон (г) сломан канон-миграцией.
[critical] plugins/sam63_map_aware.cpp:36,45 — `const Vector here = me.Pos();` не соберётся (Option<Vector> в Vector), эталон (в) сломан миграцией §4.4.
[critical] tests/fentanyl_sdk_tests.cpp:11759 — `const Vector here = me.Pos();` в RunSuite40Sam63 не соберётся, гейт «эталоны проходят MockWorld-тесты» не доказан.
[critical] plugins/tinker_brain.cpp:223,447,456,480,489,874,884 — `static_cast<float>(me.Health())` и `me.Mana()` как скаляры не соберутся после возврата Option; то же в plugins/b2_probe.cpp:73,105, plugins/sam68_tinker_farm.cpp:155, plugins/safe_auto

Проверь по текущему diff, что эти находки закрыты. НЕ поднимай заново то, что уже исправлено. REQUEST_CHANGES — только за по-прежнему открытые или новые critical/major.

## План автора (PLAN.md)
# SAM-63 — план (2026-12-06, продолжение; shell мёртв: только правки, CI у поллера)

Контекст: поправка владельца отменяет фасады и kCapRaw-стены; три публичных
слоя low/core/high. umbrella_parity.hpp — шим (не трогать структуру).
SAM-62 уже в дереве (orders L0/L1/L2, units, types) — эти файлы не трогать.

Что уже сделано прошлой попыткой (не переделывать):
- low.hpp (публичный low 1:1), omni включает low + combo/farm/map_aware/threat
- 4 эталона в plugins/sam63_*.cpp, docs/plugin-authoring.md, parity_coverage.md
- Канон-имена в классах (GetX-дубли удалены), OnEntityCreate/OnNpcSpawned есть

Остаток (проверено чтением кода, без сборки):
1. [x] Разбор: GetX() удалены, но 5 вызовов в плагинах сломаны (красный CI):
   starter_script:113, sam68_tinker_farm:138, sam68_ward_tri:62+77,
   b2_probe:73+105; плюс example_umbrella:101 GetUnitName; плюс stale-комменты
   combo.hpp:5-7, types.hpp:363-366, farm.hpp:10.
2. [x] Миграция п.1: GetAbsOrigin→Pos, GetTeamNum→Team, GetUnitName→Name
   (семантика 1:1, те же вербы). Stale-комменты → канон. Финальный свип
   GetX по sdk/plugins/tests/host — ноль совпадений.
3. [x] RunSuite40 в tests/fentanyl_sdk_tests.cpp + вызов в main:
   (a) Lion: LocalHero→As<Lion>→EnemiesOf-цепочка→ClosestTo→pool→Sequencer
       Start/Tick(Fired,Waiting)→MockPopOrders≥1, issuer==me.
   (b) Farm: BestLastHit→creep match→AttackTarget→1 ордер AttackTarget.
   (c) Map-aware: TeleportsInto+курсор→PathDanger детерминирован→
       low::EmitOrder→MoveToPosition loopback.
   (d) Threat: SnapshotNow(has_tick,count)→par_for скоринг детерминирован→
       ранение→ShouldRetreat→EscapeMove loopback.
   Все символы сверены с заголовками и моком (SoA, MockAddAction,
   MockUpdateUnit, MockSetActionCooldown, HasOrder/PopAllOrders).
4. [x] Док: короткий Spawning-нюанс (§4.4) в plugin-authoring.md; статус
   в tools/check/canon_names.md (миграция выполнена).
5. [ ] НЕ делать (сознательно): detail/raw.hpp+kCapRaw (отменено поправкой),
   роспуск umbrella-секций (шим подтверждён ревью), правки файлов SAM-62,
   новые OBJ-plumbing/гейты (нетранзитивный риск без сборки).
   Открытые пункты: живой-проверки быть не может — в отчёте пункт
   «нужна живая проверка владельца» для поведения эталонов в игре.


## Состав PR (git diff --stat против `dev`)
```
 TASK-CONFLICT-2.md                             |   19 +
 TASK-SURVEY-3.md                               |  183 +++-
 TASK-SURVEY-4.md                               |  241 +++++
 TASK-SURVEY-5.md                               |  265 ++++++
 docs/plugin-authoring.md                       |   94 +-
 plugins/b2_probe.cpp                           |    4 +-
 plugins/clean_mod_example.cpp                  |    6 +-
 plugins/easy_script.cpp                        |    2 +-
 plugins/example_umbrella.cpp                   |    4 +-
 plugins/first_script.cpp                       |    2 +-
 plugins/hud_augmenter.cpp                      |    2 +-
 plugins/industrial_showcase.cpp                |   10 +-
 plugins/safe_auto_farmer.cpp                   |   18 +-
 plugins/sam63_farm_assist.cpp                  |   35 +
 plugins/sam63_farm_assist_low.cpp              |   57 ++
 plugins/sam63_lion_combo.cpp                   |   53 ++
 plugins/sam63_lion_combo_low.cpp               |  115 +++
 plugins/sam63_map_aware.cpp                    |   66 ++
 plugins/sam63_map_aware_low.cpp                |   79 ++
 plugins/sam63_threat_par.cpp                   |   70 ++
 plugins/sam63_threat_par_low.cpp               |   94 ++
 plugins/sam68_stacker.cpp                      |    9 +-
 plugins/sam68_tinker_farm.cpp                  |   14 +-
 plugins/sam68_ward_tri.cpp                     |    4 +-
 plugins/starter_script.cpp                     |    2 +-
 plugins/tinker_brain.cpp                       |  153 +--
 plugins/tinker_typed_controller.cpp            |    2 +-
 plugins/universal_guardian.cpp                 |    2 +-
 sdk/include/dota/arena_soa.hpp                 |    7 +-
 sdk/include/dota/automation.hpp                |   18 +-
 sdk/include/dota/channel_state.hpp             |    7 +-
 sdk/include/dota/clash.hpp                     |   91 +-
 sdk/include/dota/combat.hpp                    |   25 +-
 sdk/include/dota/combo.hpp                     |   23 +-
 sdk/include/dota/context.hpp                   |    3 +-
 sdk/include/dota/core_entities.hpp             |  268 +++++-
 sdk/include/dota/core_objects.hpp              |   16 +-
 sdk/include/dota/damage.hpp                    |   14 +-
 sdk/include/dota/dx.hpp                        |   43 +-
 sdk/include/dota/dx_combo.hpp                  |    2 +-
 sdk/include/dota/engine_io.hpp                 |  163 +++-
 sdk/include/dota/entities.hpp                  |  256 ++---
 sdk/include/dota/farm.hpp                      |   15 +-
 sdk/include/dota/generated/items/items.gen.hpp |    2 +-
 sdk/include/dota/hud_ui.hpp                    |    2 +-
 sdk/include/dota/human.hpp                     |   52 +-
 sdk/include/dota/low.hpp                       |  301 ++++++
 sdk/include/dota/map_aware.hpp                 |   33 +-
 sdk/include/dota/match_objects.hpp             |    2 +-
 sdk/include/dota/monitors.hpp                  |  121 ++-
 sdk/include/dota/nav_anim.hpp                  |    2 +-
 sdk/include/dota/omni.hpp                      |    2 +-
 sdk/include/dota/orders.hpp                    |  128 ++-
 sdk/include/dota/play.hpp                      |   16 +-
 sdk/include/dota/player_economy.hpp            |   45 +-
 sdk/include/dota/prediction.hpp                |   31 +-
 sdk/include/dota/query.hpp                     |   61 +-
 sdk/include/dota/save_select.hpp               |    6 +-
 sdk/include/dota/script.hpp                    |    8 +-
 sdk/include/dota/services.hpp                  |  148 +++
 sdk/include/dota/tactical_intelligence.hpp     |   55 +-
 sdk/include/dota/targeting.hpp                 |    4 +-
 sdk/include/dota/threat.hpp                    |   19 +-
 sdk/include/dota/traits.hpp                    |    7 +-
 sdk/include/dota/types.hpp                     |    2 +-
 sdk/include/dota/umbrella_parity.hpp           | 1213 +-----------------------
 sdk/include/dota/vscript_entities.hpp          |    6 +-
 sdk/include/dota/vscript_global.hpp            |    2 +-
 sdk/include/dota/world_objects.hpp             |  208 +++-
 tests/fentanyl_sdk_tests.cpp                   |  371 +++++++-
 tests/test_omni_plugin.cpp                     |   16 +-
 tools/check/canon_names.md                     |  105 ++
 tools/check/parity_coverage.md                 |   28 +
 tools/codegen-rs/src/items.rs                  |    2 +-
 74 files changed, 3803 insertions(+), 1751 deletions(-)

```

## Что сделать
Составь список файлов, которые тебе реально нужны для вердикта по этой задаче. Формат — только строки вида:
`NEED: <путь>` — файл целиком, или `NEED: <папка/>` — все файлы папки.
- Проси всё, где есть исполняемая логика, конфиги, workflows, миграции, и всё, что задача прямо называет.
- Смело пропускай: сгенерированный код, пачки данных и ассетов, чистые переименования, вендорщину (third_party), если задача её не трогает, тесты-фикстуры без логики.
- Сомневаешься — проси: цена лишнего файла ниже цены пропущенного бага.
- Если по составу и задаче вердикт очевиден без чтения кода — можно сразу вердикт в обычном формате ревью: первая строка `VERDICT: APPROVE` или `VERDICT: REQUEST_CHANGES`, дальше находки.
Без прозы: только строки NEED и/или вердикт-блок.