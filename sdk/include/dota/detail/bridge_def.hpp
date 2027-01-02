#pragma once

#include "dota/inspector_abi.hpp"
#include "dota/jobs_abi.hpp"
#include "dota/mem_abi.hpp"
#include "dota/player_resource_abi.hpp"
#include "dota/raw_abi.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace fn {
struct AsyncFrame; // SAM-217 U-03: async-stack node (fn/coro.hpp)
}

namespace dota {
// SAM-136: opaque declarations for the host-canonical data-table row types.
// The full definitions live in the generated headers (game_database and
// globals); the table below only names them through pointers and ID enums,
// so no generated header is pulled in here (fn/ tier headers include this
// file). Drift guard: the host data-table TUs static_assert the ID
// underlying types against the generated definitions.
enum class HeroId : std::uint32_t;
enum class AbilityId : std::uint32_t;
enum class ItemId : std::uint32_t;
enum class BuffId : std::uint32_t;
namespace db {
struct HeroSpec;
struct AbilitySpec;
struct ItemSpec;
struct ThreatSpec;
struct RecipeSpec;
struct HeroFacetSpec;
} // namespace db
namespace globals {
struct GlobalSpec;
enum class GlobalKind : std::uint8_t;
} // namespace globals
} // namespace dota

// Single-Source X-Macro IDL declaring the unified ABI between Host DLL and
// plugins (.dll / .obj COFF).

#define DOTA_SDK_API_TABLE(X)                                                  \
  /* [Group:Memory] Memory (COFF isolated heap + safe copy). Base verbs only:  \
   * every later Memory verb lives in the trailing Memory appendix section   \
   * at the end of the table (append-only: mid-table inserts would shift     \
   * all subsequent indices for plugins built against the base). */           \
  X(void *, Mem_Alloc, (size_t size, size_t align))                            \
  X(void, Mem_Free, (void *ptr))                                               \
  X(void *, Mem_Cpy,                                                           \
    (void *dst, size_t dst_sz, const void *src, size_t count))                 \
  X(void *, Mem_Set, (void *dst, int val, size_t count))                       \
                                                                               \
  /* [Group:Engine] Engine & GameRules */                                                     \
  /* SAM-189 worker rule: live game-state reads feed the tick — Game only. */ \
  X(bool, Engine_IsInGame, ()) DOTA_VERB(Game, None, Normal)                                                 \
  X(void, Engine_ExecuteCommand, (std::string_view cmd)) DOTA_VERB(Game, None, Normal)                       \
  X(float, GameRules_GetGameTime, ()) DOTA_VERB(Game, None, Normal)                                          \
  X(float, GameRules_GetDOTATime, (bool pregame, bool negative)) DOTA_VERB(Game, None, Normal)               \
  X(float, GameRules_GetPing, ()) DOTA_VERB(Game, None, Normal)                                              \
  X(uint32_t, GameRules_GetTick, ()) DOTA_VERB(Game, None, Normal)                                           \
  X(dota::Handle, GameRules_GetSingleton, (dota::Hash32 singleton_name_hash)) DOTA_VERB(Game, None, Normal)  \
                                                                               \
  /* [Group:Schema] Schema & Reflection */                                                    \
  /* SAM-189 worker rule: ResolveOffset is a mutex-guarded cache (Any);      \
   * field reads touch live entities (Game). */                               \
  X(int32_t, Schema_ResolveOffset,                                             \
    (const char *module_name, const char *class_name, const char *field_name)) DOTA_VERB(Any, None, Normal) \
  X(bool, Schema_ReadField,                                                    \
    (dota::Handle target, dota::Hash32 mod_hash,                               \
     std::span<const dota::Hash32> field_chain, void *out_bytes,               \
     size_t expected_size)) DOTA_VERB(Game, None, Normal)                                                    \
  X(bool, Schema_WriteClientField,                                             \
    (dota::Handle target, dota::Hash32 mod_hash,                               \
     std::span<const dota::Hash32> field_chain, const void *src_bytes,         \
     size_t size)) DOTA_VERB(Game, None, Normal)                                                             \
  X(size_t, Schema_GetContainerSize,                                           \
    (dota::Handle target, dota::Hash32 mod_hash,                               \
     std::span<const dota::Hash32> field_chain)) DOTA_VERB(Game, None, Normal)                               \
  X(bool, Schema_ReadContainerElem,                                            \
    (dota::Handle target, dota::Hash32 mod_hash,                               \
     std::span<const dota::Hash32> field_chain, size_t index, void *out_bytes, \
     size_t elem_size)) DOTA_VERB(Game, None, Normal)                                                        \
  X(bool, Schema_IsA,                                                          \
    (dota::Handle target, dota::Hash32 mod_hash, dota::Hash32 class_hash)) DOTA_VERB(Game, None, Normal)     \
  X(std::string_view, Schema_GetClassName, (dota::Handle target)) DOTA_VERB(Game, None, Normal)              \
  X(void *, Schema_ResolveRawPtr, (dota::Handle target)) DOTA_VERB(Game, None, Normal)                       \
  X(dota::Handle, Schema_HandleFromRawPtr, (const void *raw_ptr)) DOTA_VERB(Game, None, Normal)              \
  X(size_t, Schema_FindEntitiesByClass,                                        \
    (dota::Hash32 mod_hash, dota::Hash32 class_hash,                           \
     std::span<dota::Handle> out_handles)) DOTA_VERB(Game, None, Normal)                                     \
                                                                               \
  /* [Group:VData] VData & AbilitySpecial */                                                 \
  /* SAM-189 worker rule: live ability reads — Game (static-table audit is wave-2). */ \
  X(const dota::AbilityVData *, Data_FindAbilityVData,                         \
    (std::string_view ability_name)) DOTA_VERB(Game, None, Normal)                                           \
  X(float, Data_EvalAbilitySpecial,                                            \
    (dota::Handle ability, dota::Hash32 key_hash, int32_t level_override)) DOTA_VERB(Game, None, Normal)     \
  X(dota::Hash32, Data_GetRuntimeNameHash, (dota::Handle obj)) DOTA_VERB(Game, None, Normal)                 \
                                                                               \
  /* [Group:Units] Entity / NPC / Hero */                                                    \
  /* SAM-189 worker rule: live entity reads — Game only (snapshot pinning is wave-2). */ \
  X(dota::Handle, Heroes_GetLocal, ()) DOTA_VERB(Game, None, Normal)                                         \
  X(dota::Handle, Heroes_GetTempestDouble, ()) DOTA_VERB(Game, None, Normal)                                 \
  X(std::span<const dota::Handle>, Heroes_GetAll, ()) DOTA_VERB(Game, None, Normal)                          \
  X(size_t, Heroes_InRadius,                                                   \
    (dota::Vec3 center, float radius, dota::Enum::TeamNum team,                \
     dota::Enum::TeamType type, bool omit_illusions, bool omit_dormant,        \
     dota::Handle *out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)                                 \
  X(size_t, Control_GetUnits,                                                  \
    (dota::Enum::UnitRole role_mask, dota::Handle * out_buf,                   \
     size_t max_count)) DOTA_VERB(Game, None, Normal)                                                        \
  X(const dota::HeroInfo *, Entity_GetSnapshot, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)            \
  X(int32_t, Entity_GetIndex, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                              \
  X(dota::EntityKind, Entity_GetKind, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                      \
  X(dota::Handle, Entity_FromIndex, (int32_t index)) DOTA_VERB(Game, None, Normal)                           \
  X(std::string_view, Entity_GetClassName, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                 \
  X(std::string_view, Entity_GetUnitName, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                  \
  X(dota::Enum::TeamNum, Entity_GetTeamNum, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                \
  X(bool, Entity_IsAlive, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                                  \
  X(bool, Entity_IsDormant, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                                \
  X(int32_t, Entity_GetHealth, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                             \
  X(int32_t, Entity_GetMaxHealth, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                          \
  X(dota::Vec3, Entity_GetAbsOrigin, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                       \
  X(dota::Handle, Entity_GetOwner, (dota::Handle ent)) DOTA_VERB(Game, None, Normal)                         \
  X(float, NPC_GetMana, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                                    \
  X(float, NPC_GetMaxMana, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                                 \
  X(float, NPC_GetManaRegen, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                               \
  X(float, NPC_GetHealthRegen, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                             \
  X(float, NPC_GetMoveSpeed, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                               \
  X(int32_t, NPC_GetAttackRange, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                           \
  X(float, NPC_GetHullRadius, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                              \
  X(int32_t, NPC_GetHealthBarOffset, (dota::Handle npc, bool check_override)) DOTA_VERB(Game, None, Normal)  \
  X(bool, NPC_HasState, (dota::Handle npc, dota::Enum::ModifierState state)) DOTA_VERB(Game, None, Normal)   \
  X(bool, NPC_IsRunning, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                                   \
  X(bool, NPC_IsChannelling, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                               \
  X(bool, NPC_IsVisibleToEnemies, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                          \
  X(bool, NPC_IsIllusion, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                                  \
  X(bool, NPC_IsClone, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                                     \
  X(dota::Handle, NPC_GetOriginalHero, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                     \
  X(dota::Vec3, NPC_PredictPos,                                                \
    (dota::Handle npc, float time_ahead, bool clamp_path)) DOTA_VERB(Game, None, Normal)                     \
  X(dota::Vec3, NPC_GetBonePos,                                                \
    (dota::Handle npc, std::string_view bone_name)) DOTA_VERB(Game, None, Normal)                            \
  X(dota::Handle, NPC_GetItem,                                                 \
    (dota::Handle npc, std::string_view name, bool only_active_slots)) DOTA_VERB(Game, None, Normal)         \
  X(dota::Handle, NPC_GetItemByIndex, (dota::Handle npc, int32_t slot)) DOTA_VERB(Game, None, Normal)        \
  X(dota::Handle, NPC_GetAbility, (dota::Handle npc, std::string_view name)) DOTA_VERB(Game, None, Normal)   \
  X(dota::Handle, NPC_GetAbilityByIndex, (dota::Handle npc, int32_t index)) DOTA_VERB(Game, None, Normal)    \
  X(dota::Handle, NPC_GetModifier, (dota::Handle npc, std::string_view name)) DOTA_VERB(Game, None, Normal)  \
  X(std::span<const dota::ActionInfo>, NPC_GetAllActions, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)  \
  X(size_t, NPC_GetAbilities,                                                  \
    (dota::Handle npc, dota::Handle * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)              \
  X(size_t, NPC_GetItems,                                                      \
    (dota::Handle npc, dota::Handle * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)              \
  X(size_t, NPC_GetModifiers,                                                  \
    (dota::Handle npc, dota::Handle * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)              \
  X(int32_t, Hero_GetCurrentLevel, (dota::Handle hero)) DOTA_VERB(Game, None, Normal)                        \
  X(int32_t, Hero_GetAbilityPoints, (dota::Handle hero)) DOTA_VERB(Game, None, Normal)                       \
  X(float, Hero_GetStrengthTotal, (dota::Handle hero)) DOTA_VERB(Game, None, Normal)                         \
  X(float, Hero_GetAgilityTotal, (dota::Handle hero)) DOTA_VERB(Game, None, Normal)                          \
  X(float, Hero_GetIntellectTotal, (dota::Handle hero)) DOTA_VERB(Game, None, Normal)                        \
  X(int32_t, Hero_GetRecentDamage, (dota::Handle hero)) DOTA_VERB(Game, None, Normal)                        \
  X(int32_t, Hero_GetFacetID, (dota::Handle hero)) DOTA_VERB(Game, None, Normal)                             \
                                                                               \
  /* [Group:Actions] Ability / Item / Modifier / Orders */                                     \
  /* SAM-189 worker rule: live reads and Order_* submit on the game thread — Game. */ \
  X(const dota::ActionInfo *, Ability_GetSnapshot, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)          \
  X(std::string_view, Ability_GetName, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                      \
  X(int32_t, Ability_GetLevel, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                              \
  X(bool, Ability_IsReady, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                                  \
  X(bool, Ability_IsCastable, (dota::Handle ab, float owner_mana)) DOTA_VERB(Game, None, Normal)             \
  X(bool, Ability_IsChannelling, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                            \
  X(bool, Ability_IsInAbilityPhase, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                         \
  X(bool, Ability_IsHidden, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                                 \
  X(float, Ability_GetCooldown, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                             \
  X(float, Ability_GetCooldownTotal, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                        \
  X(int32_t, Ability_GetCurrentCharges, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                     \
  X(int32_t, Ability_GetMaxCharges, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                         \
  X(float, Ability_GetManaCost, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                             \
  X(float, Ability_GetCastRange, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                            \
  X(float, Ability_GetCastPoint, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                            \
  X(uint64_t, Ability_GetBehavior, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                          \
  X(dota::Handle, Ability_GetOwnerNPC, (dota::Handle ab)) DOTA_VERB(Game, None, Normal)                      \
  X(int32_t, Item_GetCurrentCharges, (dota::Handle it)) DOTA_VERB(Game, None, Normal)                        \
  X(int32_t, Item_GetSecondaryCharges, (dota::Handle it)) DOTA_VERB(Game, None, Normal)                      \
  X(int32_t, Item_GetCost, (dota::Handle it)) DOTA_VERB(Game, None, Normal)                                  \
  X(int32_t, Item_GetSlot, (dota::Handle it)) DOTA_VERB(Game, None, Normal)                                  \
  X(bool, Item_IsCombineLocked, (dota::Handle it)) DOTA_VERB(Game, None, Normal)                             \
  X(bool, Item_IsDisassemblable, (dota::Handle it)) DOTA_VERB(Game, None, Normal)                            \
  X(bool, Item_IsItemEnabled, (dota::Handle it)) DOTA_VERB(Game, None, Normal)                               \
  X(std::string_view, Modifier_GetName, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                    \
  X(float, Modifier_GetDuration, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                           \
  X(float, Modifier_GetDieTime, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                            \
  X(float, Modifier_GetRemainingTime, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                      \
  X(int32_t, Modifier_GetStackCount, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                       \
  X(bool, Modifier_IsDebuff, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                               \
  X(dota::Handle, Modifier_GetAbility, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                     \
  X(dota::Handle, Modifier_GetCaster, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                      \
  X(dota::Handle, Modifier_GetParent, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                      \
  X(dota::Handle, Modifier_GetAuraOwner, (dota::Handle mod)) DOTA_VERB(Game, None, Normal)                   \
  X(void, Order_Submit,                                                        \
    (const dota::OrderEvent &order, int32_t priority, uint32_t ttl_ms)) DOTA_VERB(Game, kCapOrders, Normal) \
  X(void, Order_SetHumanizerMode, (dota::HumanizerMode mode)) DOTA_VERB(Game, None, Normal)                  \
                                                                               \
  /* [Group:Spatial] Spatial, SimWorld, GridNav, Jobs */                                       \
  /* SAM-189 worker rule: Sim_* run on the caller buffer, GridNav queries are \
   * lock-guarded/thread-local (Any); AoE solvers and the map registry read  \
   * live state (Game). */                                                    \
  X(dota::SpatialAoEResult, Spatial_BestCircleAoE,                             \
    (dota::Vec3 origin, float cast_range, float radius,                        \
     std::span<const dota::Handle> candidates)) DOTA_VERB(Game, None, Normal)                                \
  X(dota::SpatialAoEResult, Spatial_BestRectAoE,                               \
    (dota::Vec3 origin, float cast_range, float length, float width,           \
     std::span<const dota::Handle> candidates)) DOTA_VERB(Game, None, Normal)                                \
  X(dota::SpatialAoEResult, Spatial_BestVectorAoE,                             \
    (dota::Vec3 origin, float cast_range, float length, float width,           \
     std::span<const dota::Handle> candidates)) DOTA_VERB(Game, None, Normal)                                \
  X(uint64_t, GridNav_CreateNpcMap,                                            \
    (std::span<const dota::Handle> excluded, bool include_temp_trees)) DOTA_VERB(Game, None, Normal)         \
  X(void, GridNav_ReleaseNpcMap, (uint64_t map_handle)) DOTA_VERB(Game, None, Normal)                        \
  X(bool, GridNav_IsTraversable, (dota::Vec3 pos)) DOTA_VERB(Any, None, Normal)                             \
  X(std::span<const dota::Vec3>, GridNav_BuildPath,                            \
    (dota::Vec3 start, dota::Vec3 end, bool ignore_trees,                      \
     uint64_t map_handle)) DOTA_VERB(Any, None, Normal)                                                     \
  X(bool, Sim_Capture, (dota::Handle center, float radius, void *buf_8kb)) DOTA_VERB(Any, None, Normal)     \
  X(void, Sim_InjectAction,                                                    \
    (void *buf_8kb, dota::Handle act, dota::Handle target, dota::Vec3 pos)) DOTA_VERB(Any, None, Normal)    \
  X(void, Sim_Step, (void *buf_8kb, float duration, uint8_t adversary_lvl)) DOTA_VERB(Any, None, Normal)    \
  X(dota::EvalMetrics, Sim_Evaluate,                                           \
    (const void *buf_8kb, dota::Handle target, const dota::RiskProfile &prof)) DOTA_VERB(Any, None, Normal) \
  X(void, Jobs_ParallelFor,                                                    \
    (uint32_t count, void (*fn)(void *ctx, uint32_t idx), void *ctx)) DOTA_VERB(Game, None, Normal)          \
                                                                               \
  /* [Group:Stage] Render, Particles, Menu, Hooks, Services */                               \
  /* SAM-189 worker rule: kCapDraw overlay verbs run off the worker pool     \
   * (Draw — game-thread callers unaffected); hooks/services stay Game,      \
   * Log_Write is an OS sink (Any). */                                        \
  X(int32_t, Render_LoadFont,                                                  \
    (std::string_view name, uint32_t flags, int32_t weight)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::ScreenPoint, Render_WorldToScreen, (dota::Vec3 pos)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Vec2, Render_ScreenSize, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Vec2, Render_TextSize,                                               \
    (int32_t font, float size, std::string_view text)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_Text,                                                         \
    (int32_t font, float size, std::string_view text, dota::Vec2 pos,          \
     dota::Color col)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_FilledRect,                                                   \
    (dota::Vec2 start, dota::Vec2 end, dota::Color col, float rounding)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_Circle2D,                                                     \
    (dota::Vec2 center, float radius, dota::Color col, float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_Circle3D,                                                     \
    (dota::Vec3 center, float radius, dota::Color col, float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_Line3D,                                                       \
    (dota::Vec3 p1, dota::Vec3 p2, dota::Color col, float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(int32_t, Particle_Create,                                                  \
    (std::string_view path, dota::Enum::ParticleAttachment attach,             \
     dota::Handle ent)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Particle_SetControlPoint,                                            \
    (int32_t index, int32_t cp, dota::Vec3 val)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Particle_Destroy, (int32_t index)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Menu_CreateTab,                                                  \
    (std::string_view first, std::string_view section,                         \
     std::string_view second)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Menu_CreateSubTab,                                               \
    (uint64_t parent_tab, std::string_view sub_tab)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Menu_CreateGroup,                                                \
    (uint64_t tab_id, std::string_view group_name)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Menu_CreateWidget,                                               \
    (uint64_t group_id, uint8_t kind, std::string_view name,                   \
     const void *init_data)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Menu_GetBool, (uint64_t widget_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetBool, (uint64_t widget_id, bool v)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(int32_t, Menu_GetInt, (uint64_t widget_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetInt, (uint64_t widget_id, int32_t v)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(float, Menu_GetFloat, (uint64_t widget_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetFloat, (uint64_t widget_id, float v)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Color, Menu_GetColor, (uint64_t widget_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetColor, (uint64_t widget_id, dota::Color v)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetWidgetMeta,                                                  \
    (uint64_t widget_or_tab_id, uint8_t meta_kind, std::string_view str,       \
     bool flag)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetWidgetCallback,                                              \
    (uint64_t widget_id, void (*cb)(void *), void *ctx, bool force_call)) DOTA_VERB(Draw, kCapDraw, Normal) \
  /* SAM-175: Hook_Subscribe is ungated (cap 0): every plugin's own ticks/draw  \
   * arrive through it, so default loads must keep the verb. Middleware power  \
   * (non-lifecycle topics) is denied at subscribe time by the host (needs     \
   * kCapIntercept), and injection stays gated below. */                        \
  X(uint64_t, Hook_Subscribe,                                                  \
    (dota::TopicId topic,                                                      \
     dota::Enum::Flow(*cb)(void *ctx, const void *payload, size_t size),       \
     void *ctx, int32_t priority)) DOTA_VERB(Game, None, Normal)                                             \
  X(void, Hook_Unsubscribe, (uint64_t sub_id)) DOTA_VERB(Game, None, Normal)                                 \
  X(dota::Enum::Flow, Hook_Publish,                                            \
    (dota::TopicId topic, const void *payload, size_t size)) DOTA_VERB(Game, kCapIntercept, Normal) \
  X(bool, Service_Register, (dota::Hash64 service_id, const void *api_table)) DOTA_VERB(Game, kCapServices, Normal) \
  X(const void *, Service_Query, (dota::Hash64 service_id)) DOTA_VERB(Game, kCapServices, Normal) \
  X(void, Log_Write, (uint8_t level, std::string_view msg)) DOTA_VERB(Any, None, Normal)                    \
                                                                               \
  /* [Group:Traits] Omni-SDK Pillar 1 & Extended Unit Stats (dota::traits) */                 \
  /* SAM-189 worker rule: calcs read live NPC state — Game. */               \
  X(int32_t, Hero_GetPlayerID, (dota::Handle hero)) DOTA_VERB(Game, None, Normal)                            \
  X(float, NPC_GetPhysicalArmor, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                           \
  X(float, NPC_GetMagicalResistance, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                       \
  X(float, NPC_GetStatusResistance, (dota::Handle npc)) DOTA_VERB(Game, None, Normal)                        \
  X(float, NPC_GetBarrier,                                                     \
    (dota::Handle npc, dota::Enum::DamageType dmg_type)) DOTA_VERB(Game, None, Normal)                       \
  X(float, NPC_GetModifierProperty,                                            \
    (dota::Handle npc, dota::Enum::ModifierFunction fn)) DOTA_VERB(Game, None, Normal)                       \
  X(float, NPC_GetModifierPropertyHighest,                                     \
    (dota::Handle npc, dota::Enum::ModifierFunction fn)) DOTA_VERB(Game, None, Normal)                       \
  X(bool, Traits_ClassifyAbility,                                              \
    (dota::Handle ability, dota::TraitDescriptor * out_desc)) DOTA_VERB(Game, None, Normal)                  \
  X(float, Traits_CalcEffectiveDamage,                                         \
    (dota::Handle ability, dota::Handle target)) DOTA_VERB(Game, None, Normal)                               \
  X(float, Traits_CalcEffectiveDuration,                                       \
    (dota::Handle ability, dota::Handle target)) DOTA_VERB(Game, None, Normal)                               \
                                                                               \
  /* [Group:Monitors] Omni-SDK Pillar 2: Monitors & Spatial Escape (dota::monitors) */          \
  /* SAM-189 worker rule: live monitor reads — Game. */                       \
  X(bool, Monitors_GetRoshanStatus, (dota::RoshanStatusAbi * out_status)) DOTA_VERB(Game, None, Normal)      \
  X(size_t, Monitors_GetActiveTeleports,                                       \
    (dota::TeleportInfoAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)                       \
  X(size_t, Monitors_GetNeutralCamps,                                          \
    (dota::CampInfoAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)                           \
  X(dota::Vec3, Spatial_FindSafestPointInDisc,                                 \
    (dota::Vec3 center, float radius)) DOTA_VERB(Game, None, Normal)                                         \
                                                                               \
  /* [Group:Net] Omni-SDK Pillar 3: Bidirectional Net, GC, UserCmd & Orders (dota::net) */ \
  /* SAM-189 worker rule: packet and structured-order paths — Game. */        \
  X(void, Net_SendPacket,                                                      \
    (uint32_t msg_id, const void *payload, size_t size, bool reliable)) DOTA_VERB(Game, None, Normal)        \
  X(void, Net_SpoofRecvPacket,                                                 \
    (uint32_t msg_id, const void *payload, size_t size)) DOTA_VERB(Game, None, Normal)                       \
  X(uint64_t, Net_InterceptPacket,                                             \
    (bool is_recv, uint32_t msg_id,                                            \
     uint8_t (*cb)(void *ctx, void *payload, size_t size), void *ctx,          \
     int32_t priority)) DOTA_VERB(Game, kCapNet, Normal) \
  X(bool, Net_RequestGC,                                                       \
    (uint32_t emsg_id, const void *req, size_t req_size, void *resp,           \
     size_t *resp_size)) DOTA_VERB(Game, None, Normal)                                                       \
  X(void, Net_IssueStructuredOrder,                                            \
    (const dota::StructuredOrderAbi &ord, int32_t priority)) DOTA_VERB(Game, kCapOrders, Normal) \
  X(dota::CUserCmd *, Net_GetCurrentUserCmd, ()) DOTA_VERB(Game, kCapUserOrders, Normal) \
                                                                               \
  /* [Group:Scene] Omni-SDK Pillar 4: Scene, Shaders, BakedSurface, WorldPolygon, GUI        \
   * (dota::scene / gfx / gui)                                                \
   * SAM-189 worker rule: every verb here carries kCapDraw — Draw. */        \
  X(void, Scene_SetWorldLighting,                                              \
    (dota::Color ambient, dota::Color shadow, float specular_power)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Scene_SetWeatherMode, (int32_t weather_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Scene_SetRiverPaint, (int32_t river_type)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Scene_ReplaceTreeModels, (std::string_view vmdl_path, float scale)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Scene_SetFogClip,                                                    \
    (bool disable_white_fog, bool render_particles_in_fow, float far_z)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Scene_SetEntityModel,                                                \
    (dota::Handle ent, std::string_view vmdl_path)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Scene_SetMeshGroupMask, (dota::Handle ent, uint64_t mask)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Scene_SetArcanaColorGem, (dota::Handle ent, dota::Color gem_color)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Scene_SetEntityGlow,                                                 \
    (dota::Handle ent, bool enable, dota::Color glow_color)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Gfx_CompileShader, (uint8_t stage, std::string_view hlsl_code)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Gfx_SetShaderUniform,                                                \
    (uint64_t shader_id, std::string_view name, const void *data,              \
     size_t bytes)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Gfx_CreateBakedSurface, (std::string_view id, dota::Vec2 size)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Gfx_InvalidateBakedSurface, (uint64_t surf_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Gfx_RenderBakedSurface,                                              \
    (uint64_t surf_id, dota::Vec2 pos, bool (*bake_cb)(void *ctx), void *ctx,  \
     float opacity)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Gfx_BlurBakedSurface, (uint64_t surf_id, float radius)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Gfx_BlurScreenRect,                                                  \
    (dota::Vec2 min_pt, dota::Vec2 max_pt, float strength)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Gfx_DrawPolygon3D,                                                   \
    (std::span<const dota::Vec3> pts, dota::Color border, dota::Color fill,    \
     float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Rect, Gui_TopBarHeroPortrait, (int32_t player_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Rect, Gui_TopBarUltimateIndicator, (int32_t player_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Rect, Gui_LowerHudAbilitySlot, (uint32_t slot_idx)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Rect, Gui_LowerHudInventorySlot, (uint32_t slot_idx)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Rect, Gui_MinimapBounds, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Vec3, Gui_MinimapToWorld, (dota::Vec2 screen_pt)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Vec2, Gui_WorldToMinimap, (dota::Vec3 world_pt)) DOTA_VERB(Draw, kCapDraw, Normal) \
                                                                               \
  /* [Group:NavAnim] Omni-SDK Pillar 5: Dynamic NavMesh & Subtick Attachment Emulation         \
   * (dota::nav / dota::anim) */                                               \
  X(uint64_t, Nav_AddCircleBlocker,                                            \
    (dota::Vec3 center, float radius, float duration_sec))                     \
  X(uint64_t, Nav_AddSegmentBlocker,                                           \
    (dota::Vec3 p1, dota::Vec3 p2, float thickness, float duration_sec))       \
  X(uint64_t, Nav_AddDangerPolygon,                                            \
    (std::span<const dota::Vec3> pts, float traversal_cost_multiplier,         \
     float duration_sec))                                                      \
  X(void, Nav_RemoveObstacle, (uint64_t obstacle_id))                          \
  X(std::span<const dota::Vec3>, Nav_FindSafePath,                             \
    (dota::Handle mover, dota::Vec3 goal, bool ignore_trees))                  \
  X(dota::Vec3, Anim_EmulateAttachment,                                        \
    (dota::Handle unit, std::string_view attach_name,                          \
     dota::Enum::GameActivity activity, float cycle_0_to_1, int32_t variant))  \
                                                                               \
  /* [Group:DevTools] Omni-SDK Pillar 6 & 7: CustomNetTables, Profiler, DevTools Inspector */   \
  X(std::string_view, Schema_ReadNetTableString,                               \
    (std::string_view table_name, std::string_view key_name))                  \
  X(float, Schema_ReadNetTableFloat,                                           \
    (std::string_view table_name, std::string_view key_name, float fallback))  \
  X(int64_t, Schema_ReadNetTableInt,                                           \
    (std::string_view table_name, std::string_view key_name,                   \
     int64_t fallback))                                                        \
  X(uint64_t, Profiler_BeginZone, (std::string_view zone_name))                \
  X(void, Profiler_EndZone, (uint64_t zone_token))                             \
  X(bool, DevTools_IsInspectorOpen, ())                                        \
  X(void, DevTools_SetInspectorOpen, (bool open))                              \
                                                                               \
  /* [Group:Arch] Industrial C++20/23 Architecture: Clocks, FrameArena, SoA, order intents, \
   * SemVer, FlightRecorder */                                                 \
  X(float, Clock_GetEngineTime, ())                                            \
  X(float, Clock_GetRealTime, ())                                              \
  X(void *, Arena_Alloc, (size_t bytes, size_t align))                         \
  X(void, Arena_Reset, ())                                                     \
  X(size_t, Arena_GetUsedBytes, ())                                            \
  X(dota::SoAEntityView, World_GetSoAView, ())                                 \
  X(bool, Planner_SubmitIntent,                                                \
    (dota::Handle unit, uint8_t channel_mask, int32_t priority,                \
     uint64_t scope_id, const dota::OrderEvent &order))                        \
  X(bool, Planner_IsScopePreempted, (uint64_t scope_id))                       \
  X(void, Planner_ReleaseScope, (uint64_t scope_id))                           \
  X(bool, Service_RegisterVersioned,                                           \
    (dota::Hash64 service_id, dota::SemVer ver, const void *api_table)) DOTA_VERB(Unmarked, kCapServices, Normal) \
  X(const void *, Service_QueryVersioned,                                      \
    (dota::Hash64 service_id, dota::SemVer min_ver,                            \
     dota::SemVer * out_actual_ver)) DOTA_VERB(Unmarked, kCapServices, Normal) \
  X(uint32_t, Watchdog_GetLastElapsedUs, ())                                   \
  X(void, Recorder_Log, (const dota::FlightRecordEntry &entry))                \
  X(size_t, Recorder_GetRecent,                                                \
    (dota::FlightRecordEntry * out_buf, size_t max_count))                     \
  X(bool, Recorder_DumpToFile, (std::string_view file_path))                   \
                                                                               \
  /* [Group:MicroCrt] Controlled Micro-CRT & Quota Heap (sdk/foundation.hpp & fn/nx core STL)   \
   * SAM-189 worker rule: pure math and caller-buffer format are Any; the     \
   * quota heap and panic stay Game.                                           \
   */                                                                          \
  X(void *, Crt_QuotaAlloc, (size_t size, size_t align)) DOTA_VERB(Game, None, Normal)                       \
  X(void, Crt_QuotaFree, (void *ptr, size_t size, size_t align)) DOTA_VERB(Game, None, Normal)               \
  X(size_t, Crt_GetQuotaUsedBytes, ()) DOTA_VERB(Game, None, Normal)                                         \
  X(void, Crt_SetQuotaLimitBytes, (size_t max_bytes)) DOTA_VERB(Game, None, Normal)                          \
  X(int32_t, Crt_FormatStr,                                                    \
    (char *out_buf, size_t buf_cap, const char *fmt, ...)) DOTA_VERB(Any, None, Normal)                     \
  X(int32_t, Crt_VFormat,                                                      \
    (char *dst, size_t cap, const char *fmt, void *va_list_ptr)) DOTA_VERB(Any, None, Normal)               \
  X(float, Crt_Sin, (float x)) DOTA_VERB(Any, None, Normal)                                                 \
  X(float, Crt_Cos, (float x)) DOTA_VERB(Any, None, Normal)                                                 \
  X(float, Crt_Sqrt, (float x)) DOTA_VERB(Any, None, Normal)                                                \
  X(float, Crt_Atan2, (float y, float x)) DOTA_VERB(Any, None, Normal)                                      \
  X(void, Crt_Panic, (const char *reason, const char *file, int32_t line)) DOTA_VERB(Game, None, Normal)     \
                                                                               \
  /* [Group:HashLookup] Domain-Typed Hash32 Lookup (0 strings in COFF modules) */                 \
  /* SAM-189 worker rule: typed lookups read live inventories — Game. */      \
  X(dota::Handle, NPC_GetItemById,                                             \
    (dota::Handle npc, dota::Hash32 item_id_hash, bool only_active_slots)) DOTA_VERB(Game, None, Normal)     \
  X(dota::Handle, NPC_GetAbilityById,                                          \
    (dota::Handle npc, dota::Hash32 ability_id_hash)) DOTA_VERB(Game, None, Normal)                          \
  X(bool, NPC_HasModifierById, (dota::Handle npc, dota::Hash32 buff_id_hash)) DOTA_VERB(Game, None, Normal)  \
  X(dota::Handle, NPC_GetModifierById,                                         \
    (dota::Handle npc, dota::Hash32 buff_id_hash)) DOTA_VERB(Game, None, Normal)                             \
                                                                               \
  /* [Group:RulesExt] Extended GameRules & Map State */                                         \
  /* SAM-189 worker rule: live rules reads — Game. */                         \
  X(dota::Enum::GameState, GameRules_GetState, ()) DOTA_VERB(Game, None, Normal)                             \
  X(dota::Enum::GameMode, GameRules_GetGameMode, ()) DOTA_VERB(Game, None, Normal)                           \
  X(bool, GameRules_IsDaytime, ()) DOTA_VERB(Game, None, Normal)                                             \
  X(bool, GameRules_IsNightstalkerNight, ()) DOTA_VERB(Game, None, Normal)                                   \
  X(float, GameRules_GetTimeOfDay, ()) DOTA_VERB(Game, None, Normal)                                         \
  X(float, GameRules_GetGlyphCooldown, (dota::Enum::TeamNum team)) DOTA_VERB(Game, None, Normal)             \
  X(float, GameRules_GetScanCooldown, (dota::Enum::TeamNum team)) DOTA_VERB(Game, None, Normal)              \
  X(int32_t, GameRules_GetScanCharges, (dota::Enum::TeamNum team)) DOTA_VERB(Game, None, Normal)             \
                                                                               \
  /* [Group:World] World Queries */                                                          \
  /* SAM-189 worker rule: live world census — Game. */                        \
  X(size_t, World_GetCreeps, (dota::Handle * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)       \
  X(size_t, World_GetTowers, (dota::Handle * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)       \
  X(size_t, World_GetBuildings, (dota::Handle * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)    \
  X(size_t, World_GetCouriers, (dota::Handle * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)     \
  X(size_t, World_GetTrees, (dota::TreeInfoAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)   \
  X(size_t, World_GetRunes, (dota::RuneInfoAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)   \
  X(size_t, World_GetPhysicalItems,                                            \
    (dota::PhysicalItemInfoAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)                   \
  X(size_t, World_GetThinkers,                                                 \
    (dota::ThinkerInfoAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)                        \
  X(size_t, World_GetWards, (dota::WardInfoAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)   \
  X(size_t, World_GetMapObjectives,                                            \
    (dota::Hash32 kind_hash, dota::Handle * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)        \
  X(bool, World_GetCensus, (dota::WorldCensusAbi * out_census)) DOTA_VERB(Game, None, Normal)                \
  X(size_t, World_GetClassCensus,                                              \
    (dota::ClassCensusEntryAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)                   \
                                                                               \
  /* [Group:Economy] Player Economy, Shop & Courier */                                         \
  X(int32_t, Player_GetLocalID, ())                                            \
  X(size_t, Player_GetAllEconomies,                                            \
    (dota::PlayerEconomyAbi * out_buf, size_t max_count))                      \
  X(bool, Player_GetEconomy,                                                   \
    (int32_t player_id, dota::PlayerEconomyAbi *out_econ))                     \
  X(bool, Player_GetPlayerInfo,                                                \
    (int32_t player_id, dota::PlayerInfoAbi *out_info))                        \
  X(bool, Player_GetResourceStats,                                             \
    (int32_t player_id, dota::PlayerResourceStatsAbi *out_stats))              \
  X(bool, Player_GetResourceSummary,                                           \
    (dota::PlayerResourceSummaryAbi * out_summary))                            \
  X(bool, Player_GetEconomyDiagnostics,                                        \
    (dota::EconomyDiagnosticsAbi * out_diag))                                  \
  X(bool, Team_GetStats,                                                       \
    (dota::Enum::TeamNum team, dota::TeamStatsAbi * out_stats))                \
  X(size_t, Player_GetQuickBuy,                                                \
    (int32_t player_id, dota::Hash32 *out_item_ids, size_t max_count))         \
  X(int32_t, Shop_GetItemCostById, (dota::Hash32 item_id_hash))                \
  X(bool, Shop_CanPurchase, (dota::Hash32 item_id_hash, dota::Handle buyer))   \
  X(int32_t, Shop_GetStockCount,                                               \
    (dota::Hash32 item_id_hash, dota::Enum::TeamNum team))                     \
  X(dota::Enum::CourierState, Courier_GetState, (dota::Handle courier))        \
  X(bool, Courier_IsFlying, (dota::Handle courier))                            \
  X(float, Courier_GetRespawnTime, (dota::Handle courier))                     \
                                                                               \
  /* [Group:Projectiles] Projectiles, Attacks & Health Prediction */                               \
  /* SAM-189 worker rule: live projectile and prediction reads — Game. */     \
  X(size_t, Projectiles_GetTracking,                                           \
    (dota::TrackingProjectileAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)                 \
  X(size_t, Projectiles_GetLinear,                                             \
    (dota::LinearProjectileEventAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)              \
  X(size_t, Attacks_GetActive,                                                 \
    (dota::AttackEventAbi * out_buf, size_t max_count)) DOTA_VERB(Game, None, Normal)                        \
  X(float, HealthPred_IncomingDamage, (dota::Handle target, float ahead_sec)) DOTA_VERB(Game, None, Normal)  \
  X(float, HealthPred_PredictHP, (dota::Handle target, float ahead_sec)) DOTA_VERB(Game, None, Normal)       \
                                                                               \
  /* [Group:Input] Input, Camera, ConVar, Panorama, Trace & Net */                           \
  /* SAM-189 worker rule: Trace_* map reads are mutex-guarded (Any); cursor, \
   * keys, camera, ConVar, Panorama and packet verbs stay Game. */            \
  X(dota::Vec2, Input_GetCursorScreenPos, ()) DOTA_VERB(Game, None, Normal)                                  \
  X(dota::Vec3, Input_GetCursorWorldPos, ()) DOTA_VERB(Game, None, Normal)                                   \
  X(dota::Handle, Input_GetEntityUnderCursor, ()) DOTA_VERB(Game, None, Normal)                              \
  X(bool, Input_IsKeyDown, (uint32_t vk)) DOTA_VERB(Game, None, Normal)                                      \
  X(bool, Input_WasKeyPressed, (uint32_t vk)) DOTA_VERB(Game, None, Normal)                                  \
  X(dota::CameraStateAbi, Camera_GetState, ()) DOTA_VERB(Game, None, Normal)                                 \
  X(void, Camera_SetDistance, (float dist)) DOTA_VERB(Game, None, Normal)                                    \
  X(float, ConVar_GetFloat, (dota::Hash32 name_hash, float fallback)) DOTA_VERB(Game, None, Normal)          \
  X(int32_t, ConVar_GetInt, (dota::Hash32 name_hash, int32_t fallback)) DOTA_VERB(Game, None, Normal)        \
  X(std::string_view, ConVar_GetString, (dota::Hash32 name_hash)) DOTA_VERB(Game, None, Normal)              \
  X(bool, Panorama_IsPanelVisible, (dota::Hash32 panel_hash)) DOTA_VERB(Game, None, Normal)                  \
  X(dota::Rect, Panorama_GetPanelRect, (dota::Hash32 panel_hash)) DOTA_VERB(Game, None, Normal)              \
  X(float, Trace_GroundHeight, (dota::Vec2 xy)) DOTA_VERB(Any, None, Normal)                                \
  X(bool, Trace_HasLineOfSight,                                                \
    (dota::Vec3 from, dota::Vec3 to, bool ignore_trees)) DOTA_VERB(Any, None, Normal)                       \
  X(dota::RayCastResultAbi, Trace_RayCastWorld,                                \
    (dota::Vec3 start, dota::Vec3 end, float max_dist)) DOTA_VERB(Any, None, Normal)                        \
  X(void, Net_UninterceptPacket, (uint64_t intercept_id)) DOTA_VERB(Game, None, Normal)                      \
  X(bool, Net_GetChannelStats, (dota::NetChannelStatsAbi * out_stats)) DOTA_VERB(Game, None, Normal)         \
                                                                               \
  /* [Group:Runtime] Arena Watermarks, Async/Main-Tick Jobs, Extended Menu/Config, Render      \
   * Primitives, Awareness & HotState */                                       \
  X(size_t, Arena_SaveWatermark, ())                                           \
  X(void, Arena_RestoreWatermark, (size_t watermark))                          \
  X(void, Jobs_EnqueueAsync,                                                   \
    (void (*fn)(void *ctx), void *ctx, uint64_t owner_token))                  \
  X(void, Jobs_EnqueueMainTick,                                                \
    (void (*fn)(void *ctx), void *ctx, uint64_t owner_token))                  \
  X(void, Jobs_CancelByOwner, (uint64_t owner_token))                          \
  X(bool, Jobs_IsMainThread, ()) DOTA_VERB(Any, None, Normal)                                               \
  X(uint64_t, Menu_CreateCombo,                                                \
    (uint64_t group_id, std::string_view name,                                 \
     std::span<const std::string_view> items, int32_t default_idx)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Menu_CreateMultiSelect,                                          \
    (uint64_t group_id, std::string_view name,                                 \
     std::span<const dota::Hash32> item_ids, uint64_t default_mask)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Menu_GetMultiSelectMask, (uint64_t widget_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetMultiSelectMask, (uint64_t widget_id, uint64_t mask)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Menu_CreatePriorityList,                                         \
    (uint64_t group_id, std::string_view name,                                 \
     std::span<const dota::Hash32> default_order)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(size_t, Menu_GetPriorityOrder,                                             \
    (uint64_t widget_id, dota::Hash32 *out_ids, size_t max_count)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetPriorityOrder,                                               \
    (uint64_t widget_id, std::span<const dota::Hash32> order)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(uint64_t, Menu_CreateButton, (uint64_t group_id, std::string_view name)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Config_SaveProfile, (std::string_view profile_name)) DOTA_VERB(Unmarked, kCapFiles, Normal) \
  X(bool, Config_LoadProfile, (std::string_view profile_name)) DOTA_VERB(Unmarked, kCapFiles, Normal) \
  X(void, Render_Line2D,                                                       \
    (dota::Vec2 p1, dota::Vec2 p2, dota::Color col, float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_RectOutline,                                                  \
    (dota::Vec2 min_pt, dota::Vec2 max_pt, dota::Color col, float rounding,    \
     float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_GradientRect,                                                 \
    (dota::Vec2 min_pt, dota::Vec2 max_pt, dota::Color c_tl, dota::Color c_tr, \
     dota::Color c_br, dota::Color c_bl)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_Arc2D,                                                        \
    (dota::Vec2 center, float radius, float start_deg, float sweep_deg,        \
     dota::Color col, float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_Polyline2D,                                                   \
    (std::span<const dota::Vec2> pts, dota::Color col, float thickness,        \
     bool closed)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_Polyline3D,                                                   \
    (std::span<const dota::Vec3> pts, dota::Color col, float thickness,        \
     bool closed)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_DrawIcon,                                                     \
    (dota::Enum::IconKind kind, dota::Hash32 id_hash, dota::Rect bounds,       \
     float rounding, float opacity)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Awareness_GetLastSeen,                                               \
    (dota::Handle hero, dota::LastSeenInfoAbi * out_info)) DOTA_VERB(Game, None, Normal)                     \
  X(float, Awareness_GetEstimatedCooldown, (dota::Handle ability)) DOTA_VERB(Game, None, Normal)             \
  X(bool, Awareness_IsConfirmedRealHero, (dota::Handle hero)) DOTA_VERB(Game, None, Normal)                  \
  X(void *, HotState_GetOrCreate,                                              \
    (dota::Hash64 key_hash, size_t size, size_t align, uint32_t type_tag,      \
     bool *out_existed))                                                       \
  X(void, HotState_Remove, (dota::Hash64 key_hash))                            \
                                                                               \
  /* [Group:Umbrella] Phase 3: Stateful Trackers, Order Arbitration, Camp/Lane Intelligence,    \
   * Umbrella 100% Parity */                                                   \
  X(size_t, Trackers_GetParticles,                                             \
    (dota::TrackedParticleAbi * out_buf, size_t max_count))                    \
  X(bool, Trackers_GetParticleByIndex,                                         \
    (int32_t particle_index, dota::TrackedParticleAbi *out_info))              \
  X(float, Trackers_GetRecentDamage,                                           \
    (dota::Handle target, float window_sec, dota::Handle attacker_filter))     \
  X(bool, Trackers_GetUnitAnimation,                                           \
    (dota::Handle unit, dota::UnitAnimationStateAbi * out_state))              \
  X(bool, Orders_SubmitTagged, (const dota::TaggedOrderAbi &ord)) DOTA_VERB(Unmarked, kCapOrders, Normal) \
  X(bool, Orders_IsUnderManualOverride, (dota::Handle unit, float window_sec)) DOTA_VERB(Unmarked, kCapUserOrders, Normal) \
  X(bool, Orders_ClaimUnit,                                                    \
    (dota::Handle unit, uint64_t owner_token, int32_t priority,                \
     float duration_sec)) DOTA_VERB(Unmarked, kCapOverride, Normal) \
  X(void, Orders_ReleaseUnit, (dota::Handle unit, uint64_t owner_token))       \
  X(bool, Orders_IsUnitClaimedByOther,                                         \
    (dota::Handle unit, uint64_t owner_token)) DOTA_VERB(Unmarked, kCapOverride, Normal) \
  X(bool, Humanizer_IsInServerCameraBounds, (dota::Vec3 pos))                  \
  X(dota::Vec3, Humanizer_GetServerCameraPos, ())                              \
  X(dota::Vec3, Humanizer_GetServerCursorPos, ())                              \
  X(bool, Humanizer_IsSafeTarget, (dota::Handle entity))                       \
  X(bool, Humanizer_IsSafeToCastOrder, ())                                     \
  X(int32_t, Humanizer_OrdersCanBeCastedThisTick, ())                          \
  X(size_t, Camp_GetBoxes, (dota::CampBoxInfoAbi * out_buf, size_t max_count)) \
  X(dota::Handle, CustomEntities_GetSpiritBear, (dota::Handle hero))           \
  X(dota::Handle, CustomEntities_GetTempestDouble, (dota::Handle hero))        \
  X(dota::Handle, CustomEntities_GetVengeIllusion, (dota::Handle hero))        \
  X(dota::Handle, CustomEntities_GetTetheredUnit, (dota::Handle hero))         \
  X(int32_t, CustomEntities_GetMeepoIndex, (dota::Handle hero))                \
  X(size_t, Lane_GetWaves,                                                     \
    (dota::LaneWaveInfoAbi * out_buf, size_t max_count))                       \
  X(dota::LaneClashPredictionAbi, Lane_PredictClash,                           \
    (dota::Enum::LaneId lane))                                                 \
  X(dota::Enum::RuneType, Item_GetBottleRuneType, (dota::Handle bottle))       \
  X(dota::Enum::Attribute, Item_GetPowerTreadsStat,                            \
    (dota::Handle power_treads))                                               \
  X(dota::Enum::Attribute, Item_GetVambraceStat, (dota::Handle vambrace))      \
  X(size_t, Item_GetTierTokenChoices,                                          \
    (dota::Handle tier_token, dota::Hash32 * out_ids, size_t max_count))       \
  X(dota::Enum::DrunkenBrawlerState, Ability_GetDrunkenBrawlerState,           \
    (dota::Handle ability))                                                    \
  X(bool, Player_GetNeutralInfo,                                               \
    (int32_t player_id, dota::PlayerNeutralInfoAbi *out_info))                 \
  X(size_t, Player_GetSelectedUnits,                                           \
    (dota::Handle * out_buf, size_t max_count))                                \
  X(void, Player_AddSelectedUnit, (dota::Handle unit))                         \
  X(void, Player_ClearSelectedUnits, ())                                       \
  X(dota::Handle, Player_GetQueryUnit, ())                                     \
  X(void, Player_SetQueryUnit, (dota::Handle unit))                            \
  X(void, Engine_SetQuickBuy, (dota::Hash32 item_id_hash, bool reset))         \
  X(dota::Enum::UnitTypeFlags, NPC_GetUnitTypeFlags, (dota::Handle npc))       \
  X(float, NPC_GetStateDuration,                                               \
    (dota::Handle npc, dota::Enum::ModifierState state))                       \
  X(dota::Vec3, NPC_GetAttachmentPosById,                                      \
    (dota::Handle npc, dota::Hash32 attach_hash))                              \
  X(bool, NPC_HasScepter, (dota::Handle npc))                                  \
  X(bool, NPC_HasShard, (dota::Handle npc))                                    \
  X(bool, NPC_IsInRangeOfShop,                                                 \
    (dota::Handle npc, dota::Enum::ShopType shop, bool specific))              \
  X(dota::Handle, Tower_GetAttackTarget, (dota::Handle tower))                 \
  X(bool, Hero_TalentIsLearned, (dota::Handle hero, int32_t talent_idx))       \
  X(void, Render_RoundedProgressRect,                                          \
    (dota::Vec2 start, dota::Vec2 end, dota::Color col, float pct,             \
     float rounding, float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_ShadowRect,                                                   \
    (dota::Vec2 start, dota::Vec2 end, dota::Color col, float thickness,       \
     float rounding)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_ShadowCircle,                                                 \
    (dota::Vec2 center, float radius, dota::Color col, float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_PushClip, (dota::Vec2 start, dota::Vec2 end, bool intersect)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_PopClip, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_SetGlobalAlpha, (float alpha)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_ResetGlobalAlpha, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Render_CenteredNotification,                                         \
    (std::string_view text, float duration)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, MiniMap_Ping, (dota::Vec3 world_pos, dota::Enum::PingType type)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, MiniMap_DrawCircle,                                                  \
    (dota::Vec3 world_pos, dota::Color col, float size)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, MiniMap_DrawHeroIcon,                                                \
    (dota::Hash32 hero_id_hash, dota::Vec3 world_pos, dota::Color col,         \
     float size)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, MiniMap_IsCursorOnMinimap, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Particle_SetControlPointEnt,                                         \
    (int32_t index, int32_t cp, dota::Handle ent,                              \
     dota::Enum::ParticleAttachment attach, dota::Hash32 attach_hash,          \
     dota::Vec3 offset, bool lock_orient)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Particle_SetShouldDraw, (int32_t index, bool should_draw)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(std::string_view, Localizer_FindToken, (dota::Hash32 token_hash)) DOTA_VERB(Any, None, Normal)          \
  X(std::string_view, Localizer_FindAbilityName, (dota::Hash32 ability_hash)) DOTA_VERB(Any, None, Normal)  \
  X(std::string_view, Localizer_FindItemName, (dota::Hash32 item_hash)) DOTA_VERB(Any, None, Normal)        \
  X(std::string_view, Localizer_FindNpcName, (dota::Hash32 unit_hash)) DOTA_VERB(Any, None, Normal)         \
  X(void, Chat_PrintClient, (std::string_view channel, std::string_view text)) \
  X(void, Chat_Say, (std::string_view channel, std::string_view text))         \
  X(void, Chat_Roll, (int32_t min_val, int32_t max_val))                       \
  X(void, Chat_Flip, ())                                                       \
  X(bool, Storage_SetRoot, (const char *root)) DOTA_VERB(Unmarked, kCapFiles, Normal) \
  X(const char *, Storage_GetRoot, ()) DOTA_VERB(Unmarked, kCapFiles, Normal) \
  X(bool, Storage_Get,                                                         \
    (uint32_t key, void *out, size_t size, size_t *out_size)) DOTA_VERB(Unmarked, kCapFiles, Normal) \
  X(bool, Storage_Set, (uint32_t key, const void *data, size_t size)) DOTA_VERB(Unmarked, kCapFiles, Normal) \
  X(bool, Http_Get,                                                            \
    (const char *url, char *out, size_t out_len, size_t *out_used))            \
  X(bool, Http_Request,                                                        \
    (uint32_t method, const char *url, const char *body, char *out,            \
     size_t out_len, size_t *out_used))                                        \
  X(float, World_GroundZ, (dota::Vec3 pos))                                    \
  X(bool, World_HasLineOfSight, (dota::Vec3 from, dota::Vec3 to))              \
  X(bool, GameRules_IsPaused, ())                                              \
  X(float, GameRules_GetFrameTime, ())                                         \
  X(bool, Input_IsCaptured, ())                                                \
  X(void, MiniMap_DrawLine,                                                    \
    (dota::Vec3 from, dota::Vec3 to, dota::Color col, float thickness)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, ConVar_FindVar, (dota::Hash32 name_hash))                            \
  X(bool, ConVar_SetVarFloat, (dota::Hash32 name_hash, float value))           \
  X(bool, ConVar_SetVarInt, (dota::Hash32 name_hash, int32_t value))           \
  X(bool, ConVar_SetVarString,                                                 \
    (dota::Hash32 name_hash, std::string_view value))                          \
  X(bool, ConVar_FindChildCommand,                                             \
    (dota::Hash32 parent_hash, dota::Hash32 child_hash))                       \
  X(size_t, ConVar_Count, ())                                                  \
  X(size_t, ConVar_Enumerate,                                                  \
    (dota::ConVarInfoAbi * out_buf, size_t max_count))                         \
  X(uint8_t, Permission_GetTier, ())                                           \
  X(bool, Permission_SetTier, (uint8_t tier))                                  \
  X(bool, Permission_IsSvCheatsEnabled, ())                                    \
  X(bool, Permission_CanWriteConVars, ())                                      \
  X(uint64_t, Panorama_Find, (dota::Hash32 id_hash))                           \
  X(uint64_t, Panorama_Child, (uint64_t parent, dota::Hash32 id_hash))         \
  X(uint64_t, Panorama_Parent, (uint64_t panel))                               \
  X(size_t, Panorama_ChildCount, (uint64_t panel))                             \
  X(uint64_t, Panorama_ChildAt, (uint64_t panel, size_t index))                \
  X(bool, Panorama_PanelVisible, (uint64_t panel))                             \
  X(dota::Rect, Panorama_PanelRect, (uint64_t panel))                          \
  X(size_t, Panorama_GetText, (uint64_t panel, char *out, size_t out_len))     \
  X(void, Panorama_SetText, (uint64_t panel, std::string_view text))           \
  X(uint64_t, Menu_CreateText,                                                 \
    (uint64_t group_id, std::string_view name, std::string_view initial)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(size_t, Menu_GetText, (uint64_t widget_id, char *out, size_t out_len)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetText, (uint64_t widget_id, std::string_view text)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetSearch, (uint64_t scope_id, std::string_view query)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Menu_WidgetMatches, (uint64_t widget_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetThemeColor, (uint8_t slot, dota::Color color)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Color, Menu_GetThemeColor, (uint8_t slot)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Events_PostChat,                                                     \
    (dota::Hash32 channel, dota::Handle sender, std::string_view text))        \
  X(void, Events_PostOverhead,                                                 \
    (dota::Handle unit, dota::Hash32 alert, int32_t value))                    \
  X(void, Events_PostText, (uint32_t codepoint, uint16_t vk))                  \
  X(void, Events_PostGame,                                                     \
    (dota::Hash32 name, dota::Handle entity, int32_t n, float f))              \
  X(void, Events_PostGameEx, (const dota::GameEventExAbi *ev))                 \
  X(void, Events_PostGesture,                                                  \
    (dota::Handle unit, int32_t activity, float rate))                         \
  X(size_t, Events_CopyChat, (dota::ChatLineEvent * out, size_t max_count))    \
  X(size_t, Events_CopyOverhead,                                               \
    (dota::OverheadEvent * out, size_t max_count))                             \
  X(size_t, Events_CopyText, (dota::TextInputEvent * out, size_t max_count))   \
  X(size_t, Events_CopyGame, (dota::GameEventAbi * out, size_t max_count))     \
  X(size_t, Events_CopyGameEx, (dota::GameEventExAbi * out, size_t max_count)) \
  X(size_t, Events_CopyGameExSince,                                            \
    (dota::GameEventExAbi * out, size_t max_count, uint64_t * cursor))         \
  X(size_t, Events_CopyGesture, (dota::GestureEvent * out, size_t max_count))  \
  X(size_t, Events_CopySpawned, (dota::Handle * out, size_t max_count))        \
  X(size_t, Events_CopyDying, (dota::Handle * out, size_t max_count))          \
  X(bool, Ui_BeginWindow,                                                      \
    (std::string_view label, bool *p_open, uint32_t flags)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_EndWindow, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_BeginChild, (std::string_view id, dota::Vec2 size)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_EndChild, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_TreeNode, (std::string_view label)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_TreePop, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_CollapsingHeader, (std::string_view label)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_Text, (std::string_view text)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_TextColored, (dota::Color color, std::string_view text)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_Separator, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_SameLine, (float offset_x)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_NewLine, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_Spacing, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_Button, (std::string_view label, dota::Vec2 size)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_Checkbox, (std::string_view label, bool *value)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_SliderInt,                                            \
    (std::string_view label, int32_t *value, int32_t min_v, int32_t max_v)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_SliderFloat,                                          \
    (std::string_view label, float *value, float min_v, float max_v)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_Combo,                                                \
    (std::string_view label, int32_t *current,                                 \
     std::span<const std::string_view> items)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_InputText,                                            \
    (std::string_view label, char *out, size_t cap, size_t *out_used)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_ColorEdit,                                            \
    (std::string_view label, dota::Color * color)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_ProgressBar, (float fraction, dota::Vec2 size)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_PlotLines,                                                        \
    (std::string_view label, std::span<const float> values)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_PushStyleVar, (uint8_t kind, float value)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_PopStyleVar, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_PushStyleColor, (uint8_t kind, dota::Color color)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_PopStyleColor, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_SetNextWindowPos, (dota::Vec2 pos)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_SetNextWindowSize, (dota::Vec2 size)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_IsItemHovered, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_IsItemClicked, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Rect, Ui_GetItemRect, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::Vec2, Ui_GetCursorScreenPos, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_WantCaptureMouse, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_WantCaptureKeyboard, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_PushId, (std::string_view id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_PopId, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_BeginMenuBar, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_EndMenuBar, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_BeginMenu, (std::string_view label, bool enabled)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_EndMenu, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_MenuItem,                                             \
    (std::string_view label, std::string_view shortcut, bool selected,         \
     bool enabled)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_Selectable, (std::string_view label, bool *selected)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_RadioButton, (std::string_view label, bool active)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_DragInt,                                              \
    (std::string_view label, int32_t *value, float speed, int32_t min_v,       \
     int32_t max_v)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_DragFloat,                                            \
    (std::string_view label, float *value, float speed, float min_v,           \
     float max_v)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_InputInt, (std::string_view label, int32_t *value)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_InputFloat, (std::string_view label, float *value)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_BeginListBox, (std::string_view label, dota::Vec2 size)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_EndListBox, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_BeginTabBar, (std::string_view id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_EndTabBar, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_BeginTabItem, (std::string_view label, bool *p_open)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_EndTabItem, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_TextWrapped, (std::string_view text)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_BulletText, (std::string_view text)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_LabelText, (std::string_view label, std::string_view value)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_BeginTooltip, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_EndTooltip, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_SetTooltip, (std::string_view text)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(dota::UiResponse, Ui_InputTextMultiline,                                   \
    (std::string_view label, char *out, size_t cap, size_t *out_used)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_SeparatorText, (std::string_view label)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(bool, Ui_BeginTable,                                                       \
    (std::string_view label, int32_t columns, uint32_t flags)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_EndTable, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_TableNextRow, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_TableNextColumn, ()) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Ui_TableSetupColumn,                                                 \
    (std::string_view label, uint32_t flags, float width)) DOTA_VERB(Draw, kCapDraw, Normal) \
                                                                               \
  /* [Group:Gates] Hash-gated schema / interface / global / resource gates.                  \
     Every address, vtable slot and module fact lives in the host; the SDK     \
     only names hashes. Interface_CallByHash dispatches through a host-only    \
     slot map; unresolved method/interface hashes return false. */             \
  X(int32_t, Schema_ResolveOffsetByHash,                                       \
    (dota::Hash32 mod_hash, dota::Hash32 class_hash, dota::Hash32 field_hash)) \
  X(bool, Schema_GetStatic,                                                    \
    (dota::Hash32 mod_hash, dota::Hash32 class_hash, dota::Hash32 field_hash,  \
     void *out_bytes, size_t size))                                            \
  X(void *, Interface_Acquire, (dota::Hash32 interface_hash))                  \
  X(uint32_t, Interface_GetStatus, (dota::Hash32 interface_hash))              \
  X(bool, Interface_CallByHash,                                                \
    (dota::Hash32 interface_hash, dota::Hash32 method_hash,                    \
     const void *args_blob, size_t args_size, void *out_ret, size_t ret_size)) \
  X(void *, Global_Get, (dota::Hash32 global_hash))                            \
  X(void *, Resource_Acquire, (dota::Hash32 resource_hash))                    \
  X(int32_t, Particle_CreateByHash,                                            \
    (dota::Hash32 path_hash, dota::Enum::ParticleAttachment attach,            \
     dota::Handle ent)) DOTA_VERB(Draw, kCapDraw, Normal) \
                                                                              \
  /* [Group:Jobs] Jobs ABI v2 (SAM-57, §6.1/§6.7-М4; R6 добавляет LastRejectReason):      \
   * 5 существующих + 8 новых групп (13 логических вербов, 16 указателей;     \
   * пары через слэш — одна группа) + Jobs_ParallelForEx (14/17; round-1:    \
   * min_batch-подсказка п.5 поверх того же быстрого пути; старый             \
   * Jobs_ParallelFor — min_batch=0) + Jobs_LastRejectReason (15/18; SAM-121:  \
   * причина отказа Spawn/LaneSubmit на поток вызывающего). Решение открытого \
   * вопроса Р5: рост CoreApiTable append-only, отдельного JobsApiTable* нет  \
   * — одна точка входа плагина, пофункционная фильтрация kCapJobs уже есть, \
   * версия одна (kCurrentApiVersion). Только append: порядок и состав выше   \
   * не менять, новые вербы — в конец Jobs-группы.                           \
   * SAM-189 worker rule: clocks, the snapshot ring, pool counters and      \
   * TLS/thread-id queries are Any; scheduling and mutation stay Game. */    \
  /* [Group:Jobs] SAM-119: Trace_ZoneBegin/End — в конце Jobs-группы (append-only). */      \
  X(void, Jobs_PoolInfo, (dota::JobsPoolInfo * out)) DOTA_VERB(Any, None, Normal)                          \
  X(uint64_t, Jobs_Spawn, (const dota::JobsTaskDesc *desc)) DOTA_VERB(Game, None, Normal)                   \
  X(void, Jobs_Join2, (uint64_t a, uint64_t b)) DOTA_VERB(Game, None, Normal)                                \
  X(uint64_t, Jobs_ScopeEnter, (uint64_t owner_token)) DOTA_VERB(Game, None, Normal)                        \
  X(bool, Jobs_ScopeExit, (uint64_t scope_id)) DOTA_VERB(Game, None, Normal)                                 \
  X(bool, Jobs_YieldNow, ()) DOTA_VERB(Game, None, Normal)                                                  \
  X(uint64_t, Jobs_NowNs, ()) DOTA_VERB(Any, None, Normal)                                                 \
  X(uint64_t, Jobs_TickRemainingNs, ()) DOTA_VERB(Any, None, Normal)                                       \
  X(uint64_t, Jobs_SnapshotAcquire, (uint32_t tick)) DOTA_VERB(Any, None, Normal)                          \
  X(void, Jobs_SnapshotRelease, (uint64_t snap_handle)) DOTA_VERB(Any, None, Normal)                       \
  X(uint64_t, Jobs_LaneSubmit,                                                \
    (uint8_t lane, const dota::JobsTaskDesc *desc)) DOTA_VERB(Game, None, Normal)                            \
  X(void, Jobs_ParallelForEx,                                                 \
    (uint32_t count, void (*fn)(void *ctx, uint32_t idx), void *ctx,           \
     uint32_t min_batch)) DOTA_VERB(Game, None, Normal)                                                     \
  X(uint8_t, Jobs_LastRejectReason, ()) DOTA_VERB(Any, None, Normal)                                          \
  X(void, Trace_ZoneBegin,                                                    \
    (const char *name, const char *file, uint32_t line)) DOTA_VERB(Game, None, Normal)                       \
  X(void, Trace_ZoneEnd, ()) DOTA_VERB(Game, None, Normal)                                                   \
                                                                               \
  /* [Group:Reload] SAM-129 hot reload: host-arena copy of the plugin instance, surviving   \
   * unload; the new version restores fields whose name and type match. */    \
  X(void, Reload_StashState, (const void *data, size_t size))                  \
  X(size_t, Reload_TakeState, (void *out, size_t cap))                        \
                                                                              \
  /* [Group:Inspector] SAM-127 in-game inspectors: entity schema fields + plugin Config/state  \
   * fields. Entity reads reuse the existing SEH-guarded Schema_* paths;    \
   * plugin writes land only on the game thread (the overlay queues edits   \
   * and flushes them between ticks, the verb itself re-checks). */          \
  X(size_t, Inspector_GetEntityFieldCount, (dota::Handle target))             \
  X(bool, Inspector_GetEntityFieldAt,                                        \
    (dota::Handle target, size_t index, dota::InspectorFieldInfo *out))       \
  X(bool, Inspector_GetEntityClass,                                          \
    (dota::Handle target, dota::InspectorClassInfo *out))                     \
  X(void, Inspector_RegisterPlugin,                                          \
    (std::string_view name, const void *instance))                            \
  X(void, Inspector_UnregisterPlugin, (dota::Hash32 plugin_hash))             \
  X(void, Inspector_RegisterPluginField,                                     \
    (dota::Hash32 plugin_hash, const dota::InspectorFieldDesc *field))        \
  X(bool, Inspector_ReadPluginField,                                        \
    (dota::Hash32 plugin_hash, dota::Hash32 field_hash, void *out_bytes,      \
     size_t size))                                                            \
  X(bool, Inspector_WritePluginField,                                        \
    (dota::Hash32 plugin_hash, dota::Hash32 field_hash, const void *src_bytes, \
     size_t size))                                                             \
                                                                               \
  X(size_t, Inspector_GetPluginCount, ())                                      \
  X(bool, Inspector_GetPluginAt,                                               \
    (size_t index, dota::InspectorPluginInfo *out))                            \
                                                                              \
  /* [Group:Snapshot] SAM-124: fused SoA-фильтр снапшота (SIMD-ядра хоста, выбор AVX2/SSE2 по  \
   * cpuid при старте; SDK без верба идёт SSE2-путём с тем же результатом). \
   * Только append.                                                           \
   * SAM-189 worker rule: pure filter over the caller view — Any. */          \
  X(size_t, Snapshot_FilterUnits,                                              \
    (const dota::SoAEntityView *view, const dota::FilterSpec *spec,            \
     uint32_t *out_rows, size_t cap)) DOTA_VERB(Any, None, Normal)                                         \
                                                                               \
  /* [Group:Data] SAM-136: host-canonical data tables. The generated globals,              \
   * game_database and ability_specials tables live in the host image          \
   * (dedicated host TUs); plugins read rows through verbs so thin TUs do     \
   * not have to parse the tables. Ability specials already ride the          \
   * existing Data_EvalAbilitySpecial and Data_FindAbilityVData verbs.        \
   * Append-only: new verbs go at the end of the table.                       \
   * SAM-189 worker rule: host .rdata tables, stable for the process        \
   * lifetime — Any. */                                                      \
  X(const dota::db::HeroSpec *, Data_FindHeroSpec, (dota::HeroId hero)) DOTA_VERB(Any, None, Normal)         \
  X(const dota::db::AbilitySpec *, Data_FindAbilitySpec,                       \
    (dota::AbilityId ability)) DOTA_VERB(Any, None, Normal)                                                 \
  X(const dota::db::ItemSpec *, Data_FindItemSpec, (dota::ItemId item)) DOTA_VERB(Any, None, Normal)         \
  X(const dota::globals::GlobalSpec *, Data_FindGlobalSpec,                    \
    (uint32_t name_hash)) DOTA_VERB(Any, None, Normal)                                                      \
                                                                               \
  /* [Group:Data] SAM-136 round-1: thin reference plugin reads (no tables in the TU).      \
   * Linken-popper list rides host .rdata as a span (ItemId is ID vocabulary, \
   * complete via domain_ids); the static cast range is a scalar verb so the  \
   * plugin never dereferences ItemSpec. Append-only. */                       \
  X(std::span<const dota::ItemId>, Data_LinkensPoppers, ()) DOTA_VERB(Any, None, Normal)                     \
  X(float, Data_ItemCastRange, (dota::ItemId item)) DOTA_VERB(Any, None, Normal)                             \
                                                                               \
  /* [Group:Data] SAM-136 round-2: generic runtime lookups so thin TUs never parse the      \
   * game_database/globals tables. Spans point at host .rdata (stable for the  \
   * process lifetime, like Data_LinkensPoppers). Append-only. */               \
  X(const dota::db::ThreatSpec *, Data_FindThreatSpec,                          \
    (dota::BuffId buff)) DOTA_VERB(Any, None, Normal)                                                       \
  X(std::span<const dota::db::RecipeSpec>, Data_RecipesFor,                     \
    (dota::ItemId item)) DOTA_VERB(Any, None, Normal)                                                       \
  X(std::span<const dota::AbilityId>, Data_TalentsFor,                          \
    (dota::HeroId hero)) DOTA_VERB(Any, None, Normal)                                                       \
  X(std::span<const dota::db::HeroFacetSpec>, Data_FacetsFor,                    \
    (dota::HeroId hero)) DOTA_VERB(Any, None, Normal)                                                       \
  X(const dota::db::HeroFacetSpec *, Data_FindFacet,                            \
    (dota::HeroId hero, uint32_t name_hash)) DOTA_VERB(Any, None, Normal)                                    \
  X(size_t, Data_GlobalCount, ()) DOTA_VERB(Any, None, Normal)                                               \
                                                                                \
  /* [Group:Unsafe] SAM-206 (dota::raw, capability kCapRaw): сырой доступ эксперта.          \
   * Каждый верб принимает `reason` (текст raw::Reason<"...">): хост пишет     \
   * его в реестр причин (Unsafe_LedgerAt) и в лог; ошибка возвращается как    \
   * UnsafeFault, а не как падение. Вызов функции/виртуального метода идёт     \
   * через Unsafe_Guard (SEH-остров хоста + типизированный thunk плагина).     \
   * Detour — safetyhook в хосте, VmtHook — PolyHook; снятие обязательно. \
   * SAM-189 worker rule: Raw (game thread + kCapRaw); the read-only ledger \
   * observers are Any.                                                        \
   * Только append. */                                                         \
  X(bool, Mem_ReadGuarded,                                                     \
    (uint64_t addr, void *out, size_t n, std::string_view reason,              \
     dota::UnsafeFault *fault)) DOTA_VERB(Raw, kCapRaw, Heavy) \
  X(bool, Mem_WriteGuarded,                                                    \
    (uint64_t addr, const void *in, size_t n, std::string_view reason,         \
     dota::UnsafeFault *fault)) DOTA_VERB(Raw, kCapRaw, Heavy) \
  X(bool, Unsafe_Guard,                                                        \
    (void (*thunk)(void *ctx), void *ctx, uint64_t addr_hint,                  \
     std::string_view reason, dota::UnsafeFault *fault)) DOTA_VERB(Raw, kCapRaw, Heavy) \
  X(bool, Pattern_Resolve,                                                     \
    (dota::Hash32 module_hash, std::string_view signature, uint32_t flags,     \
     std::string_view reason, dota::UnsafePatternResult *out,                  \
     dota::UnsafeFault *fault)) DOTA_VERB(Raw, kCapRaw, Heavy) \
  X(bool, Module_Info,                                                         \
    (dota::Hash32 module_hash, std::string_view reason,                        \
     dota::UnsafeModuleInfo *out)) DOTA_VERB(Raw, kCapRaw, Heavy) \
  X(uint64_t, Detour_Install,                                                  \
    (uint64_t target, void *destination, void **out_original,                  \
     std::string_view reason, dota::UnsafeFault *fault)) DOTA_VERB(Raw, kCapRaw, Heavy) \
  X(bool, Detour_Remove, (uint64_t id)) DOTA_VERB(Raw, kCapRaw, Heavy) \
  X(uint64_t, VmtHook_Install,                                                 \
    (uint64_t object, uint32_t slot, void *destination, void **out_original,   \
     std::string_view reason, dota::UnsafeFault *fault)) DOTA_VERB(Raw, kCapRaw, Heavy) \
  X(bool, VmtHook_Remove, (uint64_t id)) DOTA_VERB(Raw, kCapRaw, Heavy) \
  X(size_t, Unsafe_LedgerCount, ()) DOTA_VERB(Any, kCapRaw, Heavy) \
  X(bool, Unsafe_LedgerAt, (size_t index, dota::UnsafeLedgerEntry *out)) DOTA_VERB(Any, kCapRaw, Heavy) \
  /* Appendix [Group:Jobs] SAM-158 (R-01): счётчики исполнителя в профиль.    \
   * Верб логически группы Jobs, физически в хвосте таблицы: append-only     \
   * ради legacy-плагинов той же мажоры без манифеста (DecideTableLoad ниже:  \
   * older indices stay valid). Вставка под баннером Jobs сдвигала 36 вербов  \
   * Reload/Inspector/Snapshot/Data/Unsafe — см. tools/check_abi_groups.py    \
   * (Appendix: физический порядок отдельно, атрибуция группе по баннеру). */  \
  X(void, Jobs_PoolStats, (dota::JobsPoolStats *out)) DOTA_VERB(Any, None, Normal)                         \
  /* Appendix [Group:Memory] SAM-174 (B2-8): per-plugin heap with class       \
   * accounting (Mem_AllocTagged), leak ledger with owning module             \
   * (Mem_LeakCount/At), per-module split (Mem_ModuleClassStats), dev guard  \
   * pages (Mem_AllocGuarded/At + FreeGuarded), tagged bump arenas            \
   * (Arena_AllocTagged) and the per-tick handle->pointer cache counters     \
   * (Entity_CacheStats/Arm). Physically last (append-only: table order is   \
   * the ABI — Jobs_PoolStats above keeps its base index, so legacy plugins  \
   * of the same major without a manifest keep working; group attribution    \
   * follows the appendix tag, same rule as Jobs_PoolStats above). */        \
  X(void *, Mem_AllocTagged,                                                   \
    (size_t size, size_t align, uint8_t mem_class, uint32_t file_hash,       \
     uint32_t line))                                                           \
  X(size_t, Mem_LeakCount, ())                                                 \
  X(bool, Mem_LeakAt, (size_t index, dota::MemLeakInfo *out))                 \
  X(bool, Mem_ClassStats,                                                      \
    (uint8_t mem_class, size_t *out_bytes, size_t *out_count))                \
  X(bool, Mem_ModuleClassStats,                                                \
    (uint64_t module_id, uint8_t mem_class, size_t *out_bytes,               \
     size_t *out_count))                                                       \
  X(void *, Mem_AllocGuarded, (size_t size, size_t align))                    \
  X(void, Mem_FreeGuarded, (void *ptr))                                        \
  X(void *, Arena_AllocTagged,                                                \
    (size_t bytes, size_t align, uint8_t mem_class))                          \
  X(void, Entity_CacheStats,                                                   \
    (uint64_t *out_hits, uint64_t *out_misses))                               \
  X(void, Entity_CacheStatsArm, (bool enable))                                 \
  X(void *, Mem_AllocGuardedAt, (size_t size, size_t align,                   \
     uint32_t file_hash, uint32_t line))                                         \
                                                                              \
  /* Merge SAM-163 + SAM-174: Jobs_PoolStats keeps base index 572; 11-verb Memory appendix from dev stays at 573-583 (dev indices stable); 3-verb Jobs appendix from SAM-163 appended last at 584-586. Total 587. */ \
  /* Appendix [Group:Jobs] SAM-163 (plan_v3 R-03): наследование приоритета.   \
   * Вербы логически группы Jobs, физически в конце таблицы: append-only      \
   * (как Jobs_PoolStats выше). Jobs_CurrentTask — id задачи текущего потока  \
   * пула (0 вне пула); Jobs_BoostTask — отдать свой эффективный приоритет    \
   * цели (sticky, min-wins; queued-цель поднимается в очередь, бегущая —     \
   * только донация для транзитивных join); Jobs_UnboostTask — снять донацию  \
   * и вернуть queued-цель на исходную полосу. */                              \
/* Merge SAM-189 + dev SAM-179/SAM-163 (this merge, union): HEAD SAM-189 \
   * level annotations on the 3 Jobs verbs (584-586) kept; dev Runtime     \
   * appendix (11 verbs) follows. Total 598. */                            \
  X(uint64_t, Jobs_CurrentTask, ()) DOTA_VERB(Any, None, Normal)                                            \
  X(void, Jobs_BoostTask, (uint64_t target)) DOTA_VERB(Game, None, Normal)                                  \
  X(void, Jobs_UnboostTask, (uint64_t target)) DOTA_VERB(Game, None, Normal)                                \
                                                                              \
  /* Merge SAM-179 + dev SAM-163 (this merge, union): dev Jobs appendix keeps  \
   * indices 584-586; HEAD SAM-179 Appendix [Group:Runtime] follows at        \
   * 587-594. Total 595. */                                                   \
  /* Appendix [Group:Runtime] SAM-179 (K-12/K-13): файлы плагина через ядро      \
   * (Io_*) и таймеры как объекты ядра на общем колесе (Timer_*). Io-вербы     \
   * открыты всем (cap 0, как Hook_Subscribe): свой каталог — всегда, вне      \
   * своего — только с kCapFiles (проверка пути в вербе, отказ — код           \
   * IoResult, не null-верб); таймеры открыты всем, отписка —                 \
   * Timer_Cancel/ByOwner и CloseOwner на выгрузке. Настройки (K-14) едут      \
   * поверх Io_* + Menu_* из заголовка fn/settings.hpp; хоткей-виджет         \
   * kind=4 хранит vk/key_mode отдельно от ival, поэтому чтение/запись        \
   * хоткея идёт своими вербами ниже (Menu_GetInt/Menu_SetInt kind=4 не       \
   * трогают: GetInt отдаёт ival, SetInt пишет ival). Физически в конце       \
   * таблицы: append-only ради legacy-плагинов той же мажоры; атрибуция       \
   * группе — по appendix-тегу (тот же приём, что у хвостовых вербов выше). */ \
  X(int32_t, Io_Load,                                                            \
    (const char *path, void *out, size_t cap, size_t *out_used))                \
  X(int32_t, Io_Write,                                                           \
    (const char *path, const void *data, size_t size))                          \
  X(int32_t, Io_Append,                                                          \
    (const char *path, const void *data, size_t size))                          \
  X(int32_t, Io_Flush, ())                                                       \
  X(uint64_t, Timer_Arm,                                                         \
    (uint8_t clock, uint64_t delay_units, uint64_t period_units,                 \
     void (*fn)(void *ctx), void *ctx, uint64_t owner, uint8_t level))           \
  X(bool, Timer_Cancel, (uint64_t timer_id))                                     \
  X(uint32_t, Timer_CancelByOwner, (uint64_t owner))                             \
  X(uint32_t, Timer_AliveCount, (uint64_t owner))                                \
  X(int32_t, Menu_GetHotkeyVk, (uint64_t widget_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(int32_t, Menu_GetHotkeyMode, (uint64_t widget_id)) DOTA_VERB(Draw, kCapDraw, Normal) \
  X(void, Menu_SetHotkey, (uint64_t widget_id, int32_t vk, int32_t mode)) DOTA_VERB(Draw, kCapDraw, Normal) \
                                                                              \
  /* Appendix [Group:Arch] SAM-191 (plan_v3 K-09): OTP component-fault        \
   * report (SuperviseRestartSet scope + single-ladder count). Physical end    \
   * of the table (append-only): base indices stay stable for legacy          \
   * same-major plugins. Level Any + cap None: like Watchdog      \
   * (same group) it runs on any thread with no capability — a component      \
   * may fault on a worker — and it only ever reports its own module          \
   * (caller env), so an ungated import cannot escalate. */                   \
  X(bool, Supervision_ReportComponentFault,                                    \
    (uint32_t failed, uint32_t total, uint32_t *out_begin,                     \
     uint32_t *out_count)) DOTA_VERB(Any, None, Normal)                        \
                                                                              \
  /* Appendix [Group:Jobs] SAM-195 (plan_v3 R-21/F-24/B2-9): executor          \
   * dispatch moved to the host. GameExec/PoolExec/IdleExec route through     \
   * these verbs (InlineExec/ReplayExec stay host-free). Physical end of       \
   * the table (append-only): base indices stay stable for legacy             \
   * same-major plugins. All Exec_* verbs are Any: the hop is *initiated*     \
   * from pool threads (worker->game via ContinuesOn for Game, worker may     \
   * resubmit pool/background work for Pool/Idle), so a Game level would     \
   * forbid the primary scenario in static gates; the legacy                  \
   * Jobs_EnqueueMainTick/Jobs_LaneSubmit they front stay Unmarked.           \
   * Cap None on all. */                                                      \
  X(void, Exec_EnqueueGame,                                                    \
    (void (*fn)(void *ctx), void *ctx, uint64_t owner_token)) DOTA_VERB(Any, None, Normal) \
  X(void, Exec_EnqueuePool,                                                    \
    (void (*fn)(void *ctx), void *ctx, uint64_t owner_token)) DOTA_VERB(Any, None, Normal) \
                                                                              \
  /* Appendix [Group:Jobs] SAM-195 round 2: IdleExec dispatch moved to the    \
   * host (Background-lane LaneSubmit + EnqueueAsync fallback inside;         \
   * plugin keeps one verb call + the old-host legacy chain). Same            \
   * Any/None/Normal rationale as the Game/Pool verbs above. */               \
  X(void, Exec_EnqueueIdle,                                                    \
    (void (*fn)(void *ctx), void *ctx, uint64_t owner_token)) DOTA_VERB(Any, None, Normal) \
                                                                              \
  /* Appendix [Group:Inspector] SAM-217 (plan_v3 U-03/R-16): Task publishes  \
   * its suspended async stack (fn::AsyncFrame chain); host walks it with    \
   * fn::AsyncStackTrace into the inspector Tasks window + snapshot.         \
   * Physical end of the table (append-only): base indices stay stable.      \
   * Game: Task::Step runs on the game tick; cap None (debug metadata). */   \
  X(void, Inspector_PublishTaskStack,                                          \
    (uint64_t task_key, const fn::AsyncFrame *frame)) DOTA_VERB(Game, None, Normal) \
                                                                              \
  /* Appendix [Group:Umbrella] SAM-31: attributed damage event for a victim  \
   * from the schema-verified entity_hurt keys (entindex_attacker /          \
   * entindex_inflictor / damage / damagebits). Physical end of the table    \
   * (append-only): base indices stay stable. Game: reads the game-tick      \
   * damage history; cap None (read-only observation, same as                \
   * Trackers_GetRecentDamage). */                                           \
  X(bool, Trackers_GetLastDamage,                                              \
    (dota::Handle target, dota::DamageEventAbi *out_event)) DOTA_VERB(Game, None, Normal) \
                                                                              \
  /* Appendix [Group:Umbrella] SAM-34 (P1-1/P1-2/P1-5): local mock/emit     \
   * feed rings for pings and sounds plus Sound_Play emit. Append-only      \
   * tail. Live incoming ping/sound capture has no verified dispatcher      \
   * (docs/post-patch-runbook.md); PostPing is an injection and requires    \
   * kCapIntercept. Sound_Play is client-side (Draw, kCapDraw). */          \
  X(void, Events_PostPing,                                                    \
    (dota::Handle source, dota::Vec3 pos, dota::Enum::PingType type,          \
     float game_time)) DOTA_VERB(Game, kCapIntercept, Normal)                \
  X(size_t, Events_CopyPings,                                                 \
    (dota::PingEventAbi * out, size_t max_count)) DOTA_VERB(Game, None, Normal) \
  X(size_t, Events_CopySounds,                                                \
    (dota::SoundEventAbi * out, size_t max_count)) DOTA_VERB(Game, None, Normal) \
  X(uint32_t, Sound_Play,                                                     \
    (dota::Hash32 sound_hash, dota::Vec3 pos, float volume,                   \
     dota::Handle source)) DOTA_VERB(Draw, kCapDraw, Normal)

// SAM-164 (plan_v3 K-05): per-verb metadata. `DOTA_VERB(level, cap, cost)`
// trails an X row and is a no-op for every ABI consumer (pin, CoreApiTable,
// bind, import lookup expand X only), so unannotated rows keep working with
// defaults (level=Unmarked, cap=None, cost=Normal). The real table is merged
// by tools/gen_api_verbs.py into sdk/include/dota/detail/api_verbs_gen.hpp
// (single generated table: name, group, level, cap, since, cost). The macro
// stays empty here because the frozen production pin gate requires X rows to
// remain exact (ret, name, args) triples. Part of the ABI X-macro registry
// (AGENTS.md section 5).
#define DOTA_VERB(...) /* per-verb metadata, see tools/gen_api_verbs.py */

// SAM-160 (plan_v3 V-02, Q-05): per-group ABI versions. One row per
// Group-tagged banner section of DOTA_SDK_API_TABLE above, in table
// order (tag form shown on the banners themselves: Group:Memory and so
// on); a group may own several consecutive sections (Jobs owns the Jobs +
// Trace banners, Data owns three SAM-136 banners); a verb belongs to the
// group of the section it is declared under. Patch = fix without signature or
// meaning change and never gates loading. Minor = only additions (new verbs,
// new optional fields); an old plugin keeps loading. Major = change or
// removal; every group shares the single release major (host loads exactly
// one ABI major). Adding a verb therefore means: append under its tagged
// banner + bump that group's minor here + refresh the pin in abi_autogen.hpp
// (its static_assert forces the pin refresh; tools/check_abi_groups.py
// forces the group minor bump against the base revision). Physical
// append-only is the table END (legacy same-major plugins index by offset):
// a verb whose group banner is not last goes last as an Appendix line
// (SAM-158 round-2; the placeholder example is written without the bracketed
// tag form so this comment never parses as a group banner) — group
// attribution follows the tag, physical order stays append-only; the gate
// counts appendix verbs toward the group.
#define DOTA_ABI_GROUPS(G)                                                     \
  G(Memory, 30, 2, 0)                                                          \
  G(Engine, 30, 0, 0)                                                          \
  G(Schema, 30, 0, 0)                                                          \
  G(VData, 30, 0, 0)                                                           \
  G(Units, 30, 0, 0)                                                           \
  G(Actions, 30, 0, 0)                                                         \
  G(Spatial, 30, 0, 0)                                                         \
  G(Stage, 30, 0, 0)                                                           \
  G(Traits, 30, 0, 0)                                                          \
  G(Monitors, 30, 0, 0)                                                        \
  G(Net, 30, 0, 0)                                                             \
  G(Scene, 30, 0, 0)                                                           \
  G(NavAnim, 30, 0, 0)                                                         \
  G(DevTools, 30, 0, 0)                                                        \
  G(Arch, 30, 1, 0)                                                            \
  G(MicroCrt, 30, 0, 0)                                                        \
  G(HashLookup, 30, 0, 0)                                                      \
  G(RulesExt, 30, 0, 0)                                                        \
  G(World, 30, 0, 0)                                                           \
  G(Economy, 30, 0, 0)                                                         \
  G(Projectiles, 30, 0, 0)                                                     \
  G(Input, 30, 0, 0)                                                           \
  G(Runtime, 30, 2, 0)                                                         \
  G(Umbrella, 30, 2, 0)                                                        \
  G(Gates, 30, 0, 0)                                                           \
  G(Jobs, 30, 4, 0)                                                            \
  G(Reload, 30, 0, 0)                                                          \
  G(Inspector, 30, 1, 0)                                                       \
  G(Snapshot, 30, 0, 0)                                                        \
  G(Data, 30, 0, 0)                                                            \
  G(Unsafe, 30, 0, 0)

namespace dota::abi {

// Release major every group shares: must equal kCurrentApiVersion >> 16
// (checked in abi_autogen.hpp). kCurrentApiVersion itself stays the release
// major marker; evolution rides group minors.
inline constexpr std::uint16_t kAbiReleaseMajor = 30;

struct GroupVersion {
  std::uint16_t major = kAbiReleaseMajor;
  std::uint16_t minor = 0;
  std::uint16_t patch = 0;
};

inline constexpr bool operator==(const GroupVersion &a,
                                 const GroupVersion &b) noexcept {
  return a.major == b.major && a.minor == b.minor && a.patch == b.patch;
}

// Major encoded in a CoreApiTable version word (0xMMMM'mmmm layout).
inline constexpr std::uint16_t AbiMajor(std::uint32_t table_version) noexcept {
  return static_cast<std::uint16_t>(table_version >> 16);
}

enum class LoadDecision : std::uint8_t { kLoad, kRejectMajor, kRejectTooNew };

// Group-level load policy: same major and plugin not newer than host loads;
// a foreign major is rejected (message points at `f3n migrate`, see
// docs/migrate.md); a plugin wanting a newer minor needs a newer host.
// Patch never gates: patch = no signature or meaning change by definition.
inline constexpr LoadDecision Decide(GroupVersion host,
                                     GroupVersion want) noexcept {
  if (want.major != host.major)
    return LoadDecision::kRejectMajor;
  if (want.minor > host.minor)
    return LoadDecision::kRejectTooNew;
  return LoadDecision::kLoad;
}

inline constexpr bool AbiIsSpace(char c) noexcept {
  return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

inline constexpr std::string_view AbiTrim(std::string_view s) noexcept {
  while (!s.empty() && AbiIsSpace(s.front()))
    s.remove_prefix(1);
  while (!s.empty() && AbiIsSpace(s.back()))
    s.remove_suffix(1);
  return s;
}

inline constexpr unsigned AbiParseUint(std::string_view s, bool &ok) noexcept {
  unsigned v = 0;
  ok = !s.empty();
  for (char c : s) {
    if (c < '0' || c > '9') {
      ok = false;
      return 0;
    }
    v = v * 10 + static_cast<unsigned>(c - '0');
    if (v > 65535) {
      ok = false;
      return 0;
    }
  }
  return v;
}

struct GroupInfo {
  const char *name;
  GroupVersion version;
};

#define DOTA_ABI_GROUP_ROW(name, major, minor, patch)                          \
  {#name, {major, minor, patch}},
inline constexpr GroupInfo kAbiGroups[] = {DOTA_ABI_GROUPS(DOTA_ABI_GROUP_ROW)};
#undef DOTA_ABI_GROUP_ROW

#define DOTA_ABI_GROUP_MAJOR_CHECK(name, major, minor, patch)                  \
  static_assert(major == kAbiReleaseMajor,                                     \
                "SAM-160 V-02: host supports exactly one ABI major");
DOTA_ABI_GROUPS(DOTA_ABI_GROUP_MAJOR_CHECK)
#undef DOTA_ABI_GROUP_MAJOR_CHECK

struct GroupIndex {
  const GroupInfo *groups = nullptr;
  std::size_t count = 0;
};

inline constexpr GroupIndex kAbiGroupIndex() noexcept {
  return GroupIndex{kAbiGroups,
                    sizeof(kAbiGroups) / sizeof(kAbiGroups[0])};
}

struct RequiresVerdict {
  LoadDecision decision = LoadDecision::kLoad;
  // Present but unparsable manifest: the loader rejects (fail closed) with
  // a manifest-format message instead of a version message.
  bool malformed = false;
  std::string_view group{}; // failing entry's group (empty when kLoad)
  GroupVersion want{};      // parsed want at failure
  GroupVersion host{};      // host group version at failure (zero = unknown)
};

inline constexpr int FindGroupIndex(GroupIndex gi,
                                    std::string_view name) noexcept {
  for (std::size_t i = 0; i < gi.count; ++i) {
    if (std::string_view(gi.groups[i].name) == name)
      return static_cast<int>(i);
  }
  return -1;
}

// Manifest text grammar: "Group>=MAJOR.MINOR[,Group>=MAJOR.MINOR...]".
// Minor may be omitted (means 0); a patch part is parsed and ignored;
// whitespace around tokens is skipped; empty entries (trailing comma) are
// skipped. Unknown group = the host does not provide it = kRejectTooNew.
inline constexpr RequiresVerdict
CheckRequires(GroupIndex gi, std::string_view text) noexcept {
  RequiresVerdict ok{};
  std::size_t pos = 0;
  while (pos <= text.size()) {
    std::size_t comma = text.find(',', pos);
    if (comma == std::string_view::npos)
      comma = text.size();
    const std::string_view entry = AbiTrim(text.substr(pos, comma - pos));
    pos = comma + 1;
    if (entry.empty())
      continue;
    const std::size_t ge = entry.find(">=");
    if (ge == std::string_view::npos)
      return RequiresVerdict{LoadDecision::kRejectTooNew, true, entry, {}, {}};
    const std::string_view name = AbiTrim(entry.substr(0, ge));
    const std::string_view ver = AbiTrim(entry.substr(ge + 2));
    if (name.empty() || ver.empty())
      return RequiresVerdict{LoadDecision::kRejectTooNew, true, entry, {}, {}};
    GroupVersion want{};
    bool w_ok = false;
    std::size_t dot1 = ver.find('.');
    want.major = static_cast<std::uint16_t>(
        AbiParseUint(ver.substr(0, dot1), w_ok));
    if (!w_ok)
      return RequiresVerdict{LoadDecision::kRejectTooNew, true, entry, {}, {}};
    if (dot1 != std::string_view::npos) {
      const std::string_view rest = ver.substr(dot1 + 1);
      const std::size_t dot2 = rest.find('.');
      bool m_ok = false;
      want.minor = static_cast<std::uint16_t>(
          AbiParseUint(rest.substr(0, dot2), m_ok));
      if (!m_ok)
        return RequiresVerdict{LoadDecision::kRejectTooNew, true, entry, {},
                               {}};
      // Optional patch part: parsed so typos in it still fail closed, but
      // never compared (patch never gates loading).
      if (dot2 != std::string_view::npos) {
        bool p_ok = false;
        AbiParseUint(AbiTrim(rest.substr(dot2 + 1)), p_ok);
        if (!p_ok)
          return RequiresVerdict{LoadDecision::kRejectTooNew, true, entry, {},
                                 {}};
      }
    }
    const int idx = FindGroupIndex(gi, name);
    if (idx < 0)
      return RequiresVerdict{LoadDecision::kRejectTooNew, false, name, want,
                             GroupVersion{0, 0, 0}};
    const GroupVersion host = gi.groups[static_cast<std::size_t>(idx)].version;
    if (Decide(host, want) != LoadDecision::kLoad)
      return RequiresVerdict{Decide(host, want), false, name, want, host};
  }
  return ok;
}

struct TableVerdict {
  LoadDecision decision = LoadDecision::kLoad;
  // NOTE: named `req`, not `requires` — `requires` is a C++20 keyword (MSVC
  // rejects it as a member name, C2059).
  RequiresVerdict req{};
};

// Table-level load gate shared by all three loader paths (COFF, DLL,
// manual-map) and exercised by the SAM-160 suite. Major mismatch rejects;
// same major with no manifest (legacy plugin) loads — the table is
// append-only, so older indices stay valid; with a manifest each entry is
// gated per group (a newer minor needs a newer host).
inline constexpr TableVerdict DecideTableLoad(std::uint32_t host_version,
                                              std::uint32_t plugin_version,
                                              GroupIndex gi,
                                              std::string_view req_text) noexcept {
  if (AbiMajor(plugin_version) != AbiMajor(host_version))
    return TableVerdict{LoadDecision::kRejectMajor, RequiresVerdict{}};
  if (AbiTrim(req_text).empty())
    return TableVerdict{LoadDecision::kLoad, RequiresVerdict{}};
  RequiresVerdict r = CheckRequires(gi, req_text);
  if (r.malformed)
    return TableVerdict{LoadDecision::kRejectTooNew, r};
  return TableVerdict{r.decision, r};
}

// Adding verbs to a group: minor grows, patch resets. Workflow helper for
// the bump step (test-covered); the loader consumes Decide/CheckRequires.
inline constexpr GroupVersion WithAddedVerbs(GroupVersion g) noexcept {
  return GroupVersion{g.major, static_cast<std::uint16_t>(g.minor + 1), 0};
}

// Manifest format: a plugin states per-group needs in an optional exported
// symbol `DotaPluginAbiRequires`, e.g. "Units>=29.0,Net>=29.1" (patch is
// never written and never gates). All three loader paths read the symbol
// when present and enforce it via DecideTableLoad below; absent manifest +
// same major loads (append-only table). Documented in docs/layers.md.
inline constexpr char kAbiRequiresSymbol[] = "DotaPluginAbiRequires";

// Default manifest content: the SDK's own group versions, for plugins to
// export verbatim (DOTA_SCRIPT* do it automatically; manual entries define
// `DotaPluginAbiRequires` with this value, see docs/layers.md).
#define DOTA_ABI_REQUIRE_ENTRY(name, major, minor, patch)                      \
  #name ">=" #major "." #minor ","
inline constexpr char kAbiRequiresDefault[] = DOTA_ABI_GROUPS(
    DOTA_ABI_REQUIRE_ENTRY);
// Part of the ABI X-macro registry (AGENTS.md section 5): kept defined so
// plugin data exports can initialize from the literal. A
// `const char DotaPluginAbiRequires[]` export cannot be initialized from the
// `kAbiRequiresDefault` array (MSVC C2440) — only from a string literal.
#define DOTA_ABI_REQUIRES_DEFAULT_LITERAL                                      \
  DOTA_ABI_GROUPS(DOTA_ABI_REQUIRE_ENTRY)

} // namespace dota::abi
