# Fentanyl SDK — документация

- [Руководство автора плагинов](plugin-authoring.md) — модель мира, lifecycle, API, COFF, hot reload, UI, async, встроенные модули хоста.
- [Кулинарная книга](cookbook.md) — готовые рецепты: ластхит, комбо, эвейд, руны, варды, покупки, UI, события.
- [Базовые игровые объекты](core-objects.md) — `CGameRules`, `CPlayerResource`, `CPlayerController`, `CInventory` и data-driven `dota::fields` script-surface.
- `script.hpp` — краткая карта API (внутри `sdk/include/dota/script.hpp`).
- `just docs` / `just docs-full` — Doxygen-справочник по заголовкам.

Документация рассчитана на C++20 и плагины двух видов:

- `.dll` — обычная shared library с CRT/STL (host-DLL среда);
- `.obj` / `.coff` — CRT-free модуль, загружаемый `CoffLoader` (свой `fn::` mini-STL).

Инварианты проекта: без захардкоженных RVA/смещений/магических строк, только `SchemaSystem_001` + PE-паттерны + compile-time FNV-1a ID; generated-заголовки не правятся руками.
