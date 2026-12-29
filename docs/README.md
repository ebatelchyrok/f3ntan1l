# Fentanyl SDK — документация

- [Лёгкий старт за 10 минут (без реверса)](dx_quickstart.md) — только `dota::dx`, копипаста + таблицы «хочу → код».
- [Руководство автора плагинов](plugin-authoring.md) — модель мира, lifecycle, API, COFF, hot reload, UI, async, встроенные модули хоста.
- [Кулинарная книга](cookbook.md) — готовые рецепты: ластхит, комбо, эвейд, руны, варды, покупки, UI, события.
- [Базовые игровые объекты](core-objects.md) — `CGameRules`, `CPlayerResource`, `CPlayerController`, `CInventory` и data-driven `dota::fields` script-surface.
- [Как устроено ядро после волны 0](wave0_core.md) — загрузчик, X-таблица, исполнитель, кольцо снимков, шлюз (1 страница, SAM-167).
- [Как устроен мир Dota 2 после волны 5](wave5_world.md) — граф мира, навигация и Eta, Source 2, каталог 40 областей §24 и гейт полноты (1 страница, SAM-154).
- [Как устроен интеллект после волны 6](wave6_intelligence.md) — ветви мира, доска знаний, поиск, бэктест плана на записях и объяснение через `g.Rec().Decision` (1 страница, SAM-155).
- [Оптимизация сборки](build-optimization.md) — области `just build*`, sccache, Ninja-путь для кодогена, sparse-профиль.
- `script.hpp` — краткая карта API (внутри `sdk/include/dota/script.hpp`).
- Doxygen-справочник по заголовкам — напрямую `doxygen docs/doxygen/Doxyfile` (`just docs` удалён вместе с Python-слоем).

Документация рассчитана на C++20 и плагины двух видов:

- `.dll` — обычная shared library с CRT/STL (host-DLL среда);
- `.obj` / `.coff` — CRT-free модуль, загружаемый `CoffLoader` (свой `fn::` mini-STL).

Инварианты проекта: без захардкоженных RVA/смещений/магических строк, только `SchemaSystem_001` + PE-паттерны + compile-time FNV-1a ID; generated-заголовки не правятся руками.

Раскладка generated-заголовков (compile-time, не unity):

- `dota/generated/heroes/<hero>.gen.hpp` — один герой на файл, тянет только
  свои ability-заголовки; `heroes/all_heroes.gen.hpp` — umbrella только из
  `#include` (полная поверхность для того, кому нужны все герои);
- `dota/generated/abilities/<group>.gen.hpp` — способности по hero-папке
  (крупные группы шардируются по бюджету строк), `abilities.gen.hpp` — umbrella;
- `dota/generated/items/items__N.gen.hpp` — предметы шардами по бюджету строк,
  `items.gen.hpp` — umbrella; тот же приём, что и для способностей;
- `dota/generated/schema_enums_<module>.gen.hpp` — по модулю движка.

Раскладка заморожена вместе с коммиченными заголовками (гейт
`just header-structure` удалён вместе с Python-слоем):
umbrella-заголовки не содержат определений классов, split-файлы не растут в
мега-хедеры, число hero-файлов совпадает с `HeroId`.
