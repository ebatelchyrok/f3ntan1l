# Fentanyl SDK — Архитектурные инварианты и стандарты разработки

## 1. Идентичность и канонические пространства имён
- Проект называется строго **Fentanyl** (`fentanyl`), никогда не использовать legacy-название `nexus`.
- Канонические пространства имён пользовательского API: `dota::` (доменная модель Dota 2) и `fn::` (изолированная микро-STL без зависимости от CRT).
- Пространства имён `sdk::` и `nx::` поддерживаются исключительно как тонкие алиасы обратной совместимости; все новые типы, хелперы и плагины пишутся в `dota::` и `fn::`.

## 2. Инвариант Zero-Hardcode и Zero-Magic-Strings
- В заголовках `sdk/` и в плагинах `plugins/` **запрещены**:
  - захардкоженные RVA, смещения полей структур и индексы таблиц виртуальных методов (`0x...`, `+ 0x10`, сырые указательные сдвиги);
  - магические числовые константы игровой механики (использовать типизированные литералы и `static constexpr` структуры конфигурации);
  - новые строковые доменные вызовы (`GetItem("...")`, `GetAbility("...")`, `GetModifier("...")`, `Special("...")`).
- Любые адреса движка и смещения полей разрешаются исключительно через PE-паттерны ([_patterns.hpp](file:///g:/proj/projects/fentynil/third_party/internal-sdk/_patterns.hpp), [_globals.hpp](file:///g:/proj/projects/fentynil/third_party/internal-sdk/_globals.hpp)) и кэшируемый `SchemaSystem_001` (`Hash32 -> offset`).
- Доменные сущности, способности, предметы, модификаторы и параметры идентифицируются строго через compile-time `FNV-1a` enum-идентификаторы (`ItemId`, `AbilityId`, `BuffId`, `HeroId`, `UnitClassId`, `SpecialKey`).

## 3. Dual-Backend совместимость и чистота COFF `.obj`
- Каждый публичный заголовок `sdk/include/` обязан одинаково корректно собираться и работать в обоих режимах:
  - **Direct DLL** (`DOTA_BACKEND_DIRECT`);
  - **CRT-free COFF `.obj`** (`DOTA_BUILD_COFF`, ключи MSVC `/Zl /GS- /EHs-c- /GR-`).
- Запреты в `sdk/include/` и `plugins/`:
  - никаких C++ исключений (`throw`, `try`/`catch`) и RTTI (`dynamic_cast`, `typeid`);
  - никаких стандартных контейнеров CRT/STL с дефолтным аллокатором (`std::vector`, `std::string`, `std::unordered_map`, `std::function`); использовать `fn::Vec`, `fn::SmallVec`, `fn::StrBuf`, `fn::FlatMap`, `fn::RingBuffer`, `fn::Option`, `fn::Result`, `dota::UnitStream`.
- Каждый `.obj` модуль после сборки обязан проходить строгий аудит `CoffLoader`:
  - наличие точки входа `DotaPluginEntry`;
  - внешние символы только из белого списка `LookupSafeCoffExternal` + `__ImageBase`;
  - ноль неподдерживаемых релокаций и ноль таблиц раскрутки `__CxxFrameHandler4`.
- Все подписки `Hook_Subscribe`, меню-коллбэки и перехватчики пакетов плагина обязаны регистрироваться с RAII/авто-отпиской и гарантированно освобождаться в `OnUnload`.

## 4. Эргономика, C++20/23 и единый ABI-источник
- Все обёртки доменных сущностей (`CEntity`, `CNPC`, `CHero`, `CAbility`, `CItem`, `CPlayer`, `CTree`, `CRune`, `CThinker` и сгенерированные классы) — тривиально копируемые value-типы размером 8 байт (`Handle`) без vtable.
- Строгие типы единиц измерения (`Distance`, `Duration`, `Damage`, `Mana`, `Health`, `AngleDeg`, `Gold`) с `<=>` **обязаны** явно объявлять `constexpr bool operator==(const T&) const = default;` при наличии `friend operator==(T, float)`, чтобы C++20 не подавлял сравнение двух одинаковых типов.
- Расширение бинарного интерфейса между `fentanyl_host` и плагинами выполняется **только** через единый X-Macro реестр `DOTA_SDK_API_TABLE(X)` в [bridge_def.hpp](file:///g:/proj/projects/fentynil/sdk/include/dota/detail/bridge_def.hpp) с обязательным инкрементом `kCurrentApiVersion`.

## 5. Инвариант Zero Syntactic User Macros
- В `sdk/include/` и `plugins/` **запрещено** вводить синтаксические пользовательские макросы управления потоком или скоуп-гардов (`FN_TRY`, `FN_LET`, `FN_DEFER` и аналоги).
- Для обработки ошибок, ресурсной безопасности, композиции и сопоставления с образцом использовать строго чистый C++20:
  - CTAD скоуп-гард `fn::Defer` вместо макросов отложенного выполнения;
  - нативный `co_await` поверх `fn::Option` / `fn::Result` (без исключений и `__CxxFrameHandler4`);
  - конвейерную композицию через `operator|` (`fn::exec`);
  - алгебраические типы и сопоставление с образцом через `fn::Variant` + `fn::Match`.
- Единственные допустимые макросы в SDK — служебный ABI X-Macro реестр `DOTA_SDK_API_TABLE(X)`, экспортные/TLS атрибуты и диагностические ассерты (`FN_ASSERT`).

## 6. Слой dota::unsafe (SAM-U)
- Сырой доступ (память по адресу, сигнатуры, вызов виртуальных методов, детуры/VMT-хуки) живёт только в `<dota/unsafe.hpp>` и подключается из `plugins/experimental/` или `plugins/unsafe/`; в `core`/`high` его нет.
- Каждая операция несёт `unsafe::why<"причина">` и возвращает `fn::Result<T, Fault>`/`fn::Option`; причина попадает в реестр хоста и в `just unsafe-report`.
- Вербы доступны модулю только при выданном хостом И объявленном в манифесте (`DotaPluginCaps`) `kCapRaw`; плагин не может повысить права вербом. Подробности: `docs/unsafe.md`.

## Code Map
- `src` - application source
- `tests` - automated tests
- `docs` - project documentation

## Conventions
- Use ESM `export` syntax for TypeScript enums.
