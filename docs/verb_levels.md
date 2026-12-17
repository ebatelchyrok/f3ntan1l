# Уровни глаголов X-таблицы (SAM-189, plan_v3 R-08/Q-07/B2-2)

Инвентаризация 598 записей `DOTA_SDK_API_TABLE(X)`: **размечено 410 из 598**
(Any 45, Game 199, Draw 157, Raw 9; неразмечено 188).
Источник — `sdk/include/dota/detail/bridge_def.hpp`, снимок —
`sdk/include/dota/detail/api_verbs_gen.hpp`, инструмент — `tools/verb_levels.py`.

В plan_v3 (§R-08, §Z-03 п.3) счёт идёт на 572 глагола — это число до аппендиксов
SAM-158/SAM-163/SAM-174/SAM-179; фактических строк в таблице 598, отчёт ведётся
от 598 (`python tools/verb_levels.py` печатает точную сводку).

## Критерий безопасности воркера

Глагол открывается воркерам (Any) только если он не трогает игровые структуры:
чистая функция аргументов, чтение host-`.rdata` таблиц (стабильны весь процесс)
или чтение под мьютексом хоста без записи в мир. Живые чтения, мутации и
ордера — Game. Оверлей (все вербы с `kCapDraw`) — Draw: рантайм-гейт
(`NoteWorkerThreadMutation`) пропускает их на любом не-воркер потоке, и
компиляторный гейт (`dota::abi::kVerbAllows`) повторяет это — Draw-глаголы
вызываются и с игрового потока (`GameCtx`), и из хука (`HookCtx`), и из оверлея
(`DrawCtx`), но не с воркеров. Неразмеченный глагол получает только `GameCtx`
(дефолт `EffectiveLevel`); запрет воркерам держит компилятор
(`Orders::Submit` и typed-обёртки требуют контекст вызывающего) и ratchet
`tools/verb_levels.py --check`.

Цена (`cost`) в волне-1 не аудировалась: у всех размеченных стоит дефолт Normal,
кроме до-PR-шных Unsafe Heavy (9 Raw + 2 Any-ledger); точный аудит цены —
пункт волны-2.

Звука отдельной группой в X-таблице нет: звуковых глаголов не существует,
пункт волны «звук» закрывать нечего.

## Волна-1: размеченные группы

| Группа | Вербов | Уровни | Критерий |
|---|---|---|---|
| Engine | 7 | Game 7 | живое время/состояние тика |
| Units | 51 | Game 51 | живые чтения сущностей, пина снимка пока нет |
| Actions | 36 | Game 36 | живые чтения + `Order_Submit` (был Game) |
| World | 12 | Game 12 | живая перепись мира |
| Spatial | 12 | Game 6, Any 6 | Any: `Sim_*` (буфер вызывающего), `GridNav_IsTraversable`/`BuildPath` (мьютекс/thread-local); остальное — живое состояние |
| Stage | 32 | Draw 26, Game 5, Any 1 | Draw: все `kCapDraw`; Game: хуки/сервисы; Any: `Log_Write` (только OS-лог) |
| RulesExt | 8 | Game 8 | живые чтения правил |
| HashLookup | 4 | Game 4 | чтения живого инвентаря по типированному id |
| VData | 3 | Game 3 | живые чтения способностей (аудит статических таблиц — волна-2) |
| Traits | 10 | Game 10 | внутри — чтения живого NPC |
| Projectiles | 5 | Game 5 | живые чтения снарядов/предикта |
| Monitors | 4 | Game 4 | живые чтения мониторов |
| Net | 6 | Game 6 | пакеты и структурированные ордера |
| Schema | 10 | Game 9, Any 1 | Any: `Schema_ResolveOffset` (кэш под мьютексом) |
| Input | 17 | Game 14, Any 3 | Any: `Trace_*` (чтения карты под мьютексом) |
| MicroCrt | 11 | Game 5, Any 6 | Any: чистая математика и формат в буфер вызывающего; куча и panic — Game |
| Jobs | 19 | Game 11, Any 8 | Any: часы, кольцо снимка, счётчики пула, TLS/thread-id запросы (`Jobs_NowNs`, `Jobs_TickRemainingNs`, `Jobs_SnapshotAcquire/Release`, `Jobs_PoolInfo/Stats`, `Jobs_LastRejectReason`, `Jobs_CurrentTask`); планировка и мутации — Game |
| Runtime (частично) | 22 из 39 | Draw 18, Game 3, Any 1 | Draw: все `kCapDraw` (включая 3 хоткей-глагола); Game: `Awareness_*` (живое состояние); Any: `Jobs_IsMainThread` (мьютекс + thread-id; физически под этим баннером); остаток 17 — ниже |
| Scene | 24 | Draw 24 | все вербы несут `kCapDraw` |
| Gates (частично) | 1 из 8 | Draw 1 | `Particle_CreateByHash` (`kCapDraw`); остаток 7 — ниже |
| Snapshot | 1 | Any 1 | чистый фильтр поверх вью вызывающего |
| Data | 12 | Any 12 | host-`.rdata` таблицы (`data_tables_db/globals.cpp`) |
| Umbrella (частично) | 92 из 185 | Draw 88, Any 4 | Draw: все `kCapDraw` (оверлей/Ui/MiniMap); Any: `Localizer_*` (статические таблицы + thread-local кольцо); остаток 93 — ниже |
| Unsafe | 11 | Raw 9, Any 2 | Raw был раньше; Any: ридонли-ledger (был раньше) |

## Остаток волны-2: только игровой поток в этом выпуске

Неразмеченный глагол разрешён только на игровом потоке (дефолт Q-07).
Число неразмеченных не растёт — `tools/verb_levels.py --check` в CI;
новый глагол без `DOTA_VERB` роняет гейт с именем глагола. Владелец —
область кода, которая должна аудировать группу в волне-2.

| Группа | Вербов | Владелец (аудит волны-2) | Глаголы |
|---|---|---|---|
| Memory | 15 | host: квота-куча (`schema_bridge_abi_core.cpp`) | `Mem_Alloc`, `Mem_Free`, `Mem_Cpy`, `Mem_Set`, `Mem_AllocTagged`, `Mem_LeakCount`, `Mem_LeakAt`, `Mem_ClassStats`, `Mem_ModuleClassStats`, `Mem_AllocGuarded`, `Mem_FreeGuarded`, `Arena_AllocTagged`, `Entity_CacheStats`, `Entity_CacheStatsArm`, `Mem_AllocGuardedAt` |
| Arch | 16 | host: планировщик/часы/рекордер (`schema_bridge_internal.hpp`) | `Clock_GetEngineTime`, `Clock_GetRealTime`, `Arena_Alloc`, `Arena_Reset`, `Arena_GetUsedBytes`, `World_GetSoAView`, `Planner_SubmitIntent`, `Planner_IsScopePreempted`, `Planner_ReleaseScope`, `Service_RegisterVersioned`, `Service_QueryVersioned`, `Watchdog_SetBudgetUs`, `Watchdog_GetLastElapsedUs`, `Recorder_Log`, `Recorder_GetRecent`, `Recorder_DumpToFile` |
| Gates | 7 | host: загрузчик/гейты (`coff_loader.cpp`) | `Schema_ResolveOffsetByHash`, `Schema_GetStatic`, `Interface_Acquire`, `Interface_GetStatus`, `Interface_CallByHash`, `Global_Get`, `Resource_Acquire` |
| Reload | 2 | host: hot reload | `Reload_StashState`, `Reload_TakeState` |
| Inspector | 10 | host: инспектор (`schema_bridge_inspector.cpp`) | `Inspector_GetEntityFieldCount`, `Inspector_GetEntityFieldAt`, `Inspector_GetEntityClass`, `Inspector_RegisterPlugin`, `Inspector_UnregisterPlugin`, `Inspector_RegisterPluginField`, `Inspector_ReadPluginField`, `Inspector_WritePluginField`, `Inspector_GetPluginCount`, `Inspector_GetPluginAt` |
| DevTools | 7 | host: net-таблицы/профайлер (`omni_pillars.inl`) | `Schema_ReadNetTableString`, `Schema_ReadNetTableFloat`, `Schema_ReadNetTableInt`, `Profiler_BeginZone`, `Profiler_EndZone`, `DevTools_IsInspectorOpen`, `DevTools_SetInspectorOpen` |
| Economy | 15 | host: экономика (`schema_bridge_economy.cpp`) | `Player_GetLocalID`, `Player_GetAllEconomies`, `Player_GetEconomy`, `Player_GetPlayerInfo`, `Player_GetResourceStats`, `Player_GetResourceSummary`, `Player_GetEconomyDiagnostics`, `Team_GetStats`, `Player_GetQuickBuy`, `Shop_GetItemCostById`, `Shop_CanPurchase`, `Shop_GetStockCount`, `Courier_GetState`, `Courier_IsFlying`, `Courier_GetRespawnTime` |
| NavAnim | 6 | host: навигация (`world_economy_trace.inl`) | `Nav_AddCircleBlocker`, `Nav_AddSegmentBlocker`, `Nav_AddDangerPolygon`, `Nav_RemoveObstacle`, `Nav_FindSafePath`, `Anim_EmulateAttachment` |
| Runtime | 17 | host: рантайм + sdk: конфиг (Io/таймеры — SAM-179) | `Arena_SaveWatermark`, `Arena_RestoreWatermark`, `Jobs_EnqueueAsync`, `Jobs_EnqueueMainTick`, `Jobs_CancelByOwner`, `Config_SaveProfile`, `Config_LoadProfile`, `HotState_GetOrCreate`, `HotState_Remove`, `Io_Load`, `Io_Write`, `Io_Append`, `Io_Flush`, `Timer_Arm`, `Timer_Cancel`, `Timer_CancelByOwner`, `Timer_AliveCount` |
| Umbrella | 93 | host: трекеры (`umbrella_phase3.inl`) + sdk: ордера/хуманизер | `Trackers_GetParticles`, `Trackers_GetParticleByIndex`, `Trackers_GetRecentDamage`, `Trackers_GetUnitAnimation`, `Orders_SubmitTagged`, `Orders_IsUnderManualOverride`, `Orders_ClaimUnit`, `Orders_ReleaseUnit`, `Orders_IsUnitClaimedByOther`, `Humanizer_IsInServerCameraBounds`, `Humanizer_GetServerCameraPos`, `Humanizer_GetServerCursorPos`, `Humanizer_IsSafeTarget`, `Humanizer_IsSafeToCastOrder`, `Humanizer_OrdersCanBeCastedThisTick`, `Camp_GetBoxes`, `CustomEntities_GetSpiritBear`, `CustomEntities_GetTempestDouble`, `CustomEntities_GetVengeIllusion`, `CustomEntities_GetTetheredUnit`, `CustomEntities_GetMeepoIndex`, `Lane_GetWaves`, `Lane_PredictClash`, `Item_GetBottleRuneType`, `Item_GetPowerTreadsStat`, `Item_GetVambraceStat`, `Item_GetTierTokenChoices`, `Ability_GetDrunkenBrawlerState`, `Player_GetNeutralInfo`, `Player_GetSelectedUnits`, `Player_AddSelectedUnit`, `Player_ClearSelectedUnits`, `Player_GetQueryUnit`, `Player_SetQueryUnit`, `Engine_SetQuickBuy`, `NPC_GetUnitTypeFlags`, `NPC_GetStateDuration`, `NPC_GetAttachmentPosById`, `NPC_HasScepter`, `NPC_HasShard`, `NPC_IsInRangeOfShop`, `Tower_GetAttackTarget`, `Hero_TalentIsLearned`, `Chat_PrintClient`, `Chat_Say`, `Chat_Roll`, `Chat_Flip`, `Storage_SetRoot`, `Storage_GetRoot`, `Storage_Get`, `Storage_Set`, `Http_Get`, `Http_Request`, `World_GroundZ`, `World_HasLineOfSight`, `GameRules_IsPaused`, `GameRules_GetFrameTime`, `Input_IsCaptured`, `ConVar_FindVar`, `ConVar_SetVarFloat`, `ConVar_SetVarInt`, `ConVar_SetVarString`, `ConVar_FindChildCommand`, `ConVar_Count`, `ConVar_Enumerate`, `Permission_GetTier`, `Permission_SetTier`, `Permission_IsSvCheatsEnabled`, `Permission_CanWriteConVars`, `Panorama_Find`, `Panorama_Child`, `Panorama_Parent`, `Panorama_ChildCount`, `Panorama_ChildAt`, `Panorama_PanelVisible`, `Panorama_PanelRect`, `Panorama_GetText`, `Panorama_SetText`, `Events_PostChat`, `Events_PostOverhead`, `Events_PostText`, `Events_PostGame`, `Events_PostGameEx`, `Events_PostGesture`, `Events_CopyChat`, `Events_CopyOverhead`, `Events_CopyText`, `Events_CopyGame`, `Events_CopyGameEx`, `Events_CopyGameExSince`, `Events_CopyGesture`, `Events_CopySpawned`, `Events_CopyDying` |

## Проверка

- `python tools/verb_levels.py` — полный список и «размечено 410 из 598»;
- `python tools/verb_levels.py --check` — ratchet против merge-base (рост
  Unmarked, новый глагол без уровня, потеря уровня, расширение уровня);
- `python tools/verb_levels.py --self-test` — синтетика гейта;
- `python tools/gen_api_verbs.py --check` — снимок и бамп версии.
