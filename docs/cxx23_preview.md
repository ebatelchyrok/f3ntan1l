# Переход на C++23 preview: состояние

Продолжение раздела 9 `docs/sdk_next_steps.md` (PR #104). Этот файл фиксирует, что сделано и что осталось.

## Решение

SDK и плагины остаются на `/std:c++20`. Пока добавлен **пробный контур** для `/std:c++23preview`, который ничего не блокирует:

| Что | Где |
|---|---|
| Пробный TU: `this auto&&`, `a[x, y]`, `static operator()`/`[]`, `[[assume]]`, `if consteval`. Без STL | `tests/cxx23/cxx23_probe.cpp` |
| Весь публичный SDK (`dota/omni.hpp`) под C++23 | `tests/cxx23/sdk_cxx23.cpp` |
| Драйвер: собирает оба TU в DLL- и COFF-флагах из `bzl/dota_rules.bzl`, проверяет версию `cl.exe` (≥ 19.51 = тулсет 14.51), смотрит неопределённые внешние символы COFF `.obj` и падает на `__CxxFrameHandler*`, `__GSHandler`, `__security_*`, `__std_*`, RTTI | `tools/cxx23_probe.py`, `just cxx23-probe` |
| CI-job `cxx23-probe` на `windows-2025-vs2026`, `continue-on-error: true` | `.github/workflows/ci.yml` |
| Страховка раскладки типов моста (`sizeof`/`alignof`/trivially copyable для `Handle`, `Vec3`, `HeroInfo`, `AbilityVData`, `string_view`, `span`, enum'ы таблицы) | `sdk/include/dota/detail/abi_layout.hpp` |

## Тулчейн

Закреплённый тулчейн отвергает `/std:c++23` (`tests/BUCK`, `third_party/safetyhook/BUCK`). Основной job `build-test` идёт на `windows-2022`
(VS 2022, тулсет 14.4x), `/std:c++23preview` там не проверен и, по описанию MSVC 14.51, ожидаемо недоступен. Поэтому:

1. Основной контур не трогали. Версия Build Tools в `build-test` по-прежнему определяется образом раннера и **не закреплена**.
2. Пробный job идёт на образе с VS 2026 и сам печатает версию `cl.exe`; если она ниже 19.51, драйвер выходит с кодом 2 и сообщением об обновлении.
3. Перенос `build-test` на 14.51+ и закрепление версии (`msvc-dev-cmd` с `toolset:`) — отдельный PR после первого зелёного прогона пробного job.

## Что не проверено (нужен Windows)

Локально (Linux, clang) проверено только, что пробный TU корректен как C++23, а `omni.hpp` даёт те же ошибки под `-std=c++20` и `-std=c++23`
(они не связаны со стандартом: clang на Linux не собирает Windows-часть SDK). Поведение MSVC 14.51 покажет первый прогон CI.
Значения в `abi_layout.hpp` взяты из clang на x64 с фиксированной шириной полей; MSVC должен дать те же числа, CI подтвердит.

## Дальше

- Два зелёных прогона `cxx23-probe` → переключить `DOTA_BASE_COMPILER_FLAGS` на `/std:c++23preview` одним коммитом, без `#if` (раздел 9.4 п.7).
- `tools/compile_fail.py` и `justfile` (clang `-std=c++20`) → `-std=c++23` в том же PR.
- Затем точечно deducing this в `Option/Result/Vec` (E-41), с бенчмарком SAM-100 и бюджетом `fn`.
- STL-типы C++23 (`expected`, `generator`, `flat_map`, `print`) не вводятся.
