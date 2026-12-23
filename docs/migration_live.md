# Миграция на Live<T> / Now<T> (SAM-183, план v3 B1-14, Q-02)

Хранить можно только `dota::Live<T>` (поколенческая ручка, 8 байт);
читать мир — только через `dota::Now<T>` в пределах тика.
Сырые ручки сущностей (`CHero`/`CNPC`/… и `fn::Option<…>` на них) больше
не хранятся в полях агрегатов — компилятор: `[SAM183-E03]`
(`plugins/sam76_sugar_reference.cpp` переведён на индекс; не-агрегаты
с приватными полями гард не видит — они в `plugins/.migrate-pending`
до кодмода волны 3). Фасад `dota::ctx` отдаёт только
`Live<T>`/`fn::Vec<Live<T>>`, хранение `Now<T>` в полях запрещено
типом `[SAM183-E01]`.

## Старое → новое

| Старое | Новое | Примечание |
| --- | --- | --- |
| `CHero* p` / `CNPC*` в поле или локально | в поле — `Live<T>`; локально — тиковое чтение (`World::`/`dx::` до волны 3) | Запрет компилятором — только поля агрегатов (`[SAM183-E03]`); локальные сырые чтения и не-агрегаты — волна 3 |
| `fn::Option<CHero>` в поле состояния | `Live<CHero>` | Компилятор: `[SAM183-E03]` (агрегаты; приватные поля — попольно, как у E17, или в pending) |
| `CHero me = ctx::Me()` | `Live<CHero> me = ctx::Me()` | Фасад `ctx::` переведён в этом выпуске |
| `for (CHero e : ctx::Enemies())` | `for (Live<CHero> l : ctx::Enemies())` + `l.Now(g)` | `ctx::Enemies()` отдаёт `fn::Vec<Live<CHero>, 32>` |
| `if (auto t = target.Now(g)) t->Value(g).Hp()` | так же | После смерти — пустой `Option`, не UB |
| `Now<T>` в поле структуры / состояния | `Live<T>` + `RequireTickLocal` | Компилятор: `[SAM183-E01]` (агрегаты, `Option<Now>`, `std::array<Now>`; C-массивы-члены и приватные поля — попольно) |
| `Live<T>` / `Now<T>` над `CTree`, `CRune`, `CWard`, `CProjectile` | разрешено: ручка из `Handle` + `IsLive`; вид `Tree/Rune/Ward` — полный снапшот стора (`LiveStoreLookup::Find`) | `CTree`/`CRune`/`CWard` — стор-хит тем же окном, что `World::Trees/Runes/Wards`, иначе entity-путь; `CProjectile` — производить из `TrackingProjectile`/`LinearProjectile` или `ctx::IncomingProjectiles`, `IsLive` — presence-скан окна 128/стор |
| `Live` над `CThinker`, `CPlayer`, `CPhysicalItem`, `TrackingProjectile`, `LinearProjectile` | без изменений, хранить снимок по значению | Компилятор: `[SAM183-E02]`; handle-обёрток для этих видов нет |
| `live.Now(g)` на воркере / вне тика | запрещено дисциплиной: нужен `GameCtx` тика | Тип фазу не доказывает (`GameCtx` — токен; фазу сторожит `PhaseBeacon`); передача между потоками — только через `Snap` (волна 2, R-06) |
| `dx::`/`World::` `UnitStream<CHero/…>`/`ObjectStream<…>`-итерации тика | без изменений до кодмода | Тиковые локальные чтения; в этом выпуске удалены только старые возвраты `dota::ctx`-фасада, удаление `World::`/`dx::` — волна 3 (`f3n migrate`, список `plugins/.migrate-pending`, гейт `just migrate-pending-check`) |

## Переходы (R-06)

```cpp
dota::Live<dota::CHero> target_;                 // поле: можно

dota::Live<dota::CHero> PickTarget(dota::ctx::GameCtx g); // хелпер автора

void Think(dota::ctx::GameCtx g) {
  if (auto t = target_.Now(g)) {                 // проверка «жив» здесь
    t->Value(g).MoveTo(pos);                      // Now<CHero>: глаголы вида
    dota::Live<dota::CHero> back = t->Live();    // Now -> Live всегда успешно
  } else {
    target_ = PickTarget(g);                     // переназначение ручки
  }
}
```

## Ограничения детекторов полей

`ContainsNowTick` видит прямой `Now`, `Option<Now>`, `Now` в `std::array`
и `Now` в поле агрегата на любой глубине. Не видит: C-массивы-члены,
приватные поля, не-агрегаты, `union`, ссылки/указатели на `Now` — такие поля
проверяйте отдельно через `dota::RequireTickLocal<Поле>` (то же ограничение,
что у `[SAM114-E17]`). `ContainsStaleHandle` (`[SAM183-E03]`, сырые ручки)
устроен так же; `Live<T>`/`Now<T>` в нём не считаются.
`detail::RegisterPluginImpl` содержит оба запрета (`[SAM183-E01]`/`[E03]`)
для всего состояния плагина — единый для старого `DOTA_SCRIPT` и нового
`dota::Plugin`.
