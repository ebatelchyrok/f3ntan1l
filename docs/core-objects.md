# Базовые игровые объекты и script-surface

Заголовок: `sdk/include/dota/core_objects.hpp` (входит в `dota/script.hpp` и
`dota/omni.hpp`, отдельно подключать не нужно).

Все обёртки — trivially copyable value-типы на 8-байтовом `dota::Handle`:
никаких vtable, heap-аллокаций, CRT-контейнеров. Поля читаются только через
generated `schema::FieldId` (compile-time проверка) или существующий
`CoreApiTable`, без RVA/смещений/магических строк.

## CGameRules (`C_DOTAGamerules`)

```cpp
dota::CGameRules rules = dota::CGameRules::Get();

if (rules) {                       // singleton handle валиден
  uint64_t match = rules.MatchId();
  int32_t pick   = rules.HeroPickState();
  bool creeps    = rules.CreepsEnabled();
}

// Время/состояние идут через ABI и работают даже без live-handle.
float t = rules.GameTime();
dota::Enum::GameState st = rules.State();
dota::Duration next_bounty = rules.NextBountyRuneIn();
```

Доступно: `MatchId`, `RuneCycle`, `StartingGold`, `GoldPerTick`,
`GoldTickTime`, `GameStartTime`, `ActiveTeam`, `HeroPickState`,
`ServerHeroPickState`, `ServerGameState`, `CreepsEnabled`,
`InCinematicMode`, `FreeCourierMode`, `State`, `Mode`, `IsDaytime`,
`IsNight`, `Paused`, `FrameTime`, `NextBountyRuneIn`, `NextPowerRuneIn`,
`NextLotusIn`, `NextWisdomIn`.

## CPlayerResource (`C_DOTA_PlayerResource`)

```cpp
dota::CPlayerResource pr = dota::CPlayerResource::Get();

uint32_t n = pr.PlayerCount();
for (int32_t id = 0; id < static_cast<int32_t>(n); ++id) {
  dota::CPlayer p = pr.Player(id);
  if (!p) continue;
  dota::Handle hero = pr.Hero(id);
  dota::Enum::TeamNum team = p.Team();
}
```

Экономика/герой приходят из `Player_*` ABI и не зависят от валидности
raw-handle. Typed per-player массивы (`m_bSwapWillingness`, `m_iszName`)
читаются как `fn::Option` через generated `FieldArrayId`:
`pr.SwapWillingness(id)`, `pr.NameSymbol(id)`.

## CPlayerController (`C_DOTAPlayerController`)

```cpp
dota::CPlayerController ctrl = dota::CPlayerController::Local();

int32_t pid = ctrl.PlayerID();          // m_nPlayerID, -1 без handle
dota::Handle hero = ctrl.AssignedHero();// 4-byte CHandle -> Handle
int32_t group = ctrl.SelectedControlGroup();
bool halt = ctrl.TeleportRequiresHalt();

dota::CNPC selected[8]{};
size_t n = ctrl.SelectedUnitsInto(std::span(selected));
```

`m_hAssignedHero` — 4-байтовый engine `CHandle`; обёртка читает его как
`dota::CHandle` и конвертирует в `dota::Handle`, поэтому не нужно вручную
угадывать ширину поля.

## Инвентарь NPC (`CInventory`)

```cpp
dota::CNPC unit = ...;
dota::CInventory inv = unit.Inventory();

dota::CItem blinked = inv.InSlot(dota::Enum::InventorySlot::Slot1);
if (blinked) blinked.CastNoTarget();

dota::CItem bottle = inv.InSlot(dota::Enum::InventorySlot::Slot2);
int32_t charges = inv.Charges(dota::Enum::InventorySlot::Slot2);

if (inv.Has(dota::ItemId::Bottle))
  int32_t total = inv.TotalCharges(dota::ItemId::Bottle);

auto typed = inv.Get<dota::items::Bottle>();  // fn::Option<Bottle>
dota::Gold value = inv.Value();

dota::CItem buf[8]{};
size_t n = inv.ItemsInto(std::span(buf));     // COFF-safe, без static-буфера
```

Методы: `ItemsInto`, `InSlot`, `InActiveSlot`, `HasSlot`, `Count`,
`Charges`, `SecondaryCharges`, `ById`, `Has`, `Get<ItemT>`, `TotalCharges`,
`Value`, `Find(pred)`.

## Script-surface: data-driven registry

`dota/generated/script_surface.gen.hpp` больше не содержит ручного списка
полей. Генератор:

1. сканирует `sdk/include`, `host/src`, `plugins`, `tests` на `fields::<Alias>`;
2. выводит alias из имени поля dump'а теми же правилами, что и generated
   accessor'ы (`m_flAttackPoint` → `AttackPoint`);
3. применяет только эргономичные/устраняющие неоднозначность overrides из
   `tools/script_surface_aliases.json` (данные, не код);
4. падает на regen, если используемый alias не имеет поля в dump'е.

```cpp
// Типизированное чтение: тип фиксирован FieldTrait<Id>.
float ap = dota::fields::Read<dota::fields::AttackPoint>(unit);
auto xp  = dota::fields::TryRead<dota::fields::CurrentXP>(unit); // optional

// Registry для меню/дебаг-HUD/тулинга.
const auto *info = dota::fields::FindSurfaceField(
    dota::schema::FieldTrait<dota::fields::AttackPoint>::kHash);
if (info) {
  dota::Hash32 hash   = info->hash;
  const char  *raw    = info->raw_name;  // "m_flAttackPoint"
  bool is_enum        = info->is_enum;
}

static_assert(dota::fields::IsScriptVisible<dota::fields::CurrentXP>());
```

Alias'ы остаются compile-time константами `schema::FieldId`, поэтому
`unit.Field<dota::fields::AttackPoint>()` и `Read<...>` проверяются
компилятором; удалённое поле ломает генерацию, а не тихо читает 0.
