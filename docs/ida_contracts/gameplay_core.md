# Gameplay core contracts - abilities, items, buffs, damage, cast/order, cooldowns, talents/facets

Build pinned: Dota 2 client/server 6989, SourceRevision 11264029, VersionDate Nov 20 2026 (game/dota/steam.inf). Image base 0x180000000.

Status tags: VERIFIED = observed directly in this build (addresses/bytes/fields shown), INFERRED = reasoned from verified data plus SDK sources, UNRESOLVED = not established in this pass.

## 0. Method and its limits (read before trusting addresses)

VERIFIED procedure that produced the tables below:

1. IDA Pro 9.5 (G:\ida\ida9) loaded a byte-identical copy of game/dota/bin/win64/server.dll (G:\ida\server_nodebug.dll, 90,155,672 bytes) with autoanalysis disabled (-A -a -S probe), then a Python probe parsed the statically linked schema class records out of the image and wrote them to a log.
2. The only modification to the copy is zeroing the PE IMAGE_DIRECTORY_ENTRY_DEBUG entry (DataDirectory[6], file offset 0x200, VA 0x440f150, size 0x54). Without that the headless loader blocks on the 'server.pdb not found - browse?' prompt and never reaches analysis. Code/data bytes, RVAs and schema records are untouched.
3. Class records are static data, not runtime-built: each record is a SchemaClassInfoData_t in .data/.rdata referenced by one qword from the registration table, so they can be dumped offline without attaching to the game.

What this pass did not establish, and why: full autoanalysis of this 90 MB module kills the headless worker in this environment (worker dies between ~190 s and ~760 s CPU; with the stock plugin set it dies reproducibly, and with extra plugins removed it reached 760 s CPU / 4.7 GB but was still unfinished). Consequently:

- Vtable RVAs and virtual-slot semantics for CDOTABaseAbility, CDOTA_Item, CDOTA_Buff are UNRESOLVED here (client-side vtable RVAs from the 2026-11-19 dumper artifacts are quoted separately as prior artifact, not re-verified).
- Cast/order/damage functions are UNRESOLVED; only string leads are recorded (section 7).
- No execute_python MCP round-trip could be completed against the big module (the worker blocks inside analysis), so this pass used IDA batch scripts; every address below is still an IDA address from this build.

No SDK/dumper/codegen files were modified.

## 1. Server-side class naming differs from client-side (contract)

VERIFIED by exact-string search in server.dll:

| Concept | server.dll class (this build) | client.dll class (dumper artifact 2026-11-19) |
|---|---|---|
| ability base | CDOTABaseAbility (no C_ prefix) | C_DOTABaseAbility |
| item | CDOTA_Item | C_DOTA_Item |
| modifier instance | CDOTA_Buff | CDOTA_Buff (same name) |
| modifier container | CDOTA_ModifierManager (NetworkVar m_ModifierManager) | not dumped as an entity |
| NPC base | CDOTA_BaseNPC, CDOTA_BaseNPC_Hero | C_DOTA_BaseNPC, etc. |

Consequences for dumper/codegen (INFERRED, high confidence):

- The server schema class name and the client schema class name are different strings for the same gameplay concept. A table keyed only on C_DOTABaseAbility silently misses 100% of server fields. Codegen must carry a per-module name mapping (server:CDOTABaseAbility vs client:C_DOTABaseAbility).
- CDOTA_Buff is shared by name, but its offset set is not guaranteed identical across modules; treat layouts per module.

## 2. Static schema class record layout (VERIFIED, this build)

Parsing an occurrence of the class-name string at address N:

| Field | Offset from N | Type | Observed |
|---|---|---|---|
| class name | +0x00 | const char* | points at N |
| module name | +0x08 | const char* | NULL in server.dll |
| duplicate name | +0x10 | const char* | NULL in server.dll (non-NULL in the modern client layout) |
| size of class | +0x18 | int32 | 1408 for CDOTABaseAbility |
| field count | +0x1C | int16 | 55 |
| alignment | +0x20 | uint8 | 0xFF = unknown |
| base class count | +0x21 | uint8 | 1 / 2 / 0 |
| multiple-inheritance depth | +0x22 | int16 | -1 |
| single-inheritance depth | +0x24 | int16 | -1 |
| field array | +0x28 | SchemaClassFieldData_t* | 0x184c75ba0 |
| base array | +0x30 | SchemaBaseClassInfoData_t* | 0x184c767c0 |
| field metadata overrides | +0x38 | ptr | 0 |
| static metadata | +0x40 | ptr | 0 |
| type scope | +0x48 | ptr | 0 |

Field entry (0x20 bytes): +0x00 name ptr, +0x08 CSchemaType*, +0x10 int32 absolute offset in class, +0x14 int16 metadata count, +0x18 metadata ptr.
Base entry (0x10 bytes): +0x00 int32 offset of base inside derived, +0x08 SchemaClassInfoData_t* of base.

Important correction vs the client-side assumptions in schema_abi.md: in server.dll the record is not self-linked - qword[N-0x8] is 0, so a m_pSelf == &record test rejects every class. Detect by size/field_count plausibility instead (section 9).

Bitfields are emitted as fields with offset == 0 and metadata carrying bit position/width (e.g. six m_bIsAura-family bits in CDOTA_Buff). A consumer must not treat offset == 0 as 'first byte'.

## 3. CDOTABaseAbility (server.dll)

Record VA 0x184c7dd38; size 1408; 55 fields; base count 1 (base at offset 0, class record 0x184a8bbf0 - base name UNRESOLVED); field array 0x184c75ba0.

| off | field | semantic |
|---|---|---|
| 0x4a0 | m_iAbilityIndex | slot index on owner |
| 0x4a4 | m_nStolenActivity | |
| 0x4a8 | m_bChanneling | channelling flag |
| 0x4a9 | m_bRedirected | |
| 0x4aa | m_bRefCountsModifiers | |
| 0x4ac | m_iModifierRefCount | |
| 0x4b0 | m_bWantsToNeutralCast | |
| 0x4b4 | m_hNeutralCastTarget | CHandle |
| 0x4b8 | m_bServerOnlyAbility | |
| 0x4b9 | m_bOnlyTransmitToCaster | network visibility |
| 0x4ba | m_bGrantedAbilityChargesFromScepter | scepter-granted charges |
| 0x4bb | m_bGrantedAbilityChargesFromShard | shard-granted charges |
| 0x4bc | m_bIsDefaultHeroAbility | |
| 0x4bd | m_bConsiderOvershootInGetCastRange | |
| 0x4c0 | m_flExtendChannelTime | |
| 0x4c4 | m_bDisableSharedCooldown | |
| 0x4c5 | m_bHidden | hidden ability |
| 0x4c6 | m_bActivated | toggle/activated state |
| 0x4c8 | m_nAbilityBarType | ability bar classification |
| 0x4cc | m_iDirtyButtons | UI dirty bits |
| 0x4d0 | m_iLevel | learned level (0 = not learned) |
| 0x4d4 | m_bToggleState | toggle on/off |
| 0x4d5 | m_bInAbilityPhase | cast point phase |
| 0x4d8 | m_flAbilityMuteDuration | |
| 0x4dc | m_fCooldown | absolute game time when ready (host subtracts game_time) |
| 0x4e0 | m_flCooldownLength | total cooldown length |
| 0x4e4 | m_iManaCost | int |
| 0x4e8 | m_bAutoCastState | |
| 0x4e9 | m_bAltCastState | |
| 0x4ec | m_flChannelStartTime | game time |
| 0x4f0 | m_flCastStartTime | game time |
| 0x4f4 | m_bInIndefiniteCooldown | |
| 0x4f5 | m_bFrozenCooldown | |
| 0x4f8 | m_nFrozenCooldownStack | |
| 0x4fc | m_flOverrideCastPoint | cast point override (0 => use DB/special) |
| 0x500 | m_bStolen | |
| 0x501 | m_bReplicated | |
| 0x502 | m_bStealable | |
| 0x503 | m_bTransferred | |
| 0x504 | m_nAbilityCurrentCharges | current charges |
| 0x508 | m_fAbilityChargeRestoreTimeRemaining | seconds to next charge |
| 0x50c | m_bUpgradeRecommended | |
| 0x510 | m_nMaxLevelOverride | talent/facet level rules |
| 0x514 | m_nRequiredLevelOverride | talent/facet level rules |
| 0x518 | m_nLevelsBetweenUpgradesOverride | talent/facet level rules |
| 0x520 | m_nHeroFacetKey (8 bytes) | facet identity (HeroFacetKey_t) |
| 0x528 | m_flTotalExtendedChannelTime | |
| 0x52c | m_bGrantedByFacet | ability granted by facet |
| 0x52d | m_bReflection | |
| 0x530 | m_pReflectionSourceAbility | CHandle |
| 0x534 | m_hHiddenAbilityForDisplay | CHandle |
| 0x538 | m_bUpgradedWithTome | |
| 0x53c | m_hReflectionCause | CHandle |
| 0x568 | m_nBackedByEconItemIndex | cosmetic backing |
| 0x579 | m_bAltCastOrdered | |

Stability of the cooldown/charge block: m_fCooldown, m_flCooldownLength, m_iManaCost, m_nAbilityCurrentCharges, m_fAbilityChargeRestoreTimeRemaining form one contiguous run (0x4dc..0x508) whose ordering has been stable; treat ordering as the contract, absolute values as per-build.

## 4. CDOTA_Item (server.dll)

Record VA 0x184c8da48; size 1632; 64 fields; base count 1 (base 0x184c8da20 at offset 0, the CDOTABaseAbility family); field array 0x184c8d1b0.

| off | field |
|---|---|
| 0x580 | m_iState |
| 0x584 | m_CastAnimation |
| 0x588 | m_bCombinable |
| 0x589 | m_bPermanent |
| 0x58a | m_bStackable |
| 0x58c | m_iStackableMax |
| 0x590 | m_bRecipe |
| 0x591 | m_bRecipeConsumesCharges |
| 0x594 | m_iSharability |
| 0x598 | m_bDroppable |
| 0x599 | m_bPurchasable |
| 0x59a | m_bSellable |
| 0x59b | m_bInitiallySellable |
| 0x59c | m_bForceUnsellable |
| 0x59d | m_bRequiresCharges |
| 0x59e | m_bKillable |
| 0x59f | m_bGloballyCombinable |
| 0x5a0 | m_bDisassemblable |
| 0x5a1 | m_bNeverDisassemble |
| 0x5a2 | m_bIsTempestDoubleClonable |
| 0x5a3 | m_bIsNeutralActiveDrop |
| 0x5a4 | m_bIsNeutralPassiveDrop |
| 0x5a8 | m_nNeutralDropTeam |
| 0x5ac | m_bAlertable |
| 0x5b0 | m_iInitialCharges |
| 0x5b4 | m_bCastOnPickup |
| 0x5b5 | m_bOnlyPlayerHeroPickup |
| 0x5b6 | m_bCreepHeroPickup |
| 0x5b7 | m_bCanBeUsedOutOfInventory |
| 0x5b8 | m_bItemEnabled |
| 0x5bc | m_flEnableTime (game time) |
| 0x5c0 | m_flReclaimTime |
| 0x5c4 | m_bCanBeConsumed |
| 0x5c5 | m_bCanPutIntoSatchel |
| 0x5c6 | m_bDisableStacking |
| 0x5c7 | m_bDisplayOwnership |
| 0x5c8 | m_bShowOnMinimap |
| 0x5cc | m_flMinimapIconSize |
| 0x5d0 | m_bShowDroppedItemTooltip |
| 0x5d1 | m_bIsUpgradeable |
| 0x5d4 | m_nUpgradeProgress |
| 0x5d8 | m_nUpgradeGoal |
| 0x5e0 | m_vecPreGameTransferPlayerIDs (24 bytes) |
| 0x5f8 | m_bStackWithOtherOwners |
| 0x5f9 | m_bTemporarilyUncombinable |
| 0x5fa | m_bHasCommentedOnEquip |
| 0x5fc | m_iDeclarationFlags |
| 0x600 | m_bCreatedByDisassemble |
| 0x601 | m_bHasMixedOwnership |
| 0x602 | m_bIsClonedItemProxy |
| 0x603 | m_bNeutralItemRequestDrop |
| 0x604 | m_flPurchaseTime |
| 0x608 | m_flAssembledTime |
| 0x60c | m_iCurrentCharges |
| 0x610 | m_iValuelessCharges |
| 0x614 | m_iSecondaryCharges |
| 0x618 | m_bCombineLocked |
| 0x619 | m_bMarkForSell |
| 0x61c | m_hContainer (CHandle) |
| 0x620 | m_iPlayerOwnerID |
| 0x624 | m_nImbuedAbility |
| 0x628 | m_bPurchasedWhileDead |
| 0x62c | m_nPurchasedPrice |
| 0x630 | m_nCombineVersion |

Contract notes (VERIFIED by field absence, INFERRED semantics):

- There is no m_iMaxCharges on the server item class. Max charges must come from the item's AbilityCharges special / VPK data; m_iInitialCharges is only the spawn value. The client artifact does contain m_iMaxCharges - do not assume the client field exists on server.
- m_iCurrentCharges (0x60c) and m_iSecondaryCharges (0x614) are distinct; Item_GetSecondaryCharges must read 0x614 and never reuse 0x60c.

## 5. CDOTA_Buff (server.dll) - modifier instance

Record VA 0x184bc0a58; size 6904; 39 fields; 2 bases (records 0x184cb8230 at 0 and 0x184cb82a0 at 0x10); field array 0x184bc6660.

| off | field |
|---|---|
| 0x28 | m_name (CUtlSymbolLarge, 8 bytes) |
| 0x38 | m_iszModifierAura |
| 0x48 | m_iSerialNumber |
| 0x4c | m_iStringIndex |
| 0x50 | m_iIndex |
| 0x54 | m_flCreationTime |
| 0x58 | m_iCreationFrame |
| 0x5c | m_flLastAppliedTime |
| 0x60 | m_flDuration |
| 0x64 | m_flDieTime (absolute game time) |
| 0x68 | m_flEffectiveness |
| 0x6c | m_hCaster |
| 0x70 | m_nApplierHeroID |
| 0x74 | m_hAbility |
| 0x78 | m_hParent |
| 0x7c | m_hDuplicationSource |
| 0x80 | m_nApplierAbilityID |
| 0x84 | m_hAuraOwner |
| 0x88 | m_iStackCount |
| 0x8c | m_iAuraSearchTeam |
| 0x8e | m_iAuraSearchType |
| 0x90 | m_iAuraSearchFlags |
| 0x94 | m_flAuraRadius |
| 0x98 | m_iTeam |
| 0x9c | m_iAttributes |
| 0xa0 | m_iPaddingToMakeSchemaHappy2 |
| bit group @0 | m_bIsAura, m_bIsAuraActiveOnDeath, m_bMarkedForDeletion, m_bAuraIsHeal, m_bProvidedByAura, m_bCurrentlyInAuraRange |
| 0xa3 | m_bPurgedDestroy |
| 0xa4 | m_flPreviousTick |
| 0xa8 | m_flThinkInterval |
| 0xac | m_flThinkTimeAccumulator |
| 0xb0 | m_iParticles (CUtlVector, 24 bytes) |
| 0xc8 | m_hAuraUnits (CUtlVector<CHandle>, 24 bytes) |
| 0x1af0 | m_hScriptScope |

Contracts:

- Remaining duration = m_flDieTime - game_time; m_flDuration is the applied duration (status-resistance-scaled at apply time, INFERRED).
- A modifier is not an entity: no health/position; identity is m_name (symbol) plus m_iIndex and m_iSerialNumber.
- Aura state is split between m_iszModifierAura, m_hAuraOwner, the m_iAura* search params and the bit group; m_hAuraUnits is the cached membership list.

CDOTA_ModifierManager record VA 0x184bc6e88; size 928; 7 fields; no bases:
0x28 m_bCompactBuffListPending, 0x38a m_nHasTruesightForTeam, 0x38c m_nHasTruesightForTeamValid, 0x38e m_nProvidesFOWPositionForTeam, 0x390 m_nProvidesFOWPositionForTeamValid, 0x394 m_iBuffIndex, 0x398 m_iLockRefCount.

## 6. CDOTA_BaseNPC / CDOTA_BaseNPC_Hero (server.dll) - context fields the API needs

CDOTA_BaseNPC: record 0x184cbc088, size 6696, 276 fields, base 0x184cbb8f0 at 0.
Selected: 0xa58 m_bPledgedOfrenda, 0xa5c m_iUnitType, 0xa78 m_iStartingMaxHealth, 0xa88 m_flMana, 0xa94 m_flManaThinkRegen, 0xa98 m_flBaseMaxHealth, 0xa9c m_flHealthThinkRegen, 0xcbc m_flHealthRegen, 0xd74 m_flPhysicalArmorValue, 0x1038 m_vecAbilities (network vector of ability handles).

CDOTA_BaseNPC_Hero: record 0x184cc1e98, size 8368, 86 fields: 0x1ac0 m_flStrength, 0x1ac4 m_flAgility, 0x1ac8 m_flIntellect, 0x1acc m_flStrengthTotal, 0x1ad0 m_flAgilityTotal, 0x1ad4 m_flIntellectTotal, 0x1adc m_iPrimaryAttribute, 0x1ae8/0x1aec/0x1af0 per-attribute gains.

Key negative result (VERIFIED): m_iHealth and m_iMaxHealth do not appear in CDOTA_BaseNPC's 276 fields; current/max health live in the inherited base chain (CBaseEntity / network-var bases), which this pass did not resolve by name. Codegen must not synthesize health from the NPC class table.

## 7. Cast / order / damage / talents / facets - what is and is not established

VERIFIED leads (string VAs in this build):

- CDOTABaseAbility_BotScript::GetCooldown, ::GetCooldownTimeRemaining, ::GetCurrentCharges, ::GetSecondaryCharges, ::GetCastPoint, ::GetCastRange, ::GetBehavior, ::IsFullyCastable, ::GetManaCost, ::GetEstimatedDamageToTarget, ::IsInAbilityPhase, ::GetChannelTime - the script-facing API surface. These are strings only; binding entries are not qword-referenced (Lua bindings store RVAs/hashes), so function addresses remain UNRESOLVED in this pass.
- CDOTABaseAbility::UpdateOnRemove, CDOTA_Item_JumpBoots::OnSpellStart, DOTA_Item.BlinkDagger.Activate etc. - per-ability Lua/OnSpellStart names exist and are stable-ish entry names.
- ApplyDamage @ 0x183d3b8f0, 0x183d3b90d; DamageFilter @ 0x183022ee3, 0x183cd6083, 0x183cd60d5, 0x183e0b584; TakeDamage @ 0x182ff37c6, 0x182ff60ab, 0x183024e14, 0x18302b6a8, 0x18302b6bf; OrderType @ 0x183d1ab2b, 0x183f65e50; CastAbility @ 0x183f0dd58; OnSpellStart @ 0x18317aa78, 0x18317cb07, 0x18346495e, 0x18399449f, 0x1839b30d4.

UNRESOLVED (must be closed before acting on the game):

1. CDOTABaseAbility vtable RVA and slot map (cast entry, GetCooldown, GetCastPoint, CanBeUsed, OnSpellStart dispatch). Client artifact claims ability vtable RVA 0x4A7DBC8 with 366 slots, item 0x4A7E750 / 407, buff 0x4924C70 / 111 - prior artifact, not re-verified on this build.
2. Order pipeline entry (server-side order execution / CPlayerOrder) - only the OrderType string lead.
3. Damage application and damage-type/armor pipeline function, plus modifier-driven damage hooks.
4. Talent application path. INFERRED: talents are ordinary abilities (special_bonus_*) whose effects are modifier/field writes; there is no talent-only schema class in the tables above. Facet identity is m_nHeroFacetKey (0x520) plus m_bGrantedByFacet (0x52c) and the three level overrides (0x510/0x514/0x518); facet effect application is UNRESOLVED.

## 8. What the dumper / codegen should expose (derived from the verified tables)

1. Static schema dump path (new, cheap, patch-safe): scan each module for SchemaClassInfoData_t records (section 2) instead of only walking SchemaSystem_001 at runtime. Output per module: class name -> size, field_count, align, bases[], fields[name, offset, type, bits]. This yields every offset in sections 3-6 without attaching to the game.
2. Per-module class identity: emit module, server_class and client_class for each gameplay concept; never key on one name.
3. Bitfield records: emit name, group_offset, bit_offset, bit_width from metadata; forbid using offset for them.
4. Base-chain resolution: emit base records (offset, base class pointer) and resolve names; without it health/max_health/team look missing (section 6).
5. Semantic bundle for abilities, generated as one struct with asserts:
   - cooldown: m_fCooldown absolute time, m_flCooldownLength, m_bInIndefiniteCooldown, m_bFrozenCooldown
   - charges: m_nAbilityCurrentCharges, m_fAbilityChargeRestoreTimeRemaining; max charges from VPK AbilityCharges, not schema
   - cast: m_flCastStartTime, m_flChannelStartTime, m_bInAbilityPhase, m_flOverrideCastPoint (0 => fall back to DB cast point; host currently returns 0)
   - level/talent/facet: m_iLevel, m_nMaxLevelOverride, m_nRequiredLevelOverride, m_nLevelsBetweenUpgradesOverride, m_nHeroFacetKey, m_bGrantedByFacet
   - item: m_iCurrentCharges, m_iSecondaryCharges, m_iInitialCharges, m_bItemEnabled, m_flEnableTime, m_bCombineLocked
   - buff: m_name, m_flDuration, m_flDieTime, m_iStackCount, m_hCaster/m_hAbility/m_hParent, aura fields
6. Offset assertions at build time: hardcode field names and expected order, resolve offsets at runtime from the static dump, fail loudly if a name disappears or two fields collide.

## 9. Patch-stability probes (run every engine update)

| # | Probe | Accept | Reject / escalate |
|---|---|---|---|
| P1 | Scan class-name strings CDOTABaseAbility, CDOTA_Item, CDOTA_Buff, CDOTA_ModifierManager in server.dll | all four found | any missing => naming changed; do not guess |
| P2 | Candidate SchemaClassInfoData_t with qword[N-8] possibly 0, size@+0x18 in [8, 200000], field_count@+0x1C in [0, 4000] | exactly one candidate per class | multiple => layout shift; log all |
| P3 | Layout marker name2@+0x10 | NULL in server.dll (this build) | non-NULL => client-style layout or new variant |
| P4 | Anchors: CDOTABaseAbility.m_fCooldown=0x4dc, m_flCooldownLength=0x4e0, m_nAbilityCurrentCharges=0x504, m_fAbilityChargeRestoreTimeRemaining=0x508; CDOTA_Item.m_iCurrentCharges=0x60c, m_iSecondaryCharges=0x614; CDOTA_Buff.m_name=0x28, m_flDieTime=0x64 | all match | any move => rebuild tables; host ABI reads are stale |
| P5 | Sizes: CDOTABaseAbility 1408/55 fields; CDOTA_Item 1632/64; CDOTA_Buff 6904/39 | within +-1 field and +-64 bytes | larger drift => re-dump before running |
| P6 | Absence: no m_iMaxCharges on server CDOTA_Item; no m_iHealth in CDOTA_BaseNPC | absent | appearing => semantics changed; investigate before use |
| P7 | Bit group CDOTA_Buff: six bit entries with offset==0 | count stays 6 | changed => aura semantics changed |
| P8 | Client artifact cross-check: C_DOTABaseAbility and C_DOTA_Item exist with C_ prefix and differing offsets | both found | missing => client naming changed |

Mechanics: load the module with autoanalysis disabled (or parse the raw PE) and read the class record; all checks are O(bytes) and take under two minutes. Nothing here should be committed as a hardcoded RVA.

## 10. Open gaps handed to the next pass

1. Close UNRESOLVED items in section 7 (vtable, order, damage) - needs working full autoanalysis of server.dll, or targeted function analysis by RVA once vtable RVAs are derived from RTTI/COL with the correct 64-bit COL layout.
2. Resolve base-class chain names (record pointers 0x184a8bbf0, 0x184cb8230, 0x184cb82a0, 0x184cbb8f0) to pin where health, team and origin live.
3. Map CDOTA_ModifierManager buffers (m_iBuffIndex, m_iLockRefCount, size 928) to the runtime list stride used by Modifier_GetName.
4. Confirm cooldown semantics at runtime: m_fCooldown as absolute game time vs remaining (host assumes absolute).
5. Confirm whether m_flOverrideCastPoint == 0 means 'use DB cast point' for every ability family; the host currently surfaces 0.

## 11. Evidence index (this pass)

- C:\Users\user\AppData\Local\Temp\opencode\diag2_out.txt - class records, field tables, candidate strings, RTTI string hits.
- C:\Users\user\AppData\Local\Temp\opencode\func_out.txt - BotScript/API string leads and damage/order string VAs.
- C:\Users\user\AppData\Local\Temp\opencode\probe_batch_out.txt - first pass (layout detection).
- G:\ida\server_nodebug.dll - byte-identical copy of server.dll with PE debug-dir zeroed; IDA database G:\ida\srv7.dll.*.
- Client-side cross-reference: third_party/internal-sdk/client/structs/C_DOTABaseAbility.hpp, C_DOTA_Item.hpp, CDOTA_Buff.hpp (dumper output 2026-11-19, includes vtable RVA and signatures).