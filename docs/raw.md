# dota::raw — слой для экспертов (SAM-U)

Заголовок: `#include <dota/raw.hpp>` (в `<dota/dota.hpp>` не входит, подключение видно гейту).
Реализует раздел 10 `docs/sdk_next_steps.md` (U-01..U-07). Пример: `plugins/experimental/expert_probe.cpp`.

Правило слоя: любое «нельзя» в `core` превращается в «можно в `raw` с причиной и отчётом».
Безопасность хоста остаётся нетронутой: нет самоповышения прав, нет обхода песочницы COFF.

## Что дают вербы

| ID | Верб (CoreApiTable) | Обёртка | Что делает |
|---|---|---|---|
| U-01 | `Mem_ReadGuarded`, `Mem_WriteGuarded` | `Peek<T>`, `Read`, `Poke`, `Write`, `Follow` | чтение/запись под SEH, проверка страниц, лимит 16 МиБ; запись не патчит код/RO-страницы |
| U-02 | `Unsafe_Guard` | `VCall<R(Args...)>`, `CallAt<R(Args...)>`, `VSlot` | вызов функции/виртуального метода: типизированный thunk плагина внутри SEH-острова хоста |
| U-03 | `Pattern_Resolve` | `FindPattern`, `ResolveRel32` | libhat хоста, exactly-once, кэш, «нашлось N раз» |
| U-04 | `Detour_*`, `VmtHook_*` | `Detour<Sig>`, `VmtHook<Sig>` | detour — safetyhook, VMT — PolyHook, RAII, трамплин до оригинала |
| U-05 | (`Schema_ResolveRawPtr`) | `RawOf(Handle)`, `HandleOf(Addr)` | хэндл ↔ сырой адрес; `Follow` идёт по цепочкам указателей |
| U-06 | `Module_Info` | `ModuleInfo`, `ModuleView::Section` | база, размер и секции модуля |
| U-07 | — | `<dota/raw.hpp>` | единая точка входа; `raw::ledger` читает реестр причин |
| A-23 | `Schema_ReadField` внутри `Unsafe_Guard` | `Field`, `Step`, `Cancel`, `Table` | сырое поле схемы по `FieldId`, ручные шаги задачи, прямой доступ к X-таблице; причина в реестре (`verb=Call`) |

`UtlVector`/`GlobalRef<T>` из U-05 (view по `Addr`) не входят в этот PR: они зависят от N-04 (`schema::UtlVector`).
`raw::Lease<T>` (копия с тиком жизни) тоже отложен; `Peek<T>` даёт копию без висячей ссылки.

## Контракт

1. **Причина обязательна.** Первый аргумент каждой операции — `raw::why<"текст">` (строка как NTTP, без макросов).
   Текст попадает в реестр хоста (`Unsafe_LedgerAt`, лог `[Fentanyl][raw]`) и в отчёт сборки.
2. **Ошибка — значение.** Все операции возвращают `fn::Result<T, Fault>` или `fn::Option<T>`.
   `Fault{kind, addr, code}`: `Access`, `Guard`, `Misaligned`, `Illegal`, `Arith`, `Other` (SEH), `BadArgs`, `NotFound`,
   `Ambiguous` (сигнатура нашлась больше одного раза), `Denied` (нет `kCapRaw`), `HookFailed`.
3. **Capability `kCapRaw`** (`dota/coff_caps.hpp`) действует, только если выполнены оба условия:
   - хост выдал бит. Политика `kCapDefault`: dev и локальные сборки — выдаёт, релизные (`FENTANYL_RELEASE_BUILD`) — нет. Макрос выставляет `buck2 build -c fentanyl.release=true` (`bzl/dota_rules.bzl`); CI собирает так шаг «Package dist».
     `kCapAll` бит не содержит: старые вызовы `LoadPluginEx(path, kCapAll, ..)` сырых вербов молча не получают;
     `kCapAllRaw` включает его явно (локальная разработка, плагины, подписанные владельцем);
   - плагин объявил потребность в манифесте — одна строка в `.cpp`:
     `DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = dota::raw::kManifestCaps;`
   Без любого из условий указатели вербов в таблице модуля равны `nullptr`, а обёртки возвращают `Err(Denied)`.
   Объявленный, но не выданный бит пишется в отладочный вывод загрузчика. Выдать бит вербом нельзя.
4. **Хуки RAII и sweep.** `Detour`/`VmtHook` снимаются в деструкторе; хост дополнительно снимает хуки модуля в
   `ClearCoffOwnership` до освобождения образа плагина, чтобы трамплин не вёл в выгруженный код.
5. **COFF-аудит не отключается.** `raw.hpp` собирается как обычный CRT-free `.obj`: внешние символы только из
   белого списка (`memcpy` для копий больших `T`), без исключений и RTTI.
6. **DLL-плагины** (Direct backend) получают полную таблицу хоста, как и раньше; манифест для них не проверяется.
   Manual-map тоже не читает манифест: сырых вербов у такого модуля нет.

## Отчёт и гейт

`just raw-report` (или `python tools/raw_report.py --check`) печатает таблицу «файл:строка | причина» и падает, если:
подключён `raw.hpp` без `DotaPluginCaps`; вызов без `why<"..">`; причина короче 8 символов;
подключение вне `plugins/experimental/` и `plugins/unsafe/`.

Рантайм-часть (то, что видит инспектор): `raw::ledger::Count()/At(i)` — причина, владелец-модуль, последний адрес,
число вызовов и сбоев.

## ABI

+11 вербов в конец `DOTA_SDK_API_TABLE` (549 → 560), `kCurrentApiVersion` 0x001A → 0x001B, pin `0xd7cb709f`.
Реализация хоста: `host/unsafe/unsafe_ops.cpp` собирается отдельной статической библиотекой `//host:host_unsafe`
с `/std:c++latest` (safetyhook и libhat требуют `std::expected`; VMT-хуки — PolyHook `VTableSwapHook`); в `//host:fentanyl_host` (C++20) попадают только POD.

## Проверка

- `tests/raw_header_test.cpp` — логика заголовка на фейковой таблице (без хоста): `Reason`, `Err` вместо падения,
  `Denied`, маршалинг `VCall`/`CallAt` (float, void, `this`), RAII `Detour`,
  `Field` по `FieldId` (без строк в месте вызова) и причина `Step`/`Cancel`/`Table`
  в реестре фейка (все четыре идут через `Unsafe_Guard`).
- Suite RAW в `tests/fentanyl_sdk_tests.cpp` — реальный хост: SEH на нулевой странице и при падении цели,
  `FindPattern` по якорю в образе теста (exactly-once, Ambiguous, NotFound, кэш), `Detour` на RWX-заглушке,
  `VmtHook` на поддельной vtable, реестр причин, матрица `kCapRaw` (выдан+объявлен / не выдан / не объявлен);
  секция A-23: `Field` читает мок-поле, причина видна в реестре, а с занулённым
  `Unsafe_Guard` (таблица модуля без `kCapRaw`) все четыре отказывают.

## Что не покрыто

- Колбэк `Detour` в COFF вызывается напрямую из трамплина safetyhook (thunk хоста не вставлен): сбой внутри колбэка
  не ловится SEH хоста так, как ловится вызов через `Unsafe_Guard`.
- В инспекторе (overlay) причины пока доступны через `Unsafe_LedgerAt`, отдельной вкладки нет.
- Собрано и проверено только синтаксически на Linux (`tests/raw_header_test` запускался; `host/unsafe/unsafe_ops.cpp`
  разобран gcc с заглушками Windows API); сборка MSVC/Buck и запуск Suite RAW остаются за CI на Windows.
