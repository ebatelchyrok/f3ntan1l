// Сгенерировано: just gen (IR b61350d5cc4f243b, Dota build 11300839). Не править.
// Source: routing IR (CUE export of tools/codegen-cue + overlays); names verified vs dump census + fresh dump.
// The host scan matches live entities by ancestor-name hash; these constants
// are the only place family class names turn into hashes. No RVA, offset,
// vtable slot or address is stored here.
#pragma once

#include <cstdint>

namespace dota::scan {

inline constexpr std::uint32_t kScanObsWard = 0xBCE4CD3Au;  // CDOTA_NPC_Observer_Ward

inline constexpr std::uint32_t kScanSentryWard = 0xA0620C50u;  // CDOTA_NPC_Observer_Ward_TrueSight

inline constexpr std::uint32_t kScanGameRulesPrx = 0x9DCDCDA6u;  // C_DOTAGamerulesProxy

inline constexpr std::uint32_t kScanPlayerCtrl = 0xDD233414u;  // C_DOTAPlayerController

inline constexpr std::uint32_t kScanDotaTeam = 0xD4321EB8u;  // C_DOTATeam

inline constexpr std::uint32_t kScanNpcAdditive = 0x9152BA3Fu;  // C_DOTA_BaseNPC_Additive

inline constexpr std::uint32_t kScanBuilding = 0x13FFE427u;  // C_DOTA_BaseNPC_Building

inline constexpr std::uint32_t kScanCreep = 0xC060D42Cu;  // C_DOTA_BaseNPC_Creep

inline constexpr std::uint32_t kScanHero = 0x08E5954Fu;  // C_DOTA_BaseNPC_Hero

inline constexpr std::uint32_t kScanTower = 0x6EEB2688u;  // C_DOTA_BaseNPC_Tower

inline constexpr std::uint32_t kScanDataNonSpectator = 0x7EDD4242u;  // C_DOTA_DataNonSpectator

inline constexpr std::uint32_t kScanPhysItem = 0x4006B47Fu;  // C_DOTA_Item_Physical

inline constexpr std::uint32_t kScanRune = 0x5CC77DA2u;  // C_DOTA_Item_Rune

inline constexpr std::uint32_t kScanPlayerRes = 0xD8E2E5F7u;  // C_DOTA_PlayerResource

inline constexpr std::uint32_t kScanTempTree = 0x63599980u;  // C_DOTA_TempTree

inline constexpr std::uint32_t kScanCourier = 0x08A186C0u;  // C_DOTA_Unit_Courier

inline constexpr std::uint32_t kScanFamilyCount = 16u;

inline constexpr std::uint32_t kPinAnimGraph = 0xE501DB1Eu;  // CBaseAnimGraph (anim_graph)

inline constexpr std::uint32_t kPinBuff = 0x56F635FCu;  // CDOTA_Buff (buff_base)

inline constexpr std::uint32_t kPinBaseCombat = 0x7B5B6EB1u;  // C_BaseCombatCharacter (base_combat)

inline constexpr std::uint32_t kPinBaseEntity = 0x8C86DFE9u;  // C_BaseEntity (base_entity)

inline constexpr std::uint32_t kPinBaseModel = 0x557D5A10u;  // C_BaseModelEntity (base_model)

inline constexpr std::uint32_t kPinBaseAbility = 0xF7DB6732u;  // C_DOTABaseAbility (base_ability)

inline constexpr std::uint32_t kPinGamerules = 0xBE43CF6Au;  // C_DOTAGamerules (gamerules)

inline constexpr std::uint32_t kPinBaseNPC = 0x8A00FC1Eu;  // C_DOTA_BaseNPC (basenpc)

inline constexpr std::uint32_t kPinNextBot = 0x08DA2916u;  // C_NextBotCombatCharacter (nextbot)

inline constexpr std::uint32_t kPinCount = 9u;

}  // namespace dota::scan
