# Как обновлять Fentanyl руками

Оглавление API — `sdk/include/dota/script.hpp`. HTML-справка — `just docs` (нужен [Doxygen](https://www.doxygen.nl/); под Windows: `choco install doxygen.install`). Результат: `docs/build/doxygen/html/index.html`. Быстрый профиль: ручные заголовки + `domain_ids` / `game_database` / `all_heroes`; полный каталог способностей и предметов — `just docs-full`. Карта файлов — `just map`. Поиск символа — `just find Имя`.

## После патча игры

1. Запустить Dota 2 и выполнить `just dump` (нужны права администратора). Дамп ляжет в `source2-dump/schema-dump/`.
2. `just update-offsets` подтягивает интерфейсы dota2dumped с GitHub и заново пишет типы.
3. Если GitHub не нужен, а дамп уже лежит: `just regen`.
4. `just test`.

Не править файлы в `sdk/include/dota/generated/` и не копировать RVA из дампа. Адреса берутся из `source2-dump/patterns.json`, поля — через SchemaSystem.

## Куда класть свой код

| Задача | Файл |
| --- | --- |
| Новый метод юнита или каста | `entities.hpp`, описание строкой в `script.hpp` |
| Новый список мира | `query.hpp` |
| Вопрос без приказа (цель, точка, роль спелла) | `automation.hpp` (`dota::kit`) или `play.hpp` |
| Новый пункт меню или колбэк скрипта | `menu_and_callbacks.hpp` |
| Новая функция, которой нет в текущей таблице ABI | `detail/bridge_def.hpp`, реализация в `host/src/schema_bridge.cpp`, номер в `detail/abi_autogen.hpp` |

Генератор домена — `tools/codegen-rs` (данные в `tools/codegen-cue`), запуск `just gen`. Заголовки со строкой «frozen output of the retired Python generator» остались от `gen_domain_sdk.py` (его в репозитории нет): их правят вместе с переносом семейства в codegen-rs.

## Что сознательно не копируется из чужих API

Humanizer, подмена сетевых сообщений, Game Coordinator и запись пользовательской команды. Это не поверхность скрипта.

Спавн, смерть, дормант, обновление модификатора и инвентаря хост шлёт из разницы кэша юнитов на тике. Чат, оверхед, текст, жест и игровое событие лежат в `dota::feed` и приходят в `OnChat` / `OnOverhead` / `OnTextInput` / `OnUnitAddGesture` / `OnGameEvent`. Панели: `Panorama::Find`. Меню: `Text`, `Filter`, `SetTheme`.
