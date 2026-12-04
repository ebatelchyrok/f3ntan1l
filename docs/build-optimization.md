# Оптимизация сборки: области just, кэш sccache, Ninja

> **TOOLCHAIN NOTE (2026-12).** `tools/fenv-codegen` и Python-слой удалены;
> разделы ниже про `just build-codegen`, `just fenv-codegen-*` и Ninja-путь
> кодогена — исторические (separate CMake/Ninja-сборка осталась только у
> `source2-dump/fenv-schema`). Остальное (области, sccache, `-j 8`) актуально.

Документ фиксирует, что и зачем изменено в build-infra, и какие числа получены
на референсной машине. Все цифры — измеренные, не оценки.

Референсная машина: Intel i7-11700F (8 физических ядер / 16 потоков), 32 GB RAM,
Windows, MSVC 19.41.x (VS 2022 Enterprise), buck2 из PATH, sccache 0.7.7,
CMake 4.2.1, Ninja (MSYS).

## 1. Области сборки в justfile

`build` больше не собирает всё дерево: это дефолтный, «рабочий» набор.

| рецепт | цели | смысл |
| --- | --- | --- |
| `just build` (`b`) | `//host:fentanyl_host`, `//plugins:all_plugins_dll`, `//plugins:all_plugins_coff`, `//tests/...` | то, что нужно плагин-разработчику |
| `just build-all` | `//...` | всё дерево (включая кодоген и прочие host-утилиты) |
| `just build-codegen` | — | УДАЛЁН вместе с `tools/fenv-codegen` |
| `just build-host`, `just build-plugins`, `just build-tests` | как раньше | узкие срезы |

`just test` и `just verify` не менялись по семантике: `test` по-прежнему собирает
ровно шесть целей и прогоняет `fentanyl_sdk_tests` на их выходах.

### Почему `-j 8`, а не «сколько потоков»

`-j` раньше был `4`, стал `8` — по числу физических ядер. Ограничение не про
CPU, а про память: один `cl.exe` на тяжёлых TU `host/` и `plugins/` (SDK-заголовки
с шаблонами) занимает порядка гигабайта, и при `-j 16` (все логические потоки)
на 32 GB реально получить `fatal error C1060: compiler is out of heap space`
вместо ускорения. `just build-tests`/`build-plugins` тоже получили `-j 8`, чтобы
политика была одинаковой.

Замеры (`buck2 clean` перед каждым прогоном, кэш sccache выключен,
`//tools/fenv-codegen:fenv-codegen`, 41 компиляция + линк):

| параллелизм | холодная сборка |
| --- | --- |
| `-j 4` | 90.7 s |
| `-j 8` | 62.6 s |
| по умолчанию (16 логических) | 51.9 s |

`-j 8` — сознательный компромисс: на 18 % медленнее дефолта на этом проекте, зато
с запасом по памяти. Если на конкретной машине C1060 всё-таки появился — снижать
до 6, не «до 4 по привычке».

## 2. sccache

### Что сделано

1. Каталог кэша: `G:\sccache` (~25 GiB). Размер задаётся `SCCACHE_CACHE_SIZE`;
   дефолтные 10 GiB для этого дерева малы.
2. `toolchains/run_msvc_utf8.py` (runner Buck для MSVC) получил опциональный
   слой кэша: **включается только при заданном `SCCACHE_DIR`**, иначе байт-в-байт
   прежнее поведение. Разрешение бинарника: `SCCACHE` (полный путь) или `sccache`
   из `PATH`.
3. CMake-рецепты (`fenv-codegen-build`, `fenv-schema-build`,
   `fenv-codegen-ninja`) передают `-DCMAKE_CXX_COMPILER_LAUNCHER=<sccache>`,
   когда `SCCACHE_DIR` задан.
4. `tools/dev.ps1` содержит `Start-SccacheServer`: сервер поднимается один раз до
   сборки (см. «грабли» ниже) и получает `SCCACHE_CACHE_SIZE=25G`, если размер не
   задан явно (по умолчанию sccache берёт 10 GiB — этому дереву мало).
   Вызывается из `Invoke-Buck` и `just test`, то есть из всех buck-рецептов.

### Как пользоваться

```powershell
$env:SCCACHE_DIR      = 'G:\sccache'
$env:SCCACHE_CACHE_SIZE = '25G'
$env:SCCACHE          = 'C:\Users\<user>\AppData\Local\Programs\Python\Python312\Scripts\sccache.exe'  # если sccache нет в PATH действия
buck2 kill            # см. ниже: buck2 фиксирует окружение при старте демона
just build-codegen
sccache --show-stats
```

Профиль работы:

| прогон | время | sccache |
| --- | --- | --- |
| `just build-codegen`, холодная, кэш выключен | 62.6 s | — |
| `just build-codegen`, холодная, пустой кэш | 102.6 s | 41 miss |
| `just build-codegen`, `buck2 clean` + повтор | 17.7 s | 41 hit / 41 |
| `just build` (host + плагины + тесты), холодная, кэш выключен | 170.5 s | — |
| `just build`, `buck2 clean` + повтор | 68.2 s | 159 hit / 159 |

То есть первое наполнение кэша дороже обычной сборки примерно на 1 s на TU
(хэширование + упаковка объектов), а каждое последующее пересоздание
`buck-out` даёт 2.5–3.5× выигрыш. После прогрева в статистике не остаётся ни
`Cache misses`, ни `Non-cacheable calls`.

Ручная проверка кэша (без Buck), если нужно изолировать проблему:

```powershell
sccache --stop-server
# vcvars64.bat, затем два одинаковых прогона:
sccache cl.exe /nologo /c /Z7 /std:c++20 /utf-8 /O2 /EHsc- /Fot.obj t.cpp
sccache cl.exe /nologo /c /Z7 /std:c++20 /utf-8 /O2 /EHsc- /Fot.obj t.cpp
sccache --show-stats   # второй прогон: Cache hits 1
```

### Грабли sccache 0.7.7 + MSVC, которые пришлось обойти

Всё перечисленное проверено на 0.7.7; при обновлении sccache эти обходы стоит
перепроверить и, если апстрим починил, удалить.

* **Ответные файлы Buck.** prelude передаёт почти весь набор флагов через
  вложенные `@argsfile` (`@file`, внутри которого ещё `@file`). sccache 0.7.7
  такие вызовы не кэширует и не разворачивает вложенность достаточно надёжно:
  в статистике это `Non-cacheable calls` с причиной `@`. Runner разворачивает
  цепочку сам (`expand_response_files`, правила `CommandLineToArgvW`) и отдаёт
  sccache уже плоский список аргументов. Компилятор получает те же флаги.
* **`/d2threads1`.** prelude добавляет `/Brepro /d2threads1` для
  воспроизводимости Windows-сборок. sccache 0.7.7 не знает этот slash-флаг и
  классифицирует его как входной файл: `CannotCache(multiple input files, ...)`,
  то есть кэш не заполняется вообще. MSVC принимает тот же флаг с дефисом
  (`-d2threads1`), а его sccache разбирает как неизвестный, но кэшируемый флаг,
  поэтому на кэшируемом пути написание меняется (`rewrite_for_sccache`).
  Флаг до компилятора доходит, семантика не меняется.
* **`/Zl`.** COFF-цели (`DOTA_COFF_COMPILER_FLAGS`) собираются с `/Zl`
  (не тащить в объект имя библиотеки по умолчанию). Это второй slash-флаг, на
  котором sccache 0.7.7 срывается в `multiple input files` — до правки ровно
  13 вызовов (COFF-объекты) не кэшировались никогда. Переписывается в `-Zl`
  тем же механизмом; после прогрева `Non-cacheable calls` = 0.
* **Гонка старта сервера.** Если сервер не запущен, ~8 параллельных wrapper-ов
  одновременно пытаются его поднять; часть получает
  `Failed to read response header` / `WSAECONNRESET (10054)` и сборка падает с
  exit code 2. Поэтому сервер поднимается заранее (`Start-SccacheServer`), а не
  «кто первый».
* **Окружение buck2.** Демон фиксирует окружение при старте. Поменяли
  `SCCACHE_DIR`/`SCCACHE` — нужен `buck2 kill`, иначе действия увидят старое
  окружение (и кэш молча не включится).
* **`/Fo:`.** sccache неверно разбирает форму `/Fo:C:\path\out.obj` (внутри
  получается `:out.obj`). Используйте `/Fo<path>` без двоеточия. Buck и CMake
  передают именно так, так что это ограничение касается только ручных прогонов.

## 3. Ninja для `tools/fenv-codegen`

`just fenv-codegen-ninja` — второй, «быстрый» путь сборки генератора:

1. находит `vcvars64.bat` через `vswhere` (override — `$env:VCVARS64`), потому
   что batch-файл нужно вызвать внутри `cmd.exe` до `cmake`;
2. если в `tools/fenv-codegen/CMakePresets.json` есть configure-пресет
   `ninja-msvc` — конфигурирует им (`cmake --preset ninja-msvc -B <build-ninja>`);
   если пресета нет (или файл нечитаем) — работает напрямую
   `cmake -S tools/fenv-codegen -B tools/fenv-codegen/build-ninja -G Ninja`;
   `-B` перекрывает `binaryDir` пресета (проверено на CMake 4.2.1), поэтому
   каталог сборки всегда предсказуем: `tools/fenv-codegen/build-ninja`;
3. ставит `CMAKE_CXX_COMPILER_LAUNCHER="<python>;<repo>/tools/msvc_compile_launcher.py"`,
   если задан `SCCACHE_DIR` (лаунчер сам подмешивает sccache);
4. собирает `cmake --build <build-ninja> --parallel`.

### `/MP` под Ninja

В `tools/fenv-codegen/CMakeLists.txt` флаг `/MP` живёт в
`target_compile_options`, а не в `CMAKE_CXX_FLAGS`. Из командной строки его
убрать нельзя:

* `-DCMAKE_CXX_FLAGS=...` только **дописывает** флаги в начало, а опции цели
  идут после них, поэтому `/MP` остаётся;
* формы «выключить» у MSVC нет: `cl /MP-` даёт
  `Command line error D8021: invalid numeric argument '/MP-'`.

Поэтому флаг снимает `tools/msvc_compile_launcher.py` — лаунчер получает
`<compiler> <args...>` от Ninja и выкидывает `/MP`/`/MP<N>` (обход можно
отключить `FENTANYL_KEEP_MP=1`). Проверка:

```text
# build.ninja всё ещё содержит /MP (он приходит из target_compile_options)
# но реальная команда, которую видит компилятор:
python tools/msvc_compile_launcher.py python -c "import sys;print(sys.argv[1:])" /MP /MP4 /W4
-> ['/W4']
```

Под Ninja `/MP` и так почти бесполезен (Ninja запускает `cl.exe` на один TU),
но лишний набор worker-процессов на файл только мешает.

### Замеры Ninja (те же 42 шага, включая конфигурацию и линк)

| прогон | время |
| --- | --- |
| холодная, кэш выключен | 61.3 s |
| холодная, пустой кэш | 59.3 s |
| `ninja -t clean` + повтор (кэш) | 17.2 s |
| `build-ninja` удалён, конфигурация + сборка (41/41 hit) | 5.0 s |

Выигрыш против MSBuild-конфигурации появляется на инкрементальных прогонах:
конфигурация ~1–2 s, а не пересборка проекта целиком. Холодная сборка через
Ninja не быстрее VS-генератора (это те же 42 вызова `cl.exe`), ценность — в
предсказуемом каталоге сборки, отсутствии `/MP` и дешёвом реконфигурировании.

## 4. Sparse-checkout профиль для работы только с кодогеном

Для задач вокруг `tools/fenv-codegen` полное дерево не нужно. Минимальный набор
(пути от корня репозитория):

```text
tools/fenv-codegen
source2-dump/fenv-schema/include
source2-dump/dezlock-dump/vendor
sdk/include
third_party/internal-sdk/client
docs
```

Плюс то, без чего не работает сам buck2 (даже для одной цели): `.buckconfig`,
`.buckroot`, корневой `BUCK`, `bzl/`, `toolchains/`, `tools/dev.ps1`,
`tools/msvc_compile_launcher.py`.

Пример (из уже склонированного репозитория):

```powershell
git sparse-checkout set --cone `
  tools/fenv-codegen `
  source2-dump/fenv-schema/include `
  source2-dump/dezlock-dump/vendor `
  sdk/include `
  third_party/internal-sdk/client `
  docs
```

`server/` в списке нет: на этой ветке такого каталога не существует, и
`//tools/fenv-codegen:fenv-codegen` от него не зависит. **UNVERIFIED:** нужен ли
`server/` другим целям (и появится ли он в дереве позже) — не проверялось;
если появятся цели/заголовки из `server/`, профиль придётся дополнить.

## 5. Что осталось непроверенным

* Замеры сняты на одной машине (8C/16T, 32 GB) с холодным `buck-out`; на других
  конфигурациях абсолютные числа будут иными, соотношения — ориентировочно те же.
* Один прогон на точку: разброс между запусками не оценивался (порядок величин
  стабилен, конкретные секунды — нет).
* `server/` в sparse-профиле — см. выше, **UNVERIFIED**.
* Обходы для sccache 0.7.7 специфичны для этой версии; поведение других версий
  (`@argsfile`, `/d2threads1`, `/Zl`) не проверялось. При обновлении sccache
  сначала смотреть `sccache --show-stats`: `Non-cacheable calls` должен быть 0.
