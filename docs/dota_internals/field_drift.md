# Schema field drift: live dump vs committed `schema_fields.gen.hpp`

Status: **analysis of two pinned artifacts only.** No live run was performed to produce
this document; every number is reproducible from the files in §1.

| Evidence | Source |
|---|---|
| Live dump | `G:\live-fenv\fenv-ir.json` (226,284,826 bytes, mtime 2026-11-22 04:54),
  `meta.mode="live"`, format v1 |
| Committed field registry | `sdk/include/dota/generated/schema_fields.gen.hpp` — 14,067 `FieldId` names |
| Live-generated registry (cross-check) | `G:\live-fenv\out\schema_fields.gen.hpp` — 14,007 names, emitted from the same live dump by `fenv-codegen --emit schema` |
| Static dump manifest | `G:\proj\projects\f3ntyn1l\source2-dump\schema-dump\dota2\sdk\<module>\_offsets.hpp`, dump timestamp `2026-11-19T06:58:58`, 44,632 rows / 9,225 classes / 17,377 distinct names |

The static dump path is outside this worktree and was read only. Its per-module
`_offsets.hpp` files are the only available artifact pairing a field with a module **and**
class, so they are the attribution source for names the live dump no longer contains.

## 1. Definitions

- **Live-only name**: a distinct `fields[].name` in the live dump with no matching `FieldId`
  name in the committed header.
- **Committed-only name**: a committed `FieldId` name with no matching live `fields[].name`.
  The comparison is name-level: the committed header carries no module or class column.
- **Row**: one `(module, class, name)` record; a name can occur in several classes/modules.
- **Shared class**: a `(module, class)` pair present in both the live dump and the static
  `_offsets.hpp` census (static directory name normalised to `<dir>.dll`).
- Feature/source labels in §3.2 are **INFERRED** from module and class-name tokens. Module
  attribution in §4 is the static file that declares the field; the *live* module is
  **INFERRED**, because the field has no live row.

## 2. Headline counts and reconciliation with the briefing

The brief cited **780** live-only and **798** committed-only names. Those exact figures
**could not be reproduced** from the current artifacts; the baseline/definition behind them
is **[UNVERIFIED]**. Measured splits:

| Definition | Live-only | Committed-only |
|---|---:|---:|
| Distinct names (name-level, §1) | **3,093** | **631** |
| Rows (`module, class, name`) | **4,825** | **1,057** |
| Codegen registry (`out/schema_fields.gen.hpp`) vs committed | 576 | 636 |

The drift direction matches the brief, but the raw live-only count is ~4x larger. Comparing
the generated registries narrows it to 576 / 636 because `--emit schema` drops rows it cannot
render; that is a codegen filter, not an engine-schema statement.

The two directions have different shapes:

- Of 4,825 live-only rows, 4,804 belong to classes that still exist in the static dump. This direction is real field-level drift (additions/renames) in pre-existing classes.
- Of 1,057 committed-only rows, only 2 fall in a class that exists live. This direction is a class-census gap first, field removal second (§4).

## 3. Direction A — names present live, absent from the committed registry

3,093 distinct names / 4,825 rows.

### 3.1 Exact module buckets (live `module` column)

A name that occurs in several modules is counted once per module-set. The partition is
exact; it is not a classification.

| Module set | Distinct names |
|---|---:|
| `server.dll` | 982 |
| `client.dll` + `server.dll` | 611 |
| `particles.dll` | 423 |
| `client.dll` | 363 |
| `animationsystem.dll` | 185 |
| `scenesystem.dll` | 125 |
| `steamaudio.dll` | 81 |
| `materialsystem2.dll` | 78 |
| `soundsystem.dll` | 70 |
| `rendersystemdx11.dll` | 43 |
| `pulse_system.dll` | 41 |
| `worldrenderer.dll` | 32 |
| `engine2.dll` | 23 |
| `schemasystem.dll` | 22 |
| `animationsystem.dll` + `scenesystem.dll` | 2 |
| `animationsystem.dll` + `rendersystemdx11.dll` | 1 |
| `animationsystem.dll` + `engine2.dll` | 1 |
| `animationsystem.dll` + `server.dll` | 1 |
| `client.dll` + `steamaudio.dll` | 1 |
| `client.dll` + `pulse_system.dll` | 1 |
| `client.dll` + `particles.dll` + `server.dll` | 1 |
| `materialsystem2.dll` + `server.dll` | 1 |
| `particles.dll` + `steamaudio.dll` | 1 |
| `rendersystemdx11.dll` + `worldrenderer.dll` | 1 |
| `resourcesystem.dll` | 1 |
| `scenesystem.dll` + `worldrenderer.dll` | 1 |
| `vphysics2.dll` | 1 |

Total: 3,093 names; 623 of them span more than one module.

### 3.2 Probable source buckets (non-exclusive; **INFERRED**)

| Bucket | Distinct names | Rows | Basis |
|---|---:|---:|---|
| Dota gameplay (`CDOTA*` / `C_DOTA*` classes) | 940 | 1,747 | class-name convention; server+client gameplay classes |
| Tool/model modules (particles, animation, scene, material, sound, SteamAudio, render, world) | 1,048 | 1,528 | module path; asset/render/model tooling |
| Pulse (`pulse_system.dll`, `CPulse*`, `CTestPulseIO`) | 70 | 77 | graph/cell classes and pulse module |
| vphysics/VP (physics, collision, ragdoll, hitbox tokens) | 38 | 48 | includes `C_RagdollProp`, `CCollisionProperty`, particle hitbox fields |
| Behavior (`CDOTABehavior*`, server) | 31 | 60 | NPC behavior timers/move targets |
| RT/visibility (`CVoxelVisibility`, `VoxelVisBlockOffset_t`, light-probe precompute) | 12 | 12 | voxel-visibility/light-probe data; no ray-tracing module or RTX fields live |

The tool/model and Dota buckets overlap with the module table; they answer "which kind of
subsystem", not "which DLL", and are not a partition.

Top live-only `(module, class)` pairs by distinct names:

| # | Module | Class | Distinct names |
|---:|---|---|---:|
| 1 | `server.dll` | `CDOTAGameRules` | 111 |
| 2 | `server.dll` | `CDOTA_PlayerResource` | 104 |
| 3 | `client.dll` | `C_DOTAGamerules` | 66 |
| 4 | `server.dll` | `CDOTA_TeamCommander` | 50 |
| 5 | `server.dll` | `DOTAAbilityDefinition_t` | 49 |
| 6 | `server.dll` | `CIngameEvent_Base` | 32 |
| 7 | `server.dll` | `CDOTA_BaseNPC_Hero` | 29 |
| 8 | `client.dll` | `CLightInfoBase` | 27 |
| 9 | `client.dll` | `C_IngameEvent_Base` | 25 |
| 10 | `particles.dll` | `CBaseRendererSource2` | 25 |
| 11 | `client.dll` | `CDOTAOverworldDefinition` | 24 |
| 12 | `server.dll` | `CDOTA_DataNonSpectator` | 22 |
| 13 | `client.dll` | `C_DOTA_DataNonSpectator` | 22 |
| 14 | `client.dll` | `DataTeamPlayer_t` | 22 |
| 15 | `server.dll` | `DataTeamPlayer_t` | 22 |
| 16 | `schemasystem.dll` | `CSchemaSystemInternalRegistration` | 22 |
| 17 | `server.dll` | `CDOTA_AttackRecord` | 22 |
| 18 | `server.dll` | `CTestPulseIO` | 22 |
| 19 | `client.dll` | `CSurvivorsGameModeDefinition` | 19 |
| 20 | `client.dll` | `C_DOTA_BaseNPC` | 18 |
| 21 | `particles.dll` | `CParticleVisibilityInputs` | 18 |
| 22 | `server.dll` | `CDOTA_BaseNPC` | 17 |
| 23 | `server.dll` | `CDOTA_Bot` | 17 |
| 24 | `server.dll` | `CSceneEntity` | 16 |
| 25 | `particles.dll` | `TextureControls_t` | 16 |

Representative names per non-gameplay bucket:

**pulse**

- `CPulseCell_LerpCameraSettings.m_Start` (`client.dll`)
- `CPulseCell_LerpCameraSettings.m_End` (`client.dll`)
- `CPulseCell_LerpCameraSettings::CursorState_t.m_OverlaidStart` (`client.dll`)
- `CPulseCell_LerpCameraSettings::CursorState_t.m_OverlaidEnd` (`client.dll`)
- `CPulseCell_PlaySequence.m_PulseAnimEvents` (`client.dll`)
- `CPulseCell_PlaySequence.m_OnFinished` (`client.dll`)

**behavior**

- `CDOTABehaviorAbilityChannel.m_timer` (`server.dll`)
- `CDOTABehaviorIdle.m_IdleRareAnimationTime` (`server.dll`)
- `CDOTABehaviorAbilityPhase.m_abilityTimer` (`server.dll`)
- `CDOTABehaviorAbilityPhase.m_backSwingTimer` (`server.dll`)
- `CDOTABehaviorAttackPhase.m_attackTimer` (`server.dll`)
- `CDOTABehaviorChase.m_MoveTo` (`server.dll`)

**vphysics/VP**

- `CCollisionProperty.m_collisionAttribute` (`client.dll`)
- `CRagdollProp.m_CPropDataComponent` (`server.dll`)
- `C_ClientRagdoll.m_flScaleEnd` (`client.dll`)
- `C_ClientRagdoll.m_flScaleTimeEnd` (`client.dll`)
- `C_RagdollProp.m_ragEnabled` (`client.dll`)
- `C_RagdollProp.m_ragPos` (`client.dll`)

**RT/visibility**

- `VoxelVisBlockOffset_t.m_nOffset` (`worldrenderer.dll`)
- `VoxelVisBlockOffset_t.m_nElementCount` (`worldrenderer.dll`)
- `CVoxelVisibility.m_nBaseClusterCount` (`worldrenderer.dll`)
- `CVoxelVisibility.m_nPVSBytesPerCluster` (`worldrenderer.dll`)
- `CVoxelVisibility.m_nSkyVisibilityCluster` (`worldrenderer.dll`)
- `CVoxelVisibility.m_nSunVisibilityCluster` (`worldrenderer.dll`)

Largest concrete blocks behind the counts:

- Server gameplay: `CDOTAGameRules` 111 names, `CDOTA_PlayerResource` 104,
  `CDOTA_TeamCommander` 50, `DOTAAbilityDefinition_t` 49, `CIngameEvent_Base` 32,
  `CDOTA_BaseNPC_Hero` 29, `CDOTA_AttackRecord` 22, `DataTeamPlayer_t` 22,
  `CDOTA_Bot` 17, `CDOTA_BaseNPC` 17, `CLogicNPCCounter` 16.
- Client gameplay: `C_DOTAGamerules` 66, `C_IngameEvent_Base` 25,
  `CDOTAOverworldDefinition` 24, `C_DOTA_DataNonSpectator` 22, `DataTeamPlayer_t` 22,
  `CSurvivorsGameModeDefinition` 19, `C_DOTA_BaseNPC` 18, `C_DOTAPlayerController` 15.
- Particle/engine: `CBaseRendererSource2` 25, `CParticleVisibilityInputs` 18,
  `TextureControls_t` 16, `C_OP_RenderModels` 15, `C_OP_RenderOmni2Light` 15,
  `ParticlePreviewState_t` 15.
- Scene/animation/audio: `WorldNode_t` 16, `CSosSoundEventGroupSchema` 16,
  `PostProcessing*Parameters_t` 15 each, `CSndBeatPattern` 15, `CAnimDesc` 14,
  `AggregateMeshInfo_t` 13, `SceneObject_t` 13, `BakedLightingInfo_t` 12.

## 4. Direction B — committed names absent from the live dump

631 distinct names / 1,057 static-dump rows.

### 4.1 Module attribution (static dump; live module **INFERRED**)

| Static module | Rows | Distinct names |
|---|---:|---:|
| `client.dll` (static; live module **INFERRED**) | 1,056 | 856 |
| `server.dll` (static; live module **INFERRED**) | 1 | 1 |

Every committed-only name resolves to a static class; none is unattributed. The list is
client-dominated because the committed header was deduplicated by name and client/server
mirrors share most names; the server copy surfaces only once.

### 4.2 Class-census gap behind the list

| Module | Static classes | Live classes | Delta |
|---|---:|---:|---:|
| `animationsystem.dll` | 47 | 47 | +0 |
| `client.dll` | 4,464 | 3,731 | -733 |
| `engine2.dll` | 27 | 27 | +0 |
| `host.dll` | 1 | 1 | +0 |
| `materialsystem2.dll` | 15 | 15 | +0 |
| `networksystem.dll` | 1 | 1 | +0 |
| `particles.dll` | 407 | 407 | +0 |
| `pulse_system.dll` | 15 | 20 | +5 |
| `rendersystemdx11.dll` | 8 | 8 | +0 |
| `resourcesystem.dll` | 1 | 1 | +0 |
| `scenesystem.dll` | 25 | 26 | +1 |
| `schemasystem.dll` | 1 | 1 | +0 |
| `server.dll` | 4,152 | 4,172 | +20 |
| `soundsystem.dll` | 32 | 32 | +0 |
| `steamaudio.dll` | 19 | 19 | +0 |
| `vphysics2.dll` | 2 | 2 | +0 |
| `worldrenderer.dll` | 8 | 8 | +0 |

`client.dll` loses **733 classes** (83.6% of the static census), while
`server.dll` keeps its classes (4,152 -> 4,172; +20 net, 21 new, 1 gone). Across the 17
modules with schema fields, 751 static classes are absent live and
44 live classes are new. The committed-only rows live almost
entirely in those missing classes: only 2 rows belong to a class that still exists live.

**INFERRED:** most of this list is not "the engine deleted fields". It is a live class-census
gap concentrated in `client.dll`, dominated by editor/tool/model, animation-graph,
particle-input, audio/VMix and fog/sky classes. Two explanations fit: (a) the live
SchemaSystem walk under-covers the client class hash, or (b) the 11-19 static dump includes
client class registrations the 11-22 live client does not. This analysis does not distinguish
them. The next measurable check is a per-class-name diff of `client.dll` plus the walker's
skip counters, not a field-level patch assumption.

### 4.3 Top static classes and type widths

| # | Static module | Class | Names |
|---:|---|---|---:|
| 1 | `client.dll` | `CParticleFloatInput` | 41 |
| 2 | `client.dll` | `CNewParticleEffect` | 28 |
| 3 | `client.dll` | `CVMixSteamAudioDirectProcessorDesc` | 25 |
| 4 | `client.dll` | `fogparams_t` | 24 |
| 5 | `client.dll` | `CMotionMatchingUpdateNode` | 23 |
| 6 | `client.dll` | `CFootLockUpdateNode` | 20 |
| 7 | `client.dll` | `CNavPathCost` | 20 |
| 8 | `client.dll` | `CParticleVecInput` | 20 |
| 9 | `client.dll` | `CVoiceContainerVsndRadioButton` | 17 |
| 10 | `client.dll` | `CVoiceContainerVsndTrigger` | 17 |
| 11 | `client.dll` | `CPulseGraphDef` | 16 |
| 12 | `client.dll` | `CTargetWarpUpdateNode` | 14 |
| 13 | `client.dll` | `CBlend2DUpdateNode` | 13 |
| 14 | `client.dll` | `CFollowPathUpdateNode` | 12 |
| 15 | `client.dll` | `COrientationWarpUpdateNode` | 12 |
| 16 | `client.dll` | `CBlendUpdateNode` | 11 |
| 17 | `client.dll` | `CModelConfigElement_AttachedModel` | 11 |
| 18 | `client.dll` | `CMoverUpdateNode` | 11 |
| 19 | `client.dll` | `CNmFootIKTask` | 10 |
| 20 | `client.dll` | `CNmParticleEvent` | 10 |
| 21 | `client.dll` | `CRagdollComponentUpdater` | 10 |
| 22 | `client.dll` | `CChoiceUpdateNode` | 9 |
| 23 | `client.dll` | `CFootAdjustmentUpdateNode` | 9 |
| 24 | `client.dll` | `CTargetSelectorUpdateNode` | 9 |
| 25 | `client.dll` | `CVMixSteamAudioHRTFProcessorDesc` | 9 |

Width distribution (static type comment): 4b=392, 1b=182, 24b=121, 8b=81, 2b=70, 16b=40, 136b=32, 12b=25, 64b=22, 32b=20.

The top classes are engine-side tooling: particle float/vector inputs, VMix/SteamAudio
processor descriptions, fog/sky parameters, nav path costs and animation-graph update nodes
(`CMotionMatchingUpdateNode`, `CFootLockUpdateNode`, `CTargetWarpUpdateNode`,
`COrientationWarpUpdateNode`, `CBlend2DUpdateNode`, ...).

## 5. What this means for the dumper and codegen

1. **Do not feed Direction B to codegen as "deleted fields" yet.** The rows are dominated
   by classes the live census never produced; emitting deprecations from this list would
   encode a dump-coverage bug as an engine change.
2. **Direction A is usable drift.** 3,072 of 3,093 live-only names are in shared classes.
   Server gameplay (`CDOTAGameRules`, `CDOTA_PlayerResource`, `CDOTA_TeamCommander`,
   `DOTAAbilityDefinition_t`) and client HUD/overworld definitions are the largest blocks.
3. **Pulse/behavior/VP/RT are small, separable slices.** They are safe to review
   independently; none requires a new module-level integration to explain the field diff.
4. **Tool/model modules are the largest non-gameplay block.** Treat them as asset-pipeline
   schema, not gameplay surface, when prioritizing SDK regeneration.

## 6. Reproduce

```python
import json, re
live = json.load(open(r'G:\live-fenv\fenv-ir.json', 'rb'))
hdr = open(r'sdk/include/dota/generated/schema_fields.gen.hpp', encoding='utf-8').read()
start = hdr.find('enum class FieldId')
body = hdr[start:hdr.find('\n};', start)]
committed = set(re.findall(r'^\s*([A-Za-z_]\w*)\s*=\s*0x[0-9A-Fa-f]{8}u,', body, re.M))
names = {f['name'] for f in live['fields']}
print('live-only', len(names - committed), 'committed-only', len(committed - names))
```

Class/module attribution for Direction B comes from
`sdk/<module>/_offsets.hpp` (`namespace <Class> { constexpr uint32_t <field> = ...; }`).

## 7. Limitations / UNVERIFIED

- The briefing's **780 / 798** figures are **[UNVERIFIED]**. The current artifacts produce
  3,093 / 631 distinct names (4,825 / 1,057 rows); a different dump or header baseline was
  likely used. The figures here are the reproducible ones.
- The static dump is outside this worktree and dated 2026-11-19; the live dump is dated
  2026-11-22. A field absent live may be removed, renamed, or not walked. §4.2 shows the
  class-census gap is dominant but does not prove which of (a)/(b) is responsible.
- Feature labels are **INFERRED** token classifiers, not engine semantics; counts overlap
  and are not a partition.
- No live re-run or injection was performed while writing this document.

## Appendix A — committed-only names (full list, grouped by static class)

Format: `<static module>::<Class>: name, name, ...`. Module is the static dump's module;
the live module is **INFERRED**. All names are absent from the live dump by name.

```text
client.dll::CActionComponentUpdater: m_actions
client.dll::CAddUpdateNode: m_bApplyChannelsSeparately, m_bApplyScale, m_bApplyToFootMotion, m_bUseModelSpace, m_footMotionTiming
client.dll::CAimCameraUpdateNode: m_hParameterCameraClearanceDistance, m_hParameterCameraOnly, m_hParameterOrientation, m_hParameterPelvisOffset, m_hParameterPosition, m_hParameterWeaponDepenetrationDelta, m_hParameterWeaponDepenetrationDistance, m_opFixedSettings
client.dll::CAimConstraint: m_nUpType, m_qAimOffset
client.dll::CAimMatrixUpdateNode: m_bLockWhenWaning, m_bResetChild, m_opFixedSettings, m_paramIndex
client.dll::CAnimComponentUpdater: m_networkMode
client.dll::CAnimGraphDebugReplay: m_animGraphFileName, m_frameCount, m_frameList, m_startIndex, m_writeIndex
client.dll::CAnimGraphModelBinding: m_pSharedData
client.dll::CAnimGraphNetworkSettings: m_bNetworkingEnabled
client.dll::CAnimGraphSettingsManager: m_settingsGroups
client.dll::CAnimInputDamping: m_fFallingSpeedScale, m_fSpeedScale, m_speedFunction
client.dll::CAnimParameterBase: m_bIsReferenced, m_bNetworkingRequested, m_componentName, m_group
client.dll::CAnimParameterManagerUpdater: m_autoResetMap, m_autoResetParams, m_idToIndexMap, m_indexToHandle, m_nameToIndexMap, m_parameters
client.dll::CAnimReplayFrame: m_inputDataBlocks, m_instanceData, m_localToWorldTransform, m_startingLocalToWorldTransform, m_timeStamp
client.dll::CAnimScriptComponentUpdater: m_hScript
client.dll::CAnimScriptManager: m_scriptInfo
client.dll::CAnimSkeleton: m_boneNames, m_feet, m_localSpaceTransforms, m_lodBoneCounts, m_modelSpaceTransforms, m_morphNames, m_parents
client.dll::CAnimStateMachineUpdater: m_startStateIndex, m_states, m_transitions
client.dll::CAnimTagBase: m_bIsReferenced, m_group, m_tagID
client.dll::CAnimUpdateNodeBase: m_networkMode, m_nodePath
client.dll::CAnimUpdateSharedData: m_components, m_nodeIndexMap, m_nodes, m_pParamListUpdater, m_pStaticPoseCache, m_pTagManagerUpdater, m_rootNodePath, m_scriptManager
client.dll::CAnimationGraphInstance: m_bTagDispatchDirty
client.dll::CAnimationGraphVisualizerAxis: m_flAxisSize, m_xWsTransform
client.dll::CAnimationGraphVisualizerLine: m_vWsPositionEnd, m_vWsPositionStart
client.dll::CAnimationGraphVisualizerPie: m_vWsCenter, m_vWsEnd, m_vWsStart
client.dll::CAnimationGraphVisualizerPrimitiveBase: m_OwningAnimNodePaths, m_nOwningAnimNodePathCount
client.dll::CAnimationGraphVisualizerSphere: m_vWsPosition
client.dll::CAnimationGraphVisualizerText: m_Text, m_vWsPosition
client.dll::CAudioAnimTag: m_bPlayOnClient, m_bPlayOnServer, m_bStopWhenGraphEnds, m_bStopWhenTagEnds, m_clipName
client.dll::CBaseConstraint: m_slaves, m_targets, m_vUpVector
client.dll::CBinaryUpdateNode: m_bResetChild1, m_bResetChild2, m_flTimingBlend, m_pChild1, m_pChild2, m_timingBehavior
client.dll::CBlend2DUpdateNode: m_bAnimEventsAndTagsOnMostWeightedOnly, m_bLockBlendOnReset, m_bLockWhenWaning, m_blendSourceX, m_blendSourceY, m_damping, m_eBlendMode, m_items, m_nodeItemIndices, m_paramSpans, m_paramX, m_paramY, m_playbackSpeed
client.dll::CBlendUpdateNode: m_bIsAngle, m_bLockBlendOnReset, m_bLockWhenWaning, m_bSyncCycles, m_blendKeyType, m_blendValueSource, m_damping, m_eLinearRootMotionBlendMode, m_paramIndex, m_sortedOrder, m_targetValues
client.dll::CBodyGroupAnimTag: m_bodyGroupSettings
client.dll::CBoneConstraintDotToMorph: m_flRemap, m_sBoneName, m_sMorphChannelName, m_sTargetBoneName
client.dll::CBoneConstraintPoseSpaceBone: m_inputList
client.dll::CBoneConstraintPoseSpaceMorph: m_bClamp, m_inputList, m_outputMorph, m_sAttachmentName, m_sBoneName
client.dll::CBoneConstraintRbf: m_inputBones, m_outputBones
client.dll::CBoneMaskUpdateNode: m_bUseBlendScale, m_blendSpace, m_blendValueSource, m_flRootMotionBlend, m_footMotionTiming, m_hBlendParameter, m_nWeightListIndex
client.dll::CBoolAnimParameter: m_bDefaultValue
client.dll::CCPPScriptComponentUpdater: m_scriptsToRun
client.dll::CCachedPose: m_morphWeights, m_transforms
client.dll::CChoiceUpdateNode: m_bCrossFade, m_bDontResetSameSelection, m_bResetChosen, m_blendMethod, m_blendTime, m_blendTimes, m_choiceChangeMethod, m_choiceMethod, m_weights
client.dll::CClothSettingsAnimTag: m_flEaseIn, m_flEaseOut, m_flStiffness, m_nVertexSet
client.dll::CConcreteAnimParameter: m_bAutoReset, m_bGameWritable, m_bGraphWritable, m_bUseMostRecentValue, m_eNetworkSetting, m_previewButton
client.dll::CCycleControlClipUpdateNode: m_bLockWhenWaning, m_paramIndex, m_valueSource
client.dll::CCycleControlUpdateNode: m_bLockWhenWaning, m_paramIndex, m_valueSource
client.dll::CDOTA_Modifier_Sniper_Headshot: m_bLastRollSuccess
client.dll::CDampedPathAnimMotorUpdater: m_flAnticipationTime, m_flMaxSpringTension, m_flMinSpeedScale, m_flMinSpringTension, m_flSpringConstant, m_hAnticipationHeadingParam, m_hAnticipationPosParam
client.dll::CDampedValueComponentUpdater: m_items
client.dll::CDirectPlaybackUpdateNode: m_allTags, m_bFinishEarly, m_bResetOnFinish
client.dll::CDirectionalBlendUpdateNode: m_bLockBlendOnReset, m_blendValueSource, m_damping, m_hSequences, m_paramIndex, m_playbackSpeed
client.dll::CDistanceRemainingMetricEvaluator: m_bFilterFixedMinDistance, m_bFilterGoalDistance, m_bFilterGoalOvershoot, m_flMaxGoalOvershootScale, m_flStartGoalFilterDistance
client.dll::CEmitTagActionUpdater: m_bIsZeroDuration, m_nTagIndex
client.dll::CEntityInstance: m_CScriptComponent, m_iszPrivateVScripts, m_pEntity
client.dll::CEnumAnimParameter: m_defaultValue, m_enumOptions, m_vecEnumReferenced
client.dll::CExampleSchemaVData_PolymorphicBase: m_nBase
client.dll::CExampleSchemaVData_PolymorphicDerivedA: m_nDerivedA
client.dll::CExampleSchemaVData_PolymorphicDerivedB: m_nDerivedB
client.dll::CExpressionActionUpdater: m_eParamType, m_hParam, m_hScript
client.dll::CFloatAnimParameter: m_bInterpolate, m_fDefaultValue, m_fMaxValue, m_fMinValue
client.dll::CFollowAttachmentUpdateNode: m_opFixedData
client.dll::CFollowPathUpdateNode: m_bBlockNonPathMovement, m_bScaleSpeed, m_bStopFeetAtGoal, m_bTurnToFace, m_facingTarget, m_flBlendOutTime, m_flMaxAngle, m_flMinAngle, m_flSpeedScaleBlending, m_flTurnToFaceOffset, m_hParam, m_turnDamping
client.dll::CFollowTargetUpdateNode: m_hParameterOrientation, m_hParameterPosition, m_opFixedData
client.dll::CFootAdjustmentUpdateNode: m_bAnimationDriven, m_bResetChild, m_clips, m_facingTarget, m_flStepHeightMax, m_flStepHeightMaxAngle, m_flTurnTimeMax, m_flTurnTimeMin, m_hBasePoseCacheHandle
client.dll::CFootCycleMetricEvaluator: m_footIndices
client.dll::CFootFallAnimTag: m_foot
client.dll::CFootLockUpdateNode: m_bApplyFootRotationLimits, m_bApplyHipShift, m_bEnableRootHeightDamping, m_bEnableVerticalCurvedPaths, m_bModulateStepHeight, m_bResetChild, m_flBlendTime, m_flHipShiftScale, m_flMaxRootHeightOffset, m_flMinRootHeightOffset, m_flStepHeightDecreaseScale, m_flStepHeightIncreaseScale, m_flStrideCurveLimitScale, m_flStrideCurveScale, m_flTiltPlanePitchSpringStrength, m_flTiltPlaneRollSpringStrength, m_footSettings, m_hipShiftDamping, m_opFixedSettings, m_rootHeightDamping
client.dll::CFootPinningUpdateNode: m_bResetChild, m_eTimingSource, m_params, m_poseOpFixedData
client.dll::CFootPositionMetricEvaluator: m_bIgnoreSlope, m_footIndices
client.dll::CFootStepTriggerUpdateNode: m_triggers
client.dll::CFootTrajectory: m_flProgression, m_flRotationOffset
client.dll::CFootstepLandedAnimTag: m_BoneName, m_DebugAnimSourceString, m_FootstepType, m_OverrideSoundName, m_footstepJumpPhase
client.dll::CFutureVelocityMetricEvaluator: m_flStoppingDistance
client.dll::CHandshakeAnimTagBase: m_bIsDisableTag
client.dll::CHitReactUpdateNode: m_bResetChild, m_flMinDelayBetweenHits, m_hitBoneParam, m_hitDirectionParam, m_hitOffsetParam, m_hitStrengthParam, m_opFixedSettings, m_triggerParam
client.dll::CIntAnimParameter: m_defaultValue, m_maxValue, m_minValue
client.dll::CJiggleBoneUpdateNode: m_opFixedData
client.dll::CJumpHelperUpdateNode: m_bScaleSpeed, m_bTranslationAxis, m_eCorrectionMethod, m_flJumpEndCycle, m_flJumpStartCycle, m_flOriginalJumpDuration, m_flOriginalJumpMovement, m_hTargetParam
client.dll::CLODComponentUpdater: m_nServerLOD
client.dll::CLeanMatrixUpdateNode: m_blendSource, m_damping, m_frameCorners, m_horizontalAxis, m_nSequenceMaxFrame, m_paramIndex, m_poses, m_verticalAxis
client.dll::CLookAtUpdateNode: m_bLockWhenWaning, m_bResetChild, m_opFixedSettings, m_paramIndex, m_weightParamIndex
client.dll::CLookComponentUpdater: m_bNetworkLookTarget, m_hLookDirection, m_hLookDistance, m_hLookHeading, m_hLookHeadingNormalized, m_hLookHeadingVelocity, m_hLookPitch, m_hLookTargetWorldSpace
client.dll::CMaterialAttributeAnimTag: m_AttributeName, m_AttributeType
client.dll::CModelConfigElement: m_ElementName, m_NestedElements
client.dll::CModelConfigElement_AttachedModel: m_AttachmentType, m_BodygroupOnOtherModels, m_EntityClass, m_InstanceName, m_LocalAttachmentOffsetName, m_MaterialGroupOnOtherModels, m_aAngOffset, m_bCollideOutsideHierarchy, m_bCollideWithHierarchy, m_bUserSpecifiedColor, m_bUserSpecifiedMaterialGroup
client.dll::CModelConfigElement_Command: m_Args, m_Command
client.dll::CModelConfigElement_RandomPick: m_ChoiceWeights, m_Choices
client.dll::CModelConfigElement_SetBodygroup: m_GroupName, m_nChoice
client.dll::CModelConfigElement_SetBodygroupOnAttachedModels: m_GroupName, m_nChoice
client.dll::CModelConfigElement_SetMaterialGroup: m_MaterialGroupName
client.dll::CModelConfigElement_SetMaterialGroupOnAttachedModels: m_MaterialGroupName
client.dll::CModelConfigElement_UserPick: m_Choices
client.dll::CMorphConstraint: m_nSlaveChannel, m_sTargetMorph
client.dll::CMorphSetData: m_FlexControllers, m_FlexDesc, m_FlexRules, m_bundleTypes, m_morphDatas, m_pTextureAtlas
client.dll::CMotionGraph: m_nConfigCount, m_nConfigStartIndex, m_nParameterCount, m_pRootNode, m_paramSpans
client.dll::CMotionGraphUpdateNode: m_pMotionGraph
client.dll::CMotionMatchingUpdateNode: m_bEnableDistanceScaling, m_bEnableRotationCorrection, m_bGoalAssist, m_bLockClipWhenWaning, m_bSearchEveryTick, m_bSearchWhenClipEnds, m_bSearchWhenGoalChanges, m_blendCurve, m_dataSet, m_distanceScale_Damping, m_flBlendTime, m_flDistanceScale_InnerRadius, m_flDistanceScale_MaxScale, m_flDistanceScale_MinScale, m_flDistanceScale_OuterRadius, m_flGoalAssistDistance, m_flGoalAssistTolerance, m_flReselectionTimeWindow, m_flSampleRate, m_flSearchInterval, m_flSelectionThreshold, m_metrics, m_weights
client.dll::CMotionMetricEvaluator: m_means, m_nDimensionStartIndex, m_standardDeviations
client.dll::CMotionNodeBlend1D: m_blendItems, m_nParamIndex
client.dll::CMovementComponentUpdater: m_bMoveVarsDisabled, m_bNetworkFacing, m_bNetworkPath, m_facingDamping, m_flDefaultRunSpeed, m_motors, m_nDefaultMotorIndex, m_paramHandles
client.dll::CMoverUpdateNode: m_bApplyMovement, m_bApplyRotation, m_bLimitOnly, m_bOrientMovement, m_damping, m_facingTarget, m_flTurnToFaceLimit, m_flTurnToFaceOffset, m_hMoveHeadingParam, m_hMoveVecParam, m_hTurnToFaceParam
client.dll::CNavPathCost: m_bAllowBlockingViaFloorAreaCost, m_bAllowLadders, m_bCanFly, m_bCanSwim, m_bOptimizeFlySpacePathfinds, m_bStringPullFlySpacePathfinds, m_bSupportsTransitions, m_flClimbUpPenaltyCostBase, m_flClimbUpPenaltyCostScalar, m_flDropDownPenaltyCostBase, m_flDropDownPenaltyCostScalar, m_flFlyingTransitionTolerance, m_flGroundToWaterMaxHeight, m_flGroundToWaterTransitionDistance, m_flMaxClimbUp, m_flMaxDropDown, m_flStepHeight, m_flTransitionPenalty, m_flWaterToGroundMaxHeight, m_flWaterToGroundTransitionDistance
client.dll::CNewParticleEffect: m_LastMax, m_LastMin, m_RefCount, m_bAllocated, m_bAutoUpdateBBox, m_bCanFreeze, m_bDontRemove, m_bForceNoDraw, m_bFreezeTargetState, m_bFreezeTransitionActive, m_bIsAsyncCreate, m_bIsFirstFrame, m_bNeedsBBoxUpdate, m_bRemove, m_bShouldCheckFoW, m_bShouldPerformCullCheck, m_bShouldSave, m_bShouldSimulateDuringGamePaused, m_bSimulate, m_bSuppressScreenSpaceEffect, m_flFreezeTransitionOverride, m_flFreezeTransitionStart, m_pDebugName, m_pOwningParticleProperty, m_pParticles, m_pPrev, m_vSortOrigin, m_vecAggregationCenter
client.dll::CNmBodyGroupEvent: m_choiceName, m_groupName
client.dll::CNmCameraDOFEvent: m_curve
client.dll::CNmCameraFOVEvent: m_curve
client.dll::CNmClothEvent: m_effectName, m_flLengthSeconds, m_flSpeedIn, m_flSpeedOut, m_flStiffness, m_vertexSetName
client.dll::CNmContactEvent: m_attachmentOrBoneID, m_audioInfo
client.dll::CNmEntityAttributeEventBase: m_attributeName
client.dll::CNmEntityAttributeFloatEvent: m_FloatValue
client.dll::CNmEntityAttributeIntEvent: m_nIntValue
client.dll::CNmFloatCurveEvent: m_curve
client.dll::CNmFootEvent: m_phase
client.dll::CNmFootIKTask: m_bIsRunningFromDeserializedData, m_bIsTargetInWorldSpace, m_leftTarget, m_leftTargetTransform, m_nLeftEffectorBoneIdx, m_nLeftTargetBoneIdx, m_nRightEffectorBoneIdx, m_nRightTargetBoneIdx, m_rightTarget, m_rightTargetTransform
client.dll::CNmFrameSnapEvent: m_frameSnapMode
client.dll::CNmIDEvent: m_secondaryID
client.dll::CNmLegacyEvent: m_KV, m_animEventClassName
client.dll::CNmMaterialAttributeEvent: m_attributeName, m_attributeNameToken, m_w, m_x, m_y, m_z
client.dll::CNmParticleEvent: m_attachmentPoint0, m_attachmentPoint1, m_attachmentType0, m_attachmentType1, m_bAggregate, m_bDetachFromOwner, m_bStopImmediately, m_config, m_effectForConfig, m_relevance
client.dll::CNmRootMotionEvent: m_flBlendTimeSeconds
client.dll::CNmTargetWarpEvent: m_algorithm, m_rule
client.dll::CNmTransitionEvent: m_rule
client.dll::CNmTwoBoneIKTask: m_nEffectorBoneIdx, m_nEffectorTargetBoneIdx, m_targetTransform
client.dll::COrientationWarpUpdateNode: m_bEnablePreferredRotationDirection, m_damping, m_ePreferredRotationDirection, m_eRootMotionSource, m_eTargetOffsetMode, m_flMaxRootMotionScale, m_flPreferredRotationThreshold, m_flTargetOffset, m_hFallbackTargetPositionParam, m_hTargetOffsetParam, m_hTargetParam, m_hTargetPositionParam
client.dll::CPairedSequenceUpdateNode: m_sPairedSequenceRole
client.dll::CParticleAnimTag: m_attachmentCP1Name, m_attachmentCP1Type, m_attachmentType, m_bAggregate, m_bDetachFromOwner, m_bStopWhenTagEnds, m_bTagEndStopIsInstant, m_configName
client.dll::CParticleFloatInput: m_Curve, m_NamedValue, m_bAbsoluteValue, m_bHasRandomSignFlip, m_bNoiseImgPreviewLive, m_bUseBoundsCenter, m_flBiasParameter, m_flInput0, m_flLOD0, m_flLOD1, m_flLOD2, m_flLOD3, m_flLiteralValue, m_flMultFactor, m_flNoCameraFallback, m_flNoiseImgPreviewScale, m_flNoiseOffset, m_flNoiseOutputMax, m_flNoiseOutputMin, m_flNoiseTurbulenceMix, m_flNoiseTurbulenceScale, m_flNotchedOutputInside, m_flNotchedOutputOutside, m_flNotchedRangeMax, m_flNotchedRangeMin, m_flOutput0, m_flOutput1, m_flRandomMax, m_flRandomMin, m_nInputMode, m_nMapType, m_nNoiseInputVectorAttribute, m_nNoiseModifier, m_nNoiseOctaves, m_nNoiseTurbulence, m_nRandomMode, m_nRoundType, m_nScalarAttribute, m_nVectorAttribute, m_nVectorComponent, m_vecNoiseOffsetRate
client.dll::CParticleModelInput: m_NamedValue
client.dll::CParticleTransformInput: m_NamedValue, m_bFollowNamedValue, m_bSupportsDisabled, m_bUseOrientation, m_flEndCPGrowthTime, m_nControlPointRangeMax
client.dll::CParticleVecInput: m_FloatComponentX, m_FloatComponentY, m_FloatComponentZ, m_FloatInterp, m_LiteralColor, m_NamedValue, m_bFollowNamedValue, m_flInterpInput0, m_flInterpInput1, m_nDeltaControlPoint, m_nVectorAttribute, m_vCPRelativeDir, m_vCPRelativePosition, m_vCPValueScale, m_vInterpOutput0, m_vInterpOutput1, m_vLiteralValue, m_vRandomMax, m_vRandomMin, m_vVectorAttributeScale
client.dll::CPathAnimMotorUpdaterBase: m_bLockToPath
client.dll::CPathHelperUpdateNode: m_flStoppingRadius, m_flStoppingSpeedScale
client.dll::CPathMetricEvaluator: m_bExtrapolateMovement, m_flMinExtrapolationSpeed, m_pathTimeSamples
client.dll::CPlayerInputAnimMotorUpdater: m_bUseAcceleration, m_flAnticipationDistance, m_flSpringConstant, m_hAnticipationHeadingParam, m_hAnticipationPosParam, m_sampleTimes
client.dll::CPulseCell_Base: m_nEditorNodeID
client.dll::CPulseCell_BaseYieldingInflow: m_BaseFlow_OnAfterCancel, m_BaseFlow_WhileActive
client.dll::CPulseCell_BooleanSwitchState: m_WhenFalse, m_WhenTrue
client.dll::CPulseCell_CursorQueue: m_nCursorsAllowedToRunParallel
client.dll::CPulseCell_FireCursors: m_Outflows, m_bWaitForChildOutflows
client.dll::CPulseCell_Inflow_BaseEntrypoint: m_EntryChunk, m_RegisterMap
client.dll::CPulseCell_Inflow_EntOutputHandler: m_ExpectedParamType, m_SourceEntity, m_SourceOutput
client.dll::CPulseCell_Inflow_EventHandler: m_EventName
client.dll::CPulseCell_Inflow_GraphHook: m_HookName
client.dll::CPulseCell_Inflow_Method: m_Args, m_Description, m_MethodName, m_ReturnValues, m_bIsPublic
client.dll::CPulseCell_Inflow_ObservableVariableListener: m_bSelfReference, m_nBlackboardReference
client.dll::CPulseCell_Inflow_Yield: m_UnyieldResume
client.dll::CPulseCell_InlineNodeSkipSelector: m_FailOutflow, m_PassOutflow, m_bAnd, m_nFlowNodeID
client.dll::CPulseCell_IntervalTimer: m_Completed, m_OnInterval, m_bFireAtEnd, m_bFireAtStart
client.dll::CPulseCell_LimitCount: m_nLimitCount
client.dll::CPulseCell_ObservableSwitchState: m_Cases
client.dll::CPulseCell_Outflow_CycleOrdered: m_Outputs
client.dll::CPulseCell_Outflow_CycleRandom: m_Outputs
client.dll::CPulseCell_Outflow_CycleShuffled: m_Outputs
client.dll::CPulseCell_PickBestOutflowSelector: m_nCheckType
client.dll::CPulseCell_RaceCursors: m_Outflows
client.dll::CPulseCell_Step_CallExternalMethod: m_ExpectedArgs, m_MethodName, m_nAsyncCallMode, m_nBlackboardIndex
client.dll::CPulseCell_Step_PublicOutput: m_OutputIndex
client.dll::CPulseCell_Timeline: m_TimelineEvents, m_bWaitForChildOutflows
client.dll::CPulseCell_Unknown: m_UnknownKeys
client.dll::CPulseCell_WaitForCursorsWithTag: m_bTagSelfWhenComplete, m_nDesiredKillPriority
client.dll::CPulseCell_WaitForCursorsWithTagBase: m_WaitComplete, m_nCursorsAllowedToWait
client.dll::CPulseGraphDef: m_BlackboardReferences, m_CallInfos, m_Cells, m_Chunks, m_Constants, m_DomainIdentifier, m_DomainSubType, m_DomainValues, m_InvokeBindings, m_LambdaDefs, m_OutputConnections, m_ParentMapName, m_ParentXmlName, m_PublicOutputs, m_TempVarBanks, m_Vars
client.dll::CQuaternionAnimParameter: m_bInterpolate, m_defaultValue
client.dll::CRagdollAnimTag: m_profileName
client.dll::CRagdollComponentUpdater: m_bSolidCollisionAtZeroWeight, m_boneIndices, m_boneNames, m_boneToWeightIndices, m_flMaxStretch, m_flSpringFrequencyMax, m_flSpringFrequencyMin, m_followAttachmentNodePaths, m_ragdollNodePaths, m_weightLists
client.dll::CRagdollUpdateNode: m_nWeightListIndex, m_poseControlMethod
client.dll::CRemapValueComponentUpdater: m_items
client.dll::CRenderMesh: m_bEmbeddedMapMesh, m_bUseUV2ForCharting, m_constraints, m_meshDeformParams, m_pGroomData, m_skeleton
client.dll::CScriptComponent: m_scriptClassName
client.dll::CSelectorUpdateNode: m_bLockWhenWaning, m_bResetOnChange, m_bSyncCyclesOnChange, m_blendCurve, m_eTagBehavior, m_flBlendTime, m_hParameter, m_nTagIndex
client.dll::CSequenceUpdateNode: m_paramSpans
client.dll::CSequenceUpdateNodeBase: m_playbackSpeed
client.dll::CSetParameterActionUpdater: m_hParam
client.dll::CSingleFrameUpdateNode: m_actions, m_hPoseCacheHandle
client.dll::CSlopeComponentUpdater: m_hSlopeAngle, m_hSlopeAngleFront, m_hSlopeAngleSide, m_hSlopeHeading, m_hSlopeNormal, m_hSlopeNormal_WorldSpace
client.dll::CSlowDownOnSlopesUpdateNode: m_flSlowDownStrength
client.dll::CSolveIKChainUpdateNode: m_opFixedData, m_targetHandles
client.dll::CSpeedScaleUpdateNode: m_paramIndex
client.dll::CStanceOverrideUpdateNode: m_footStanceInfo, m_hParameter, m_pStanceSourceNode
client.dll::CStanceScaleUpdateNode: m_hParam
client.dll::CStateMachineComponentUpdater: m_stateMachine
client.dll::CStateMachineUpdateNode: m_bBlockWaningTags, m_bLockStateWhenWaning, m_bResetWhenActivated, m_stateData, m_stateMachine, m_transitionData
client.dll::CStaticPoseCache: m_nMorphCount, m_poses
client.dll::CStepsRemainingMetricEvaluator: m_flMinStepsRemaining, m_footIndices
client.dll::CStopAtGoalUpdateNode: m_damping, m_flMaxScale, m_flMinScale
client.dll::CSubtractUpdateNode: m_bApplyChannelsSeparately, m_bApplyToFootMotion, m_bUseModelSpace, m_footMotionTiming
client.dll::CSymbolAnimParameter: m_defaultValue
client.dll::CTargetSelectorUpdateNode: m_bEnablePhaseMatching, m_bTargetFacePositionIsWorldSpace, m_bTargetPositionIsWorldSpace, m_eAngleMode, m_flPhaseMatchingMaxRootMotionSkip, m_hDesiredMoveHeadingParameter, m_hMoveHeadingParameter, m_hTargetFacePositionParameter, m_hTargetPosition
client.dll::CTargetWarpUpdateNode: m_bOnlyWarpWhenTagIsFound, m_bTargetFacePositionIsWorldSpace, m_bTargetPositionIsWorldSpace, m_bWarpAroundCenter, m_bWarpOrientationDuringTranslation, m_eAngleMode, m_eCorrectionMethod, m_eTargetWarpTimingMethod, m_flMaxAngle, m_hDesiredMoveHeadingParameter, m_hMoveHeadingParameter, m_hTargetFacePositionParameter, m_hTargetPositionParameter, m_hTargetUpVectorParameter
client.dll::CTiltTwistConstraint: m_nSlaveAxis, m_nTargetAxis
client.dll::CTimeRemainingMetricEvaluator: m_bFilterByTimeRemaining, m_bMatchByTimeRemaining, m_flMaxTimeRemaining, m_flMinTimeRemaining
client.dll::CToggleComponentActionUpdater: m_bSetEnabled, m_componentID
client.dll::CTurnHelperUpdateNode: m_bMatchChildDuration, m_bUseManualTurnOffset, m_facingTarget, m_manualTurnOffset, m_turnDuration, m_turnStartTimeOffset
client.dll::CTwistConstraint: m_bInverse, m_qChildBindRotation, m_qParentBindRotation
client.dll::CTwoBoneIKUpdateNode: m_opFixedData
client.dll::CUnaryUpdateNode: m_pChildNode
client.dll::CVMixAutoFilterProcessorDesc: m_desc
client.dll::CVMixBaseProcessorDesc: m_bDebugBypass, m_flxfade, m_nDebugId, m_paramEnable, m_paramMix
client.dll::CVMixBoxverb2ProcessorDesc: m_desc
client.dll::CVMixBoxverbProcessorDesc: m_desc
client.dll::CVMixConvolutionProcessorDesc: m_desc, m_paramImpulseResponse
client.dll::CVMixDelayProcessorDesc: m_desc, m_paramCutoffFrequency, m_paramDelay
client.dll::CVMixDiffusorProcessorDesc: m_desc
client.dll::CVMixDualCompressorProcessorDesc: m_desc, m_outParamLevel, m_outParamReduction, m_outParamdBLevel
client.dll::CVMixDynamics3BandProcessorDesc: m_desc
client.dll::CVMixDynamicsCompressorProcessorDesc: m_desc, m_outParamLevel, m_outParamReduction, m_outParamdBLevel
client.dll::CVMixDynamicsProcessorDesc: m_desc, m_outParamLevel, m_outParamdBLevel
client.dll::CVMixEQ8ProcessorDesc: m_desc, m_paramEQScale
client.dll::CVMixEffectChainProcessorDesc: m_desc, m_paramEffectName
client.dll::CVMixEnvelopeProcessorDesc: m_desc, m_outParamLevel, m_outParamdBLevel
client.dll::CVMixFilterProcessorDesc: m_desc, m_paramCutoffFreq, m_paramQ
client.dll::CVMixFlangerProcessorDesc: m_desc, m_paramDelay, m_paramModDepth, m_paramModRate
client.dll::CVMixFreeverbProcessorDesc: m_desc
client.dll::CVMixModDelayProcessorDesc: m_desc, m_paramCutoffFrequency, m_paramDelay, m_paramModDepth, m_paramModRate
client.dll::CVMixOscProcessorDesc: m_desc, m_paramFrequency, m_paramPhase
client.dll::CVMixPannerProcessorDesc: m_desc, m_paramPan
client.dll::CVMixPitchShiftProcessorDesc: m_desc, m_paramPitchScale
client.dll::CVMixPlateReverbProcessorDesc: m_desc
client.dll::CVMixPresetDSPProcessorDesc: m_desc, m_paramEffectName
client.dll::CVMixShaperProcessorDesc: m_desc, m_paramDrive
client.dll::CVMixSteamAudioDirectProcessorDesc: m_paramAheadX, m_paramAheadY, m_paramAheadZ, m_paramApplyAirAbsorption, m_paramApplyDirectivity, m_paramApplyDistanceAttenuation, m_paramApplyOcclusion, m_paramApplyTransmission, m_paramBand, m_paramDipolePower, m_paramDipoleWeight, m_paramOcclusion, m_paramPositionX, m_paramPositionY, m_paramPositionZ, m_paramRightX, m_paramRightY, m_paramRightZ, m_paramTransmission, m_paramTransmissionHigh, m_paramTransmissionLow, m_paramTransmissionMid, m_paramUpX, m_paramUpY, m_paramUpZ
client.dll::CVMixSteamAudioHRTFProcessorDesc: m_paramDelayLeft, m_paramDelayRight, m_paramDirectMixLevel, m_paramInterpolation, m_paramPerspectiveCorrection, m_paramPositionX, m_paramPositionY, m_paramPositionZ, m_paramRelativePosition
client.dll::CVMixSteamAudioHybridReverbProcessorDesc: m_paramBand, m_paramReverbTime, m_paramReverbTimeHigh, m_paramReverbTimeLow, m_paramReverbTimeMid
client.dll::CVMixSteamAudioPathingProcessorDesc: m_paramArrayPathingCoefficients, m_paramArrayPathingEQ, m_paramBand, m_paramPathingMixLevel, m_paramPositionX, m_paramPositionY, m_paramPositionZ
client.dll::CVMixStereoDelayProcessorDesc: m_paramDelayLeft, m_paramDelayRight
client.dll::CVMixSubgraphSwitchProcessorDesc: m_desc, m_paramEffectName, m_paramSelectionIndex
client.dll::CVMixUtilityProcessorDesc: m_desc
client.dll::CVMixVocoderProcessorDesc: m_desc, m_paramBandwidth
client.dll::CVectorAnimParameter: m_bInterpolate, m_defaultValue, m_vectorType
client.dll::CVirtualAnimParameter: m_eParamType, m_expressionString
client.dll::CVoiceContainerAmpedDecayingSineWave: m_flGainAmount
client.dll::CVoiceContainerAnalysisBase: m_curve
client.dll::CVoiceContainerBase: m_bIsValidForPlayback, m_bRegisteredVMix, m_nResourceName, m_pEnvelopeAnalyzer, m_vSound
client.dll::CVoiceContainerBlender: m_firstSound, m_flBlendFactor, m_secondSound
client.dll::CVoiceContainerEnum: m_flCrossfadeTime, m_iSelection, m_soundsToPlay
client.dll::CVoiceContainerEnvelopeAnalyzer: m_fAnalysisWindowMs, m_mode
client.dll::CVoiceContainerGranulator: m_bDoubleBufferSourceAudio, m_bShouldWraparound, m_flGrainCrossfadeAmount, m_flGrainLength, m_flMaxSourceLength, m_flPlaybackJitter, m_flStartJitter, m_sourceAudio
client.dll::CVoiceContainerLoopTrigger: m_bCrossFade, m_flRetriggerTimeMax, m_flRetriggerTimeMin, m_sound
client.dll::CVoiceContainerLoopTriggerWithRandomPanner: m_randomPannerControls
client.dll::CVoiceContainerLoopXFade: m_bEqualPow, m_bPlayHead, m_bPlayTail, m_flLoopEnd, m_flLoopStart, m_sound
client.dll::CVoiceContainerMultiBlender: m_flBlendFactor, m_flCrossover, m_soundsToPlay
client.dll::CVoiceContainerParameterBlender: m_bEnableDistanceBlend, m_bEnableOcclusionBlend, m_curve1, m_curve2, m_curve3, m_curve4, m_firstSound, m_secondSound
client.dll::CVoiceContainerRandomSampler: m_flAmplitudeJitter, m_flTimeJitter, m_grainResources, m_nNumDelayVariations
client.dll::CVoiceContainerRealtimeFMSineWave: m_flCarrierFrequency, m_flModulatorAmount, m_flModulatorFrequency
client.dll::CVoiceContainerReference: m_sound
client.dll::CVoiceContainerSelector: m_fProbabilityWeights, m_mode, m_soundsToPlay
client.dll::CVoiceContainerSet: m_soundsToPlay
client.dll::CVoiceContainerShapedNoise: m_bUseCurveForAmplitude, m_bUseCurveForFrequency, m_bUseCurveForResonance, m_flGainInDecibels, m_flResonance, m_frequencySweep, m_gainSweep, m_resonanceSweep
client.dll::CVoiceContainerStaticAdditiveSynth: m_tones
client.dll::CVoiceContainerSwitch: m_soundsToPlay
client.dll::CVoiceContainerTapePlayer: m_bShouldWraparound, m_flTapeSpeedAttackTime, m_flTapeSpeedReleaseTime, m_sourceAudio
client.dll::CVoiceContainerVsndRadioButton: m_namespace, m_slot1, m_slot10, m_slot11, m_slot12, m_slot13, m_slot14, m_slot15, m_slot16, m_slot2, m_slot3, m_slot4, m_slot5, m_slot6, m_slot7, m_slot8, m_slot9
client.dll::CVoiceContainerVsndTrigger: m_namespace, m_slot1, m_slot10, m_slot11, m_slot12, m_slot13, m_slot14, m_slot15, m_slot16, m_slot2, m_slot3, m_slot4, m_slot5, m_slot6, m_slot7, m_slot8, m_slot9
client.dll::CWarpSectionAnimTag: m_bWarpOrientation, m_bWarpPosition
client.dll::CWayPointHelperUpdateNode: m_bOnlyGoals, m_bPreventOvershoot, m_bPreventUndershoot, m_flEndCycle, m_flStartCycle
client.dll::audioparams_t: localBits, localSound, soundEventHash, soundscapeEntityListIndex, soundscapeIndex
client.dll::fogparams_t: HDRColorScale, blend, blendtobackground, colorPrimary, colorPrimaryLerpTo, colorSecondary, colorSecondaryLerpTo, dirPrimary, enable, end, endLerpTo, exponent, farz, lerptime, locallightscale, m_bPadding, m_bPadding2, maxdensity, maxdensityLerpTo, scattering, skyboxFogFactor, skyboxFogFactorLerpTo, start, startLerpTo
client.dll::locksound_t: flwaitSound, sLockedSound, sUnlockedSound
client.dll::sky3dparams_t: bClip3DSkyBoxNearToWorldFar, flClip3DSkyBoxNearToWorldFarOffset, fog, m_nWorldGroupID, origin, scale
client.dll::sndopvarlatchdata_t: m_flVal, m_iszOperator, m_iszOpvar, m_iszStack
server.dll::CDOTA_Modifier_Sniper_Headshot: m_bLastRollSuccess
```

## Appendix B — live-only names (full list, grouped by live module-set)

Format: `<module set>: name, name, ...`. The module set is the live `module` column
(exact); a name in several modules appears once under its full set. `(+class)` is not
shown here — the live dump carries it per row.

```text
server.dll: anim_events, animgraph, arrCurrentQWEAbilityNames, arrOriginalQWEAbilityNames, bAddToWebRequest, bAllowProgressInEventGame, bAlwaysClaimable, bClaimableIfPrerequisitesSatisfied, bClaimableOnExpiredEvents, bClaimableUpToEventLevel, bClaimableWithoutGrant, bDoubleIncrementInNormalGames, bIsLobbyNetworked, bIsRemovable, bNeverClaimable, bRequireClaimForFutureVNDialog, bRequireInGameWinToIncrement, bRequiresPlusSubscription, bbox, conditions, current_movement_gait, current_movement_gait_set, current_movement_settings_vdata, current_stance, desired_movement_gait, desired_movement_gait_set, desired_movement_settings_vdata, desired_stance, facingServices, hImpaledTargetList, hUnitsToHit, info, m_AbilitiesPendingDelete, m_AbilityMutedCheckTimer, m_AbilityMutedTimer, m_AbsorbedDamageRollup, m_ActivitiesStarted, m_ActivityModifiersFromScript, m_ActorClipMap, m_ActorGraphMap, m_ActorMap, m_AlertTimer, m_AllAlliedBuildings, m_AllAlliedCreeps, m_AllAlliedHeroes, m_AllAlliedOther, m_AllAlliedUnits, m_AllAlliedWards, m_AllEnemyBuildings, m_AllEnemyCreeps, m_AllEnemyHeroes, m_AllEnemyOther, m_AllEnemyUnits, m_AllEnemyWards, m_AllNeutralCreeps, m_AllUnits, m_AllUnitsIncludingDead, m_AllowedLanguages, m_AnchorNameMap, m_AngerCooldownTimer, m_AngerTimer, m_AngularVelocity, m_AttackDelay, m_AttackProjectileTimer, m_AttackTimer, m_AvoidanceGrid, m_AvoidanceGridTimer, m_BadResultPositionTriggers, m_BondedEntities, m_Bonuses, m_Build, m_BuildingOrBuilt, m_Buildings, m_BuybackDelayTimer, m_CarryItemTimer, m_ChaseLimit, m_ChatThrottleTimer, m_CheckIdleTimer, m_CombatRepositionTimer, m_CourierUsageTimer, m_CoverImage, m_CurrentQueuedOrder, m_CustomOutput0, m_CustomOutput1, m_CustomOutput2, m_CustomOutput3, m_CustomOutput4, m_CustomOutput5, m_CustomOutput6, m_CustomOutput7, m_CustomOutput8, m_CustomOutput9, m_DamageLevels, m_DamageShareList, m_DestructibleHitGroupRequests, m_DirectorAbilityActivity, m_Dust, m_EmoteTimer, m_EndGameCinematicTimer, m_EnemiesNearBaseTimer, m_EnemyVisibilityGridTimer, m_EntitiesToExclude, m_ExpresserTargets, m_ExtraMeleeCreepTimes, m_ExtraRangedCreepTimes, m_ExtraSiegeCreepTimes, m_FXTimer, m_FacetBonus, m_Filter, m_FilterFlags, m_FindEffigyTimer, m_FleeAgainTimer, m_FleePersistTimer, m_Followup, m_Gem, m_GreetHeroTimer, m_GroupNames, m_HappyTimer, m_HeroDamageInfoArray, m_HeroKillTimer, m_HeroPickPhaseBitfield, m_HighFiveTimer, m_HitByHeroTime, m_ImpactedProjectiles, m_InZone1, m_InZone2, m_InZone3, m_InteralRatingsTimer, m_IntervalTimer, m_ItemModeTimeout, m_KillInfo, m_LaneFrontCreepsAmounts, m_LaneFrontTowersAmounts, m_LaneFrontUpdate, m_LaneLengths, m_LaneMigrationTimer, m_LaneNodes, m_LaneReassignTimer, m_LaneStatusTimer, m_LanguageOverrideMap, m_LastKnownEnemyLocationTimer, m_LeashTimer, m_LevelupCheckTimer, m_Line, m_Listeners, m_Loadout, m_LocalNPCObstructionsCache, m_LocatorSettingsMap, m_LogicBranchList, m_MagnettedEntities, m_ManualTimer, m_ModeThinkTimer, m_ModifiedConvars, m_MotionEnabled, m_MoveTo, m_MultipleHeroKillTimer, m_MultipleLastHitTimer, m_MusicProbabilityGank, m_MusicRestTime, m_NearbyTrees, m_NearestEntityDistance, m_NeutralItemTimer, m_NightstalkerNightTimer, m_NotifyForceReachedX, m_NotifyForceReachedY, m_NotifyForceReachedZ, m_NotifyMaxLimitReached, m_NotifyMinLimitReached, m_ObserverWard, m_OnActionStartOrLoop, m_OnAllFalse, m_OnAllTrue, m_OnAllUnitsKilled, m_OnArrivedAtDestinationNode, m_OnAsleep, m_OnAwake, m_OnAwakened, m_OnBackgroundMap, m_OnBeginFade, m_OnBeginSequence, m_OnCacheInteraction, m_OnCancelFailedSequence, m_OnCancelSequence, m_OnCanceled, m_OnCase, m_OnChangeLevel, m_OnChangedFromMax, m_OnChangedFromMin, m_OnCommentaryMidGame, m_OnCommentaryMultiplayerSpawn, m_OnCommentaryNewGame, m_OnCompletion, m_OnComponentTestFunc, m_OnCreditsDone, m_OnDamaged, m_OnDayStarted, m_OnDeath, m_OnDefault, m_OnDemoMapSpawn, m_OnDestructibleHitGroupDamageLevelChanged, m_OnDetached, m_OnDetectedBulletFire, m_OnDetectedExplosion, m_OnDireFortDestroyed, m_OnDisabled, m_OnDisengage, m_OnEnabled, m_OnEndLook, m_OnEndSequence, m_OnEngage, m_OnEnter, m_OnEqualTo, m_OnEventFired, m_OnExit, m_OnFactorAll, m_OnFactor_1, m_OnFactor_2, m_OnFactor_3, m_OnFalse, m_OnFellBelowMax, m_OnFellBelowMin, m_OnFired, m_OnFoundEntity, m_OnFullyClosed, m_OnFullyOpen, m_OnGameEnded, m_OnGameStarted, m_OnGetValue, m_OnGlovePulled, m_OnGreaterThan, m_OnGreaterThanOrEqualTo, m_OnGustEnd, m_OnGustStart, m_OnHealthLow, m_OnHitMax, m_OnHitMin, m_OnHurt, m_OnHurtPlayer, m_OnIgnite, m_OnInternalTestBool, m_OnInternalTestColor, m_OnInternalTestEntityHandle, m_OnInternalTestEntityHandleInt, m_OnInternalTestEntityName, m_OnInternalTestEntityNameString, m_OnInternalTestFloat, m_OnInternalTestFloatString, m_OnInternalTestInt, m_OnInternalTestSchemaEnum, m_OnInternalTestString, m_OnInternalTestStringStringString, m_OnInternalTestVector, m_OnInternalTestVoid, m_OnKilled, m_OnLerpFinished, m_OnLerpStarted, m_OnLerpToPositionComplete, m_OnLessThan, m_OnLessThanOrEqualTo, m_OnLoadGame, m_OnMagnetAttach, m_OnMagnetDetach, m_OnMapSpawn, m_OnMapTransition, m_OnMaxCountAll, m_OnMaxCount_1, m_OnMaxCount_2, m_OnMaxCount_3, m_OnMinCountAll, m_OnMinCount_1, m_OnMinCount_2, m_OnMinCount_3, m_OnMinPlayerDistAll, m_OnMinPlayerDist_1, m_OnMinPlayerDist_2, m_OnMinPlayerDist_3, m_OnMixed, m_OnMotionEnabled, m_OnMovementEnd, m_OnMultiNewMap, m_OnMultiNewRound, m_OnNewGame, m_OnNext, m_OnNightStarted, m_OnNodePassed, m_OnNotEqualTo, m_OnOscillate, m_OnOscillateEndArrive, m_OnOscillateEndDepart, m_OnOscillateStartArrive, m_OnOscillateStartDepart, m_OnOutOfWorld, m_OnPassThrough, m_OnPassThroughForward, m_OnPassThroughReverse, m_OnPaused, m_OnPickup, m_OnPlayerPickup, m_OnPlayerTouch, m_OnPlayerUse, m_OnPostIdleEndSequence, m_OnPulseRequirement, m_OnPushedPlayer, m_OnRadiantFortDestroyed, m_OnReachedStart, m_OnReachedValueCustom, m_OnReachedValueOne, m_OnReachedValueZero, m_OnRemove, m_OnResumed, m_OnRoseAboveMax, m_OnRoseAboveMin, m_OnRotationCompleted, m_OnRotationStarted, m_OnScriptEvent, m_OnShowMessage, m_OnSpark, m_OnSpawnGroupLoadFinished, m_OnSpawnGroupLoadStarted, m_OnSpawnGroupUnloadFinished, m_OnSpawnGroupUnloadStarted, m_OnSpawnerExhausted, m_OnStart, m_OnStartForward, m_OnStartFromOrInSegment, m_OnStartLook, m_OnStartMoving, m_OnStartReverse, m_OnStarted, m_OnStop, m_OnStopMoving, m_OnStopped, m_OnStoppedAtOrInSegment, m_OnTemplateGroupSpawned, m_OnTemplateSpawned, m_OnTimeout, m_OnTimer, m_OnTimerHigh, m_OnTimerLow, m_OnTouchedActiveWeapon, m_OnTouchedByEntity, m_OnTowerKilled, m_OnTriggerEndTouch, m_OnTriggerStartTouch, m_OnTriggerTouch, m_OnTrue, m_OnUnitKilled, m_OnUse, m_OnUser1, m_OnUser2, m_OnUser3, m_OnUser4, m_OnVREnabled, m_OnVRNotEnabled, m_OnVariantBool, m_OnVariantColor, m_OnVariantFloat, m_OnVariantInt, m_OnVariantString, m_OnVariantVector, m_OnVariantVoid, m_OutValue, m_OutgoingBonuses, m_Outposts, m_Params, m_PartsDataByHitGroup, m_PathToEntityTransform, m_PendingUnits, m_PerLevelUpBonus, m_PhysicsBodyMarkupByBoneName, m_PickupDelayTimer, m_PlasmaFieldDelay, m_PlayerDied, m_PlayerHasAmmo, m_PlayerHasNoAmmo, m_Position, m_PositionDelta, m_PositionFuzziness, m_PositionOffsetsTimer, m_ProceduralRelaySources, m_PurchaseItemTimer, m_RareIdleTimer, m_RecentHeroKillTimer, m_Recipients, m_RequestGoToSecretShopTimer, m_RequestedPlayerHealth, m_RespawnMusicTimer, m_ResponseContexts, m_RetrieveItemsFromStashTimer, m_ReturnToBaseTimer, m_RoshanPositionTriggers, m_ScepterBonus, m_SelectedGuide, m_SentryWard, m_ShardBonus, m_Smoke, m_SpawnTimer, m_StartPages, m_StaticTimer, m_StuckTimer, m_TPScroll, m_Tags, m_TargetNameMap, m_TeamBarracks, m_TeamShrines, m_TeamTowerLanes, m_TeamTowerLevels, m_TeamTowerPositions, m_TeamTowers, m_TempDayTimer, m_TempNightTimer, m_TempRiverTimer, m_TestComponent, m_ThinkTimer, m_ThinkerUnits, m_ThreatTimer, m_TimedAssistList, m_TimedDeathList, m_TimedKillList, m_TimerToActivate, m_Towers, m_TransitionTimer, m_Units, m_UpdateCurrentLaneTimer, m_UpdateDangerTimer, m_UpdateModeTimer, m_UpdateTaskTimer, m_VanishOnThreatTimer, m_VanishTimer, m_Velocity, m_WardCalculationTimer, m_WorldBodies, m_aMaterials, m_aNeutralChoicesLoaded, m_aTokens, m_abilityTimer, m_aggregateData, m_angular, m_angularSave, m_arClusterDirSum, m_arClusterParent, m_arClusterSize, m_arClusterWeight, m_arDirections, m_arNeighbors, m_arOpenness, m_arSky, m_associatedEmptyAbilities, m_attackTimer, m_bActiveNeutral, m_bAllowCombineFromGround, m_bAnimationIgnoresModelScale, m_bAttack, m_bAuraIsHeal, m_bAutoCastAttack, m_bBountyAnnounced, m_bBountyReminded, m_bBreakable, m_bCanSkipBackpackCooldown, m_bCavernCrawlActive, m_bCurrentlyInAuraRange, m_bDirectionalRangedAttack, m_bDisplayOverheadAlertOnReceived, m_bDoFinalPregameSuggestion, m_bEnableChargeDisplayOverride, m_bFakeAttack, m_bForceAttackMissSound, m_bForceVisible, m_bHasCastAnimation, m_bHasDynamicValue, m_bHasSpentWager, m_bHasSwapped, m_bIgnoreBaseArmor, m_bIgnoreObstructions, m_bImbueRequiresAOE, m_bInnate, m_bIsAffectedByAoEIncrease, m_bIsAllowedInBackpack, m_bIsAura, m_bIsAuraActiveOnDeath, m_bIsCastableWhileHidden, m_bIsCooldownPausedOutOfInventory, m_bIsGrantedByScepter, m_bIsGrantedByShard, m_bIsItem, m_bIsObsolete, m_bIsPlayerSpecificCooldown, m_bIsSpeciallyAllowedInNeutralSlot, m_bIsSpeciallyBannedFromNeutralSlot, m_bIsUsingPlusGuide, m_bItemAvailableAtCustomShop, m_bItemAvailableAtGlobalShop, m_bItemAvailableAtSecretShop, m_bItemAvailableAtSideShop, m_bItemContributesToNetWorthWhenDropped, m_bItemHasPassive, m_bItemIsPurchasable, m_bItemIsPureSupport, m_bItemIsRecipe, m_bItemIsRecipeGenerated, m_bItemIsUpgradeable, m_bItemRecipeConsumesCharges, m_bItemRequiresCustomShop, m_bItemStackable, m_bLethalAttack, m_bLoggedInElsewhere, m_bLowPriority, m_bMarkedForDeletion, m_bNeverMiss, m_bNoCooldown, m_bNoCrit, m_bNoLifesteal, m_bNotifiedPlayerLeaverStatus, m_bOnCastbar, m_bOnLearnbar, m_bPassiveNeutral, m_bPendingWagerSpend, m_bPlayerLoadedCompletely, m_bProcessProcs, m_bProvidedByAura, m_bRangedAttack, m_bRankCalibrated, m_bRestrictToMaxLevel, m_bRuneTypeEnabled, m_bSeenClearedByTeam, m_bShowGiveIndicatorOnTargetCast, m_bSkipRangeCheck, m_bSuggestEarlygame, m_bSuggestLategame, m_bSuggestNotMaingame, m_bSuggestPregame, m_bSuppressAttackSounds, m_bSuppressCleave, m_bSuppressDamageEffects, m_bSuppressDamageSounds, m_bTeamHasAbandonedPlayer, m_bTriggeredAttack, m_bUseLenientAFK, m_bUseProjectile, m_bWasHeroPickDotaPlusSuggestion, m_bWisdomShrineBelievedToBeReady, m_backSwingTimer, m_bools, m_colors, m_conceptCooldowns, m_controllers, m_dTimeLastRecieved, m_dimensions, m_doorwayPairs, m_doubleSongTimer, m_dpv, m_eChoreoEntryType, m_eChoreoOutroType, m_eChoreoState, m_eStats, m_emaMovementDirection, m_entityNameList, m_expressionData, m_fAmountAlongLane, m_fBuildingFortTimings, m_fCreepDistanceMid, m_fCreepDistanceOff, m_fCreepDistanceSafe, m_fDefendLaneDesire, m_fDefendLanePowerDesire, m_fDefendLaneUrgencyDesire, m_fExecutionTime, m_fFarmLaneDesire, m_fHeroSelectionTimes, m_fModeDesires, m_fPushLaneConvenienceDesire, m_fPushLaneDesire, m_fPushLaneRawDesire, m_flAvailableLaneGold, m_flClaimedFarm, m_flCreepDamageTaken, m_flEarnedCreepFarm, m_flExpirationTimes, m_flHeroDamageTaken, m_flIdleTime, m_flLastChatWheelAllChatAudioTime, m_flLastChatWheelAudioTime, m_flLastChatWheelTime, m_flLastItemSuggestionRequestTime, m_flPassiveResetCountdown, m_flPendingSnowballWindupEnd, m_flProbabilityElements, m_flPushingDamage, m_flRawHealing, m_flRawPlayerDamage, m_flRawPlayerDamageMatrix, m_flRawPlayerDamageReceivedPostReduction, m_flRawPlayerDamageReceivedPreReduction, m_flRawTowerDamage, m_flScaledPlayerDamage, m_flScaledTowerDamage, m_flTimeOfLastConsumablePurchase, m_flTimeOfLastDeath, m_flTimeOfLastItemPurchase, m_flTimeWithUnspentSkillPoints, m_flTotalCreepDamageTaken, m_flTotalHeroDamageTaken, m_flTotalPlayerDamageMatrix, m_flTotalTowerDamageTaken, m_flTowerDamageTaken, m_freezeCooldownTimer, m_fullUpdateCount, m_glowThinkTimer, m_hAlreadyHitList, m_hAuraUnits, m_hBountyRuneSpawners, m_hCachedNPCs, m_hCouriers, m_hDamaged, m_hDebuffTarget, m_hDisabledBots, m_hDroppedItems, m_hEnemiesSkewered, m_hEnemyCreepsInBase, m_hGlobalPetList, m_hHeroSpawnGroup, m_hHitHeroes, m_hHitTargets, m_hIllusions, m_hListManagers, m_hMinions, m_hMoveToTargets, m_hNeutralSpawners, m_hNotifySceneCompletion, m_hPendingSnowball, m_hPendingSnowballTarget, m_hPoisonedUnits, m_hProposedDefendUnits, m_hProposedPushUnits, m_hProposedRoamUnits, m_hProposedRoshanUnits, m_hProposedTeamfightUnits, m_hPushedEntities, m_hRemoveActorList, m_hRuneSpawners, m_hScenes, m_hSkeletonSummons, m_hSoulCollectionList, m_hTargetEntities, m_hTogglableWearable, m_hTombstones, m_hTouchingPlayers, m_hTrackingProjectileTrees, m_hTriggerSoundscapeList, m_hUnits, m_hVolumes, m_hWards, m_hXPRuneSpawners, m_hinge, m_hurtEntities, m_iAegisPickups, m_iAegisesSnatched, m_iAliveHeroHistory, m_iAssistsMatrix, m_iBountyGoldEarned, m_iCheesesEaten, m_iCouriersDeployed, m_iCouriersKilled, m_iCouriersPotentiallyKilled, m_iCreepDenyGoldEarned, m_iCustomTeamAssignments, m_iDisconnectionReason, m_iExperimental2GoldEarned, m_iExperimentalGoldEarned, m_iFOWTempViewerID, m_iGoldBonusEarned, m_iGoldLossPrevented, m_iManaSpent, m_iMaxHatStacks, m_iNeutralOption, m_iNumConsumablesPurchased, m_iNumItemsPurchased, m_iObserverWardsDestroyed, m_iParticles, m_iPortalsUsed, m_iRampages, m_iRangeCreepUpgradeGoldEarned, m_iRank, m_iRankUncertainty, m_iRapiersPurchased, m_iReliableGoldEarned, m_iRoshanKillsDay, m_iRoshanKillsNight, m_iScaledHealing, m_iShieldRunesGained, m_iSupportAbilityValue, m_iTeleportsUsed, m_iTimeLastSeen, m_iTotalDisconnectedTime, m_iTripleKills, m_iWisdomRunesGained, m_instances, m_integrator, m_invokedAbilities, m_iszAbilityList, m_iszBoxEntities, m_iszHeroLoopAppear, m_iszHeroLoopDisappear, m_iszPortalLoopAppear, m_iszPortalLoopDisappear, m_iszScenes, m_itemList, m_kvExtraData, m_localRotationVector, m_mLocalToTriangle, m_mTransform, m_mapBingoStatsByName, m_mapBlessingTypes, m_mapBlessings, m_mapCodexEntriesLocalized, m_mapRelationships, m_mapRequiredMaterials, m_mapSpawnedMoverTemplates, m_mapSuccessfulSmokes, m_matOtherToMain, m_minimapIconInfo, m_motor, m_movementStats, m_movementSummary, m_movementSummaryAfterTransition, m_nBehaviorScore, m_nCase, m_nCommScore, m_nDamageQueue, m_nFoWFadeStartTime, m_nHealQueue, m_nItemCount, m_nLastPauseTime, m_nLeagues, m_nLogicBranchNames, m_nLosses, m_nNumMouseClickCastOrders, m_nOtherHitgroupsToDestroyWhenFullyDestructed, m_nPausesRemaining, m_nPlayerCommandTime, m_nSmurfCategory, m_nStacksSeenByTeam, m_nUnits, m_nWins, m_offset, m_operatorNameChar, m_opvarNameChar, m_outCounter, m_pButtonStates, m_pCavernCrawlPlusShardWinnings, m_pCavernCrawlWinnings, m_pOnCommentaryStarted, m_pOnCommentaryStopped, m_pOrderRetirementHistory, m_pOutputForce, m_pOutputOnFailedSpawn, m_pOutputOnSpawned, m_packed, m_particleInfo, m_pitch, m_playerAbilityUpgradeCount, m_playerAbilityUpgradeOrder, m_playerAbilityUpgradeTimes, m_ppVecCavernCrawlMapResult, m_pszLastUsedAbility, m_pszQuestName, m_pszSubquestName, m_qAngle, m_qAnglesLS, m_qLocalOrientation, m_qSpawnOrientation, m_qTransitionOrientationCorrection, m_qTransitionOrientationCorrectionApplied, m_qTransitionSourceOrientation, m_ragdoll, m_ragdollMaxs, m_ragdollMins, m_reconnectinfos, m_repathTimer, m_rgEntities, m_rgTriggered, m_rhythmTimer, m_rtEventEndTime, m_rtEventEndTimeDev, m_rtEventExpireTime, m_rtEventExpireTimeDev, m_rtEventStartTime, m_rtEventStartTimeDev, m_ruleCooldowns, m_searchHelper, m_shakeCallback, m_sndOpvarLatchData, m_soundEvent, m_soundInfo, m_soundProfile, m_spectators, m_stackNameChar, m_strComponentImageMedium, m_strComponentImageSmall, m_strItemClass, m_strLocFieldNotes, m_strLocHeroName, m_strLocNonHeroName, m_strLocPersonaFieldNotes, m_strings, m_szMatchingRule, m_szQuestName, m_szResponseName, m_szSpawnTemplateCount, m_szSpawnTemplateParams, m_szSpawnTemplates, m_tChoreoExitWarp, m_tChoreoTargetWarp, m_taggedSounds, m_timerFinishReplay, m_times, m_traceResults, m_transform, m_transformWS, m_uchShuffleCaseMap, m_uint64s, m_userShape, m_userTransform, m_vCreatureStates, m_vCritRecords, m_vDefensiveAbilities, m_vEnemyHeroVisibilityOnCast, m_vEscapeAbilities, m_vItemDropData, m_vLastVisibilityChange, m_vOffensiveAbilities, m_vPatrolPoints, m_vSampler, m_vecAbilityDraftOrder, m_vecAbilitySkillHistory, m_vecActionIDSlots, m_vecAdditionalMinimapLayers, m_vecAllDraftHeroPickRecord, m_vecAlreadyAppliedDebuff, m_vecAnyOfRequiredItemDefs, m_vecAoEExpireTimes, m_vecAssociatedEntityCollidesOutsideHierarchy, m_vecAssociatedEntityCollidesWithHierarchy, m_vecAttachWearableItemDefs, m_vecAttackedEnemies, m_vecAttackedEntities, m_vecAutoState, m_vecAvailableRunes, m_vecAvoidLocations, m_vecBanNominatedHeroes, m_vecBanners, m_vecBoxedUnitHits, m_vecChatLog, m_vecCompareContexts, m_vecComponents, m_vecConnections, m_vecCosmeticSkinGroups, m_vecCraftableRewards, m_vecCraftingSetups, m_vecDamageTicks, m_vecDancers, m_vecDebugOverlayData, m_vecDrainedHeroes, m_vecDrainedUnits, m_vecEnemiesHit, m_vecExpectedMatchCountsPerPhase, m_vecExpirationTimes, m_vecExpiredIllusions, m_vecEyes, m_vecGemSlots, m_vecGems, m_vecHatColors, m_vecHeroDeathRecord, m_vecHeroNames, m_vecHeroPickRecord, m_vecHitHeroes, m_vecHitPlayers, m_vecHunterRankRewardLine, m_vecIllusions, m_vecItemCombinesInto, m_vecItemPurchaseHistory, m_vecItemRecipes, m_vecItemsPurchased, m_vecKilledPlayers, m_vecLeaguePhases, m_vecLeagues, m_vecLegacyHeroNames, m_vecLerpingObjects, m_vecLights, m_vecMarkedUnits, m_vecMaterialDrops, m_vecMaterials, m_vecMissedBursts, m_vecMovers, m_vecMuertaPartingShotSouls, m_vecNavObstacles, m_vecNearbyUnits, m_vecNeutralItemEquippedHistory, m_vecOperations, m_vecOptions, m_vecOverlappingLinks, m_vecParticles, m_vecPathSampleDistances, m_vecPathSampleParameters, m_vecPathSamplePositions, m_vecPendingPlayerResourceRequests, m_vecPendingTreeModelChanges, m_vecPendingTreeRemovals, m_vecPeriods, m_vecPlayerLevelUpTimes, m_vecPlayers, m_vecPredictedRanks, m_vecPrefixes, m_vecProjectileHandles, m_vecQualities, m_vecQueuedRemovals, m_vecRecastAbilities, m_vecRecastCooldownEnds, m_vecRecentDamage, m_vecRecentModifiers, m_vecRecipeComponents, m_vecRecipeTiers, m_vecRecipes, m_vecRelationships, m_vecRoles, m_vecShackledUnits, m_vecShapes, m_vecSmallRewards, m_vecSpawners, m_vecStats, m_vecSuccessfulBursts, m_vecSuffixes, m_vecSummaries, m_vecTablets, m_vecTalents, m_vecTargetEntries, m_vecTargetExits, m_vecTargetWarps, m_vecTeams, m_vecTiers, m_vecTrackedStatNames, m_vecTradeRecipes, m_vecTransitionHistory, m_vecTriggers, m_vecTurretActivationTimes, m_vecTurrets, m_vecUniqueHitList, m_vecUnitIdleStartTimes, m_vecValidStatRangesPerPhase, m_vecValues, m_vecVisionBlockers, m_vecVisionThinkers, m_vecWorldOffset, m_vectors, m_xParentedRagdollRootInEntitySpace, motorServices, motor_path, navigator, neutralSpawnBoxes, path_queries_speculative, path_query, regionBox, sImage, sItemNames, sParticle, sParticleTarget, s_current_schedule, s_goal_source_location, s_last_task_end_location, s_npc_current_movement, steps, szIconImage, tactic_interrupt_conditions, thinkerEntities, vTrees, vecOtherEntities, vecPrerequisiteActions, vecRelatedActions, vecRewards, vecScoreRewards, vec_events, waypoints
client.dll+server.dll: __m_pChainEntity, affectedEntities, ctFacing, ctSnowball, ctStunTimer, ctTimer, epicenter_radius, hAlreadyHitList, hAlreadyHitListReturning, hCasterList, hEntitiesToIgnore, hFlingHandles, hIllusion, hListOfMeepos, hStarfallList, hStunnedEntities, hTargets, hitEntities, latch_creation_delay, latch_duration, latch_range, latch_vision, m_AbilityDraftAbilities, m_AbilityDraftHeroes, m_ActivityModifier, m_ActivityModifiers, m_AdditionalTargetEntities, m_AddonInfoKeyValues, m_AnimOverlay, m_AssassinMiniGameNetData, m_AssociatedEntities, m_AssociatedEntityNames, m_AttributeList, m_AttributeManager, m_Attributes, m_BackgroundMaterialName, m_BannedHeroes, m_BotDebugDefendLane, m_BotDebugFarmLane, m_BotDebugPushLane, m_BotDebugRoam, m_BotDebugRoshan, m_BotDebugTimer, m_BounceInfo, m_BurnedTargets, m_CHitboxComponent, m_CPathQueryComponent, m_CPropDataComponent, m_CachedResults, m_Category, m_ChainTimer, m_CloudBoltTimer, m_Collision, m_CompendiumChallengeCoinReward, m_CompendiumChallengeCoinSplash, m_CompendiumChallengeCompleted, m_CompendiumChallengeEventID, m_CompendiumChallengeFailed, m_CompendiumChallengeInfo, m_CompendiumChallengePointReward, m_CompendiumChallengeProgress, m_CompendiumChallengeSequenceID, m_CompendiumCoinWager, m_CompendiumCoinWagerResults, m_CompendiumRankWagers, m_CompendiumTokenWagerItemID, m_CompendiumWagerTokenBonusPct, m_CooldownTimer, m_CourierController, m_CurrentHeroAvailable, m_CurrentTopPlayers, m_CustomGameForceSelectHero, m_CustomGameTeamMaxPlayers, m_CustomHealthLabel, m_CustomShopItems, m_CustomShopName, m_CustomVictoryMessage, m_DamageList, m_DeathList, m_EnchantTotemAttackRecords, m_EnemyVision, m_EntitiesHit, m_ExtraTimeTimer, m_FatalBondsEntities, m_FontName, m_GlacialInFlightAttackRecords, m_GlaiveInfo, m_Glow, m_GoalForQueryID, m_GuideStr, m_HawkList, m_HeroInventorySnapshotTimer, m_HeroPickMiscTimer, m_HeroStatueInscription, m_HitTargets, m_IdleRareAnimationTime, m_InFlightAttackRecords, m_InFlightProcAttackRecords, m_InFlightSilenceAttackRecords, m_InFlightWitchBladeAttackRecords, m_InitialTransform, m_Inventory, m_InvisAttackTimer, m_Item, m_LastAttackedTimer, m_LastParams, m_LocalizationStr, m_LotusTimer, m_LotusUpgradeTimer, m_MaxSwellTimer, m_ModifierKVDescriptions, m_ModifierManager, m_MoveTime, m_NetworkTransmitComponent, m_NeutralChoices, m_NeutralHitTimer, m_NeutralSpawnBoxes, m_OnAnimReachedEnd, m_OnAnimReachedStart, m_OnBreak, m_OnEndTouch, m_OnEndTouchAll, m_OnEntitySpawned, m_OnExternalChoreoGraphChanged, m_OnFail, m_OnHealthChanged, m_OnLayerCycleUpdated, m_OnNotTouching, m_OnPass, m_OnPlay, m_OnScriptFireEvent, m_OnSpawn, m_OnStartDeath, m_OnStartTouch, m_OnStartTouchAll, m_OnTakeDamage, m_OnTouching, m_OnTouchingChanged, m_OnTouchingEachEntity, m_OnTrigger, m_OverheatTimer, m_ParticleEffect, m_ParticleList, m_PathNodes_Color, m_PathNodes_Name, m_PathNodes_PinEnabled, m_PathNodes_Position, m_PathNodes_RadiusScale, m_PathNodes_TangentIn, m_PathNodes_TangentOut, m_PathTimer, m_PingConfirmationStates, m_PlayerBountyCount, m_PlayerBountyTarget, m_PlayerFog, m_PlayerQueryIDs, m_PlayerQuestRankCompleted, m_PlayerQuestRankPreviouslyCompleted, m_PositionIndex, m_PostProcessingVolumes, m_PreGameInventory, m_PreventReplicateTime, m_ProcAttackRecords, m_ProgressForQueryID, m_ProjectedTextureName, m_Providers, m_QueryIDForProgress, m_QuickBuyStr, m_RagdollPose, m_RampTimer, m_Receivers, m_RegionTriggerBoxes, m_RelativeTransforms, m_RespawnTimer, m_RevealTimer, m_SelectedHeroes, m_SequenceTransitioner, m_SerializePoseRecipeAG2Dynamic, m_SerializePoseRecipeAG2Slots, m_SharedCooldownList, m_SlowInterval, m_SlowTimer, m_SoundName, m_SpawnedEntityHandles, m_SpeechBubbles, m_SpiritDefs, m_SpiritInfos, m_StartMeditationTimer, m_Stream, m_SubChallenges, m_SwellDownTimer, m_SwellUpTimer, m_TargetEntities, m_TeamStatsUpdateTimer, m_TempViewerInfo, m_ThinkerFXBuffParticle, m_ThreatLevelInfos, m_Timer, m_Victims, m_ViewerTimer, m_aPlayerControllers, m_aPlayers, m_aShootSounds, m_aThinkFunctions, m_activeGravestones, m_alliesBuffed, m_animationController, m_arrArtifactPools, m_arrForceSubtickMoveWhen, m_arrMeleeBarracksDestroyed, m_arrTier1TowerDestroyed, m_arrTier2TowerDestroyed, m_arrTier3TowerDestroyed, m_aryBountyRuneSpawners, m_audio, m_bBanSuggestedHeroes, m_bDirtyBoneMergeBoneToRoot, m_bDirtyBoneMergeInfo, m_bDirtyHierarchy, m_bHasNeutralTier, m_bHasRedeemedNeutralTier, m_bItemQueried, m_bItemWhiteList, m_bNPCVisibleState, m_bNetworkedAnglesChanged, m_bNetworkedPositionChanged, m_bNetworkedScaleChanged, m_bSuggestedLaneJungle, m_bSuggestedLaneRoam, m_bWillBeCallingPostDataUpdate, m_bWorldTreeState, m_baseLayer, m_bodyGroupChoices, m_bodyGroupRequests, m_bvDisabledHitGroups, m_children, m_collisionAttribute, m_createdSpawnGroupHandles, m_ctFuseTimer, m_ctPullTimer, m_ctRespawn, m_ctTimer, m_currentOp, m_eAccoladeType, m_entitiesHit, m_fExtraTimeRemaining, m_fStackExpireTimes, m_fSuggestedAbilityWeights, m_flArmDamageMultiplier, m_flChestDamageMultiplier, m_flDamageByTypeReceivedPostReduction, m_flDamageByTypeReceivedPreReduction, m_flGlyphActiveEndTimes, m_flGlyphCooldowns, m_flGlyphUseCooldowns, m_flGreaterHornOfBattleCooldowns, m_flHeadDamageMultiplier, m_flLegDamageMultiplier, m_flLife, m_flMusicOperatorVals, m_flOutgoingDamageByTypePostReduction, m_flOutgoingDamageByTypePreReduction, m_flOutpostTimes, m_flPlayerBountyTimestamp, m_flPlayerDraftTimeBank, m_flPoseParameter, m_flRadarCooldowns, m_flShowcaseTime, m_flStomachDamageMultiplier, m_flSuggestedHeroesWeights, m_flSuggestedWardWeights, m_flTurnHistory, m_flValues, m_fog, m_graphControllerManager, m_hAbilities, m_hActorList, m_hAffectedEntities, m_hAllSoldiers, m_hAllyAssisters, m_hAlreadyHit, m_hAoEHits, m_hAppliers, m_hAttachEntity, m_hAttackEntities, m_hAttackingHeroes, m_hAxes, m_hBotDebugRoamTarget, m_hChilledEntities, m_hControlPointEnts, m_hDemonSummons, m_hDominatedUnits, m_hEnemies, m_hEnemiesHit, m_hEnemyAssisters, m_hEntities, m_hEntitiesAffected, m_hEntitiesHitWhileJumping, m_hEntsHit, m_hExistingUnits, m_hExplodedRocks, m_hFXIndexes, m_hFacetAbilities, m_hFrostbittenEntities, m_hHitEntities, m_hHitList, m_hHitUnits, m_hItems, m_hLinkedEntities, m_hLotusPools, m_hMyWeapons, m_hMyWearables, m_hOutputEntities, m_hPets, m_hPlayerCouriers, m_hProcessedEnemies, m_hReturnHits, m_hShardWatchPathThinkers, m_hSnowballedUnits, m_hSplitScreenPlayers, m_hSubquests, m_hTargetsHit, m_hTeamCouriers, m_hTeamForts, m_hTeamFountains, m_hTeamShops, m_hTouchingEntities, m_hTrackingProjectileHits, m_hUnitsHit, m_hUnitsInPath, m_hVisionThinkers, m_hWatchPathThinkers, m_hWatchers, m_hWebClusters, m_hWebs, m_hWisdomShrines, m_iAmmo, m_iCursor, m_iCustomGameScore, m_iGlyphCharges, m_iMusicOperatorVals, m_iMutations, m_iRadarCharges, m_iServerControlPointAssignments, m_iSuggestedAbilities, m_iSuggestedGeneralItems, m_iSuggestedHeroes, m_iSuggestedItemOptions, m_iSuggestedItemSequence, m_iSuggestedItemSequenceVariants, m_iSuggestedLaneWeights, m_iSuggestedLanes, m_iSuggestedNeutralEnhancements, m_iSuggestedNeutralTrinkets, m_iSuggestedPregameItems, m_iszControlPointNames, m_lobbyGameName, m_mPreferredCatchTransform, m_mapTargets, m_modelState, m_nARDMHeroesRemaining, m_nAgreeState, m_nAttachIndex, m_nBodyGroupChoices, m_nButtons, m_nCandyPointsReason, m_nCustomXPRequiredToReachNextLevel, m_nEnemyStartingPosition, m_nGoldToRedistribute, m_nHeal, m_nKillsPerOpposingTeamMember, m_nLatchAbsOrigin, m_nOptions, m_nSuggestedHeroes, m_nSuggestedWardIndexes, m_nTeamFeaturedPlayerID, m_nTeamVersusScreen, m_nValueCounts, m_nViewerIDs, m_netlookupFilename, m_nodeToWorld, m_onGUIDChanged, m_onSoundFinished, m_op, m_pButtonPressedCmdNumber, m_pFXIndex, m_pGraphInstanceAG2, m_pHeroesHit, m_pOutputAnimBegun, m_pOutputAnimLoopCycleOver, m_pOutputAnimOver, m_pOutputOnEntitiesSpawned, m_pReserveAmmo, m_parameterTable, m_playerIDToPawn, m_playerIDToPlayer, m_pnTextReplaceValuesCDotaQuest, m_pnTextReplaceValuesCDotaSubquestBase, m_positionNames, m_pszGameEndText, m_pszNetworkedSoundLoop, m_pszQuestText, m_pszQuestTitle, m_pszSubquestText, m_pszTextReplaceString, m_qNoiseDelta, m_quickBuyController, m_quickBuyState, m_ragAngles, m_ragEnabled, m_ragPos, m_rgDireNetWorth, m_rgDireTotalEarnedGold, m_rgDireTotalEarnedXP, m_rgRadiantNetWorth, m_rgRadiantTotalEarnedGold, m_rgRadiantTotalEarnedXP, m_rgRadiantWinChance, m_roshanSpawnInfo, m_sImage, m_sModelNameAg2Override, m_sMuzzleAttachment, m_sToolsOnlyOwnerModelName, m_sceneNode, m_shardTimer, m_skeletonInstance, m_skybox3d, m_skyboxData, m_stickyItemSlot, m_szAddOnGame, m_szAddOnMap, m_szBarrelSmokeParticle, m_szIllusionLabel, m_szLocation, m_szModel, m_szMuzzleFlashParticle, m_szParticlePrecipitationEffect, m_szParticlePrecipitationPostEffect, m_szParticlePrecipitationPuddleEffect, m_szShopString, m_szSnapshotFileName, m_szTag, m_szTeamname, m_szWorldModel, m_szWorldModelAg2Override, m_taskList, m_tierReroll, m_timer, m_topology, m_tormentorSpawnPhase, m_transitioningLayers, m_uOverworldFortune, m_uSelectedOverworldTokenRewards, m_unAccoladeData, m_vActiveRemnants, m_vDesiredWardPlacement, m_vFXIndices, m_vFirePoolLocations, m_vHitEntities, m_vHitTargets0, m_vHitTargets1, m_vHitTargets2, m_vHitTargets3, m_vHitTargets4, m_vHitTargets5, m_vHitTargets6, m_vLocations, m_vParticleList, m_vPositions, m_vPossibleWardPlacement, m_vPossibleWardRadii, m_vRecords, m_vRemnantData, m_vServerControlPoints, m_vTargetPositions, m_vTrackingDelayedRemnants, m_vZombies, m_vecARDMHeroes, m_vecAbilities, m_vecAbilityDraftStolenAbilities, m_vecAbilityUpgradeWhitelist, m_vecAffectedHeroes, m_vecAllies, m_vecAlreadyBouncedUnits, m_vecAttackRecords, m_vecAvailableHerosPerPlayerID, m_vecBigHealthBarUnits, m_vecBlacklistedHeroes, m_vecBlockers, m_vecBoxHelpersNetworked, m_vecBoxedUnits, m_vecBrodcasterData, m_vecBurningTrees, m_vecCSSClasses, m_vecChoices, m_vecChoreoAnimSlotsAG2, m_vecControlledUnits, m_vecCornerPairsNetworked, m_vecCustomShopInfo, m_vecDamageTakenByHitGroup, m_vecDamagedEntities, m_vecDataTeam, m_vecDeadHeroes, m_vecDeityBlessings, m_vecDestinationParticles, m_vecDestinationParticles_EnemyTeam, m_vecDestinations, m_vecDisabledRandomHerosByPlayerID, m_vecDrowRangerArcanaDeathTime, m_vecDrowRangerArcanaKillTime, m_vecDrowRangerArcanaTargetPlayerID, m_vecEconItems, m_vecEnemiesInWall, m_vecEnemyHeroesInFog, m_vecEnhancementChoices, m_vecEventsForDisplay, m_vecExternalGraphIds, m_vecExternalGraphs, m_vecFoWRevealedRegions, m_vecFowBlockers, m_vecFractionOfWheelSubmergedForWheelDrag, m_vecFractionOfWheelSubmergedForWheelFriction, m_vecFroglings, m_vecGlowingPlayerIDs, m_vecGlowingPlayerIDs2, m_vecHeroIDs, m_vecHeroStatueLiked, m_vecHeroes, m_vecHeroesCredited, m_vecHeroesHitCurrentRicochet, m_vecHeroesHitLastRicochet, m_vecHeroesReqd, m_vecHiddenLoadoutSlots, m_vecHitEntities, m_vecHitTargets, m_vecHitUnits, m_vecInGameHeroKillBitmask, m_vecIngameEvents, m_vecInitialHeroKillBitmask, m_vecItemPreferenceDisliked, m_vecItemPreferenceLiked, m_vecItemSlots, m_vecItemStockInfo, m_vecItems, m_vecKnownCampStacks, m_vecKnownClearCamps, m_vecLastCreditedPlayerIDs, m_vecLevels, m_vecLockedHerosByPlayerID, m_vecMiniGameKills, m_vecMiniGamePoints, m_vecNeutralItemsConsumed, m_vecNeutralItemsTierInfo, m_vecNeutralStashItems, m_vecNewBannedHeroes, m_vecNodes, m_vecOriginalItems, m_vecParriedEnemies, m_vecPathNodes, m_vecPaths, m_vecPeriodicResources, m_vecPlayerData, m_vecPlayerDraftPickOrder, m_vecPlayerEventData, m_vecPlayerSnapshots, m_vecPlayerTeamData, m_vecPreGameTransferPlayerIDs, m_vecPrivateCoachPlayerIDs, m_vecQuests, m_vecRecommendedPlaytestHeroesStorage, m_vecRenderAttributes, m_vecRequiredPlaytestHeroesStorage, m_vecReturnHitTargets, m_vecRewards, m_vecSecondarySkeletonSlotIDs, m_vecSecondarySkeletons, m_vecSelectedEnhancements, m_vecSelectedTrinkets, m_vecShards, m_vecSnares, m_vecSoldiers, m_vecSongsPlayed, m_vecSpirits, m_vecStackExpirationTimes, m_vecStackRemovalTimes, m_vecStacks, m_vecStompedHeroes, m_vecStompedHeroes_BuffCounted, m_vecSuccessfulRolls, m_vecSuppressedAnimEventTags, m_vecTargetAssignments, m_vecTimesCrafted, m_vecTormentorSpawnPhases, m_vecTrackedStats, m_vecTrackedTeleports, m_vecTreeFires, m_vecTrinketChoices, m_vecViewOffset, m_vecWheelDrag, m_vecWheelFrictionScales, m_vecWhitelistedHeroes, m_vecWorldTreeModelReplacements, m_vecZealots, m_vhAffectedEnemyHeroes, m_vhAffectedHeroes, m_xInitialPathWorldToLocal, m_xWSPrevParent, slow_steps, struckEntities, szUnitName, vecActivatedAbilities
particles.dll: VisibilityInputs, m_ActivityName, m_AggregationPos, m_CenterOffset, m_ChildRef, m_Children, m_ClothEffectName, m_CollisionGroupName, m_Constraints, m_DistanceCheck, m_EconSlotName, m_Emitters, m_ForceGenerators, m_Gradient, m_Gravity, m_HitboxSetName, m_Initializers, m_InputFalloffExp, m_InputMagnitude, m_InputRadius, m_InputStrength, m_InputValue, m_InputVec1, m_InputVec2, m_Lerp, m_LightingTransform, m_LocalCoordinateSystemSpeedMax, m_LocalCoordinateSystemSpeedMin, m_LocalSpaceTransform, m_MaterialFloatVars, m_MaterialVars, m_MaterialVecVars, m_ModelList, m_NamedValueLocals, m_Operators, m_PathParameters, m_PathParams, m_Pos, m_PreEmissionOperators, m_Renderers, m_RtEnvName, m_SpecialCharList, m_TextureControls, m_TransformEnd, m_TransformInput, m_TransformStart, m_WeightedList, m_angOffset, m_bActiveRange, m_bAnimationNonLooping, m_bClampUVs, m_bDisableChild, m_bDistributeEvenly, m_bDotCPAngles, m_bDotCameraAngles, m_bEndCap, m_bInfiniteLine, m_bOffsetInLocalSpace, m_bRadialCheck, m_bRandomizeOffsets, m_bRandomlyFlipDirection, m_bReplaceTextureWithGradient, m_bRightEye, m_bRunOnce, m_bSequenceNameIsAnimClipPath, m_bShouldDrawAttachmentNames, m_bShouldDrawAttachments, m_bShouldDrawControlPointAxes, m_bShouldDrawHitboxes, m_bodyGroupName, m_controlPointConfigurations, m_controlPointNameString, m_cubeWidth, m_cutoffRadius, m_drivers, m_entityName, m_fDrawFilter, m_fForceAmountMin, m_fGridSize, m_fHeight, m_fIsosurfaceThreshold, m_fMinimumDistance, m_fRadiusMax, m_fRadiusMin, m_fRadiusScale, m_fSizeCullScale, m_fSpinRateStopTime, m_fT, m_fallbackNames, m_flAddSelfAmount, m_flAge, m_flAlphaReferenceSoftness, m_flAlphaScaleMax, m_flAlphaScaleMin, m_flBarnNearSizeX, m_flBarnNearSizeY, m_flBarnShape, m_flBarnSoftX, m_flBarnSoftY, m_flBehindOutputRemap, m_flBounceAmount, m_flBranchDistanceScale, m_flBranchOffsetScale, m_flBranchTwist, m_flBreakDistance, m_flBreakSpeed, m_flBreakValue, m_flBrightnessCandelas, m_flBrightnessLumens, m_flBrightnessLumensPerMeter, m_flBulge, m_flCameraBias, m_flCenterXOffset, m_flCenterYOffset, m_flClusterCooldown, m_flClusterRefireTime, m_flClusterSize, m_flCohesionStrength, m_flColorMapOffsetU, m_flColorMapOffsetV, m_flComparsion1, m_flComparsion2, m_flCullTime, m_flDecalRotation, m_flDecalSize, m_flDecimalPlaces, m_flDedicatedPool, m_flDegrees, m_flDegreesMax, m_flDegreesMin, m_flDensity, m_flDepthBias, m_flDesaturation, m_flDesiredHeight, m_flDiffuseAmount, m_flDiffuseClamp, m_flDigitsAfterDecimal, m_flDistanceInputMax, m_flDistanceInputMin, m_flDistortion, m_flDotInputMax, m_flDotInputMin, m_flDragAtPlane, m_flEmitRate, m_flEndSpread, m_flExpirationTime, m_flFOVAngle, m_flFallingEdge, m_flFalloffLinearity, m_flFeatheringDepthMapFilter, m_flFeatheringFilter, m_flFeatheringMaxDist, m_flFeatheringMinDist, m_flFiftyPercentFalloff, m_flFinalTextureOffsetU, m_flFinalTextureOffsetV, m_flFinalTextureScaleU, m_flFinalTextureScaleV, m_flFinalTextureUVRotation, m_flFogAmount, m_flFogContribution, m_flFogScale, m_flFreezeTime, m_flHeadAlphaScale, m_flHitboxVelocityScale, m_flHueAdjust, m_flHybridRatio, m_flInitialRadius, m_flInitialRestingLength, m_flInitialSpeedMax, m_flInitialSpeedMin, m_flInnerAngle, m_flInnerConeAngle, m_flInput, m_flInput2, m_flInputMax, m_flInputMin, m_flInputPixelVisFade, m_flInputValue, m_flInterpolation, m_flKillDensityScale, m_flKillRadius, m_flLerp, m_flLifespanOverlap, m_flLightStyleTime, m_flLightingDirectionality, m_flLightingTessellation, m_flLightnessAdjust, m_flLiquidContentsField, m_flLocalBuoyancyScale, m_flLocalGravityScale, m_flLuminaireRadius, m_flManualModelSelection, m_flMaterialOverrideEnabled, m_flMaterialSelection, m_flMaxCount, m_flMaxDistFromEdge, m_flMaxInputValue, m_flMaxVelocity, m_flMaximumDistanceToCP, m_flMidPoint, m_flMinCount, m_flMinInputValue, m_flMinimumSpeed, m_flModify, m_flMotionVectorScaleU, m_flMotionVectorScaleV, m_flNoPixelVisibilityFallback, m_flNominalRadius, m_flNormalMapOffsetU, m_flNormalMapOffsetV, m_flNumberOfChildren, m_flNumberOfLightsToCreate, m_flOffscreenTime, m_flOffsetDecay, m_flOpStrength, m_flOuterAngle, m_flOuterConeAngle, m_flOutputRemap, m_flOverbrightFactor, m_flParentParticleScale, m_flParentRadiusScale, m_flParticleDensity, m_flParticleSimulationRate, m_flParticlesPerOrbit, m_flPitch, m_flPlacementOffset, m_flPlayerWakeRadius, m_flPostProcessStrength, m_flProxyRadius, m_flQuantizeValue, m_flRadius1, m_flRadius2, m_flRadiusEnd, m_flRadiusHeadTaper, m_flRadiusMultiplier, m_flRadiusScaleMax, m_flRadiusScaleMin, m_flRadiusStart, m_flRandomDirScale, m_flRangeBias, m_flRateScale, m_flReRandomRate, m_flReadIndex, m_flRecalcRate, m_flRecursionSplitScale, m_flRefractAmount, m_flRelativeProbabilityOfSpawn, m_flRelativeWeight, m_flRenderFilter, m_flResetRate, m_flRestingLength, m_flRisingEdge, m_flRoll, m_flRollScale, m_flRotLerp, m_flRotRate, m_flRotationRandExponent, m_flSaturationAdjust, m_flScollOffset, m_flScreenEdgeAlignmentDistance, m_flSegments, m_flSelfIllumAmount, m_flShape, m_flShellSize, m_flSimulationScale, m_flSkirt, m_flSlideAmount, m_flSourceAlphaValueToMapToOne, m_flSourceAlphaValueToMapToZero, m_flSplitRate, m_flStopSpeed, m_flSubPixelAAScale, m_flSurfaceOffset, m_flTValue, m_flTailAlphaScale, m_flTeleportDistance, m_flTemperature, m_flTextureBlend, m_flTextureRepeatsCircumference, m_flTextureRepeatsPerSegment, m_flTextureVOffset, m_flTextureVScrollRate, m_flTextureVWorldSize, m_flThickness, m_flTimeDuration, m_flTraceBloat, m_flUSpacing, m_flUVOffset, m_flUVScale, m_flVSpacing, m_flVehicleWakeRadius, m_flWindSpeed, m_flWobble, m_flWorleyJitter, m_flWorleySeed, m_flZeroPercentFalloff, m_flZoomScale, m_floatInput, m_groundType, m_iControlPoint, m_inNames, m_massControls, m_materialGroupName, m_model, m_modelInput, m_nAssociatedEmitterIndex, m_nBulgeControl, m_nCP0, m_nCPNumber, m_nCPin, m_nCollisionGroupNumber, m_nControlPointInput1, m_nControlPointInput2, m_nDecalGroupIndex, m_nDetailLevel, m_nDynamicCPCount, m_nEmitterIndex, m_nFieldOutput, m_nFireParticleOnSequenceFrame, m_nManualSnapshotIndex, m_nMassMode, m_nMidControlPointNumber, m_nModSpecificData, m_nNumChildrenToEnable, m_nParticlesToEmit, m_nPerParticleBlend, m_nPerParticleDistortion, m_nPerParticleOffsetU, m_nPerParticleOffsetV, m_nPerParticleRotation, m_nPerParticleScale, m_nPerParticleZoom, m_nSeed, m_nSequence, m_nSequenceOverride, m_nSetMethod, m_nSkin, m_nSnapShotIncrement, m_nSpinRateDegrees, m_nSpinRateMinDegrees, m_nStartControlPointNumber, m_nTextureBlendMode, m_nTextureChannels, m_nTextureType, m_nVariableField, m_nXCount, m_nXSpacing, m_nYCount, m_nYSpacing, m_nZCount, m_nZSpacing, m_names, m_outNames, m_pointList, m_previewModel, m_previewState, m_pszAttributeName, m_pszSoundName, m_pszTimeOfDayParameter, m_renderRadius, m_stencilTestID, m_stencilWriteID, m_strVariable, m_szRenderAttribute, m_transformInput, m_vColorBlend, m_vInput1, m_vInput2, m_vMidPointOffset, m_vModulationColor, m_vOffsetFromControlPoint, m_vPrevPosition, m_vStartPointOffset, m_values, m_variableReference, m_vecAccel, m_vecAnchorVector, m_vecBodyGroups, m_vecBuoyancyForce, m_vecCPs, m_vecColorLit, m_vecColorScale, m_vecColorUnlit, m_vecComparisonVelocity, m_vecConeRotationOffset, m_vecDistanceBias, m_vecFwd, m_vecGravityForce, m_vecHarmonics, m_vecHeadColorScale, m_vecHitBoxScale, m_vecInput, m_vecInput1, m_vecInput2, m_vecLightingOverride, m_vecLocalOffset, m_vecLocalRotation, m_vecMax, m_vecMin, m_vecNoiseFreq, m_vecNoiseScale, m_vecOffsetRate, m_vecOutputMax, m_vecOutputMin, m_vecPlaneDirection, m_vecPoint1, m_vecPoint2, m_vecPos, m_vecPosOffset, m_vecPreviewGravity, m_vecPreviewWind, m_vecProjectedMaterials, m_vecRotAxis, m_vecSamplePosition, m_vecStartPos, m_vecTailColorScale, m_vecTargetPosition, m_vecTestPosition, m_vecTexturesInput, m_vecTraceDirection, m_vecWaveLength, m_velocityInput
client.dll: Lighting, characterOpponent, characterPlayer, m_ActiveRingOwners, m_AmbientColor, m_AmbientScale, m_CenterOnHeroCooldownTimer, m_ClickedTime, m_CommandContext, m_ControlGroups, m_CurrentFog, m_CustomActivityModifiers, m_End, m_EnvWindShared, m_FoWColorB, m_FoWColorG, m_FoWColorR, m_FoWDarkness, m_FogEnd, m_FogStart, m_HeightFogColor, m_HeightFogValue, m_HitBox, m_HurtBox, m_Image, m_InspectorViewFogColor, m_LightDirection, m_LightScale, m_ListEntry, m_NeutralCampAlarms, m_OnFinished, m_OutputAnimOver, m_OverlaidEnd, m_OverlaidStart, m_OverrideFogColor, m_Particles, m_PetIdleTimer, m_PhysicsDelegate, m_PlayerBountyTimestamp_Obsolete, m_PulseAnimEvents, m_QueuedEvents, m_RenderList, m_RingedEntities, m_ShadowColor, m_ShadowGroundScale, m_ShadowScale, m_ShadowSecondaryColor, m_Start, m_TagTime, m_Theme, m_TimeBasedLightingEnvironments, m_VoiceBackgroundSoundTimer, m_WorldPoints, m_actionParticle, m_allAnnotations, m_anchorDeltaTransform, m_annotations, m_appearance, m_aryStarPointThresholds, m_bAlphaOverride, m_bBuildingCombinedModel, m_bClientSideOnly, m_bEnabledOnClient, m_bEndPointAttachmentAnglesDirty, m_bEndPointAttachmentPositionsDirty, m_bFadingIn, m_bForceBuildCombinedModel, m_bInReloadEvent, m_bLoadedPortraits, m_bNewDataThisFrame, m_bOverrideFogColor, m_bOverrideFogStartEnd, m_bPhysicsInitted, m_bPrevEndPointPos, m_bRecombineForMaterialsOnly, m_bResetVisibility, m_bShadowAlphaOverride, m_bStoreOldVisibility, m_bStoredVisibility, m_bSwapWillingness, m_bUpdateClientsideWearables, m_bWasFrozen, m_baseAppearance, m_boss, m_bounds, m_character, m_combinerMaterialOverrideList, m_condition, m_conditions, m_cost, m_currentAnnouncer, m_damageAmpParticle, m_damagetimer, m_dependencies, m_dustEffect, m_enemiesSnapshot, m_explosionEffect, m_fOverrideFogEnd, m_fOverrideFogStart, m_failEffect, m_flCurWeightOnClient, m_flCycles, m_flFadeStartWeight, m_flFogDensity, m_flFoglayer0ScrollU, m_flFoglayer0ScrollV, m_flFoglayer1ScrollU, m_flFoglayer1ScrollV, m_flIdleRunPoseDuration, m_flIdleRunPoseStartTime, m_flScaleEnd, m_flScaleTimeEnd, m_flWindAmount, m_fullLootTable, m_grassEffect, m_hOldWearableSkins, m_hOldWearables, m_healOnDamageParticle, m_iPrevCursor, m_illusionEffect, m_installParticle, m_iszFilteredHTMLSafeName, m_iszHTMLSafeName, m_kvActionParams, m_kvCustomData, m_kvRewardExtraData, m_lostManaPotEffect, m_lostTimerIncreaseEffect, m_luckyLootTable, m_manaPotEffect, m_mapCategoryToDifficulty, m_mapEnemyDamagedTimers, m_mapFishNameToVecIndex, m_mapNarrationDialogues, m_nAnimationTransitionAggressivePoseParameters, m_nAnimationTransitionInjuredPoseParameters, m_nAnimationTransitionPoseParameters, m_nCampsStacked, m_nDesyncOffset, m_nInterpolationLatchDirtyFlags, m_nLastCountInQueue, m_nRunesActivated, m_nSelectedUnits, m_nWardsDestroyed, m_nWardsPlaced, m_nWardsPurchased, m_nWaypoints, m_pBatchFiles, m_pPlayerIDToOnstageSlot, m_parentPhysicsBoneIndices, m_partyConditions, m_pickupsSnapshot, m_playerInfo, m_playerSnapshot, m_playingStatusParticle, m_projectileParticle, m_pszLightningSound, m_quatMuzzleFlashOrientation, m_sAbsorbParticleName, m_sArtilleryParticle, m_sAttackIndicatorParticleEffect, m_sAttackParticleEffect, m_sBackgroundImage, m_sBurningGroundBurnParticleName, m_sBurningGroundDoTParticleName, m_sBurningGroundImpactParticleName, m_sCollisionIndicatorEffect, m_sDamageNumbersEffectCriticalStrike, m_sDamageNumbersEffectEnemy, m_sDamageNumbersEffectPlayer, m_sDeathEffectParticle, m_sDemonPortalsPortalParticle, m_sDemonPortalsTelegraphParticle, m_sDirectionalHelperParticle, m_sEliteRoomChannelEffect, m_sEliteRoomDirectionalArrowEffect, m_sExplosionParticle, m_sFreezeParticle, m_sGenericStunEffect, m_sHealthBarEffect, m_sHeroImage, m_sHitImpactParticle, m_sHitStatusEffectParticle, m_sImageThumbnail, m_sImpactParticle, m_sImperiaAmbientBody, m_sImperiaAmbientWings, m_sInvulnerableParticle, m_sLevelUpEffect, m_sLevelUpKnockbackEffect, m_sMagicMissileParticle, m_sModifierParticle, m_sOnPickupOverheadEffect, m_sParticle, m_sParticleEffect, m_sParticleName, m_sPhysicalWeaknessEffect, m_sPieceModel, m_sPlayerHitEffect, m_sRadiateRaysBuffParticle, m_sRadiateRaysRayParticle, m_sRemoteMineExplosion, m_sRemoteMineParticle, m_sResurrectParticleName, m_sReviveEffect, m_sSkinNames, m_sSpawnParticle, m_sStasisTrapExplosion, m_sStasisTrapParticle, m_sStunParticle, m_sTerrainBackgroundImage, m_sTerrainForegroundImage, m_sTerrainImage, m_sVulnerableParticle, m_sWarmupEffectParticle, m_sWeaponImage, m_scepterUpgradeDefinition, m_shadowTimer, m_skyboxAngle, m_splineInfo, m_strBackgroundImage, m_strImageAlt, m_strImageMask, m_successEffect, m_szAreaName, m_szModelName, m_szParticle, m_szProxyTextureName, m_szQueuedActivityModifier, m_textureName, m_timerIncreaseEffect, m_unCandyShopID, m_unCandyTypeID, m_unRewardOptionID, m_unitorders, m_vCachedEndPointAttachmentAngle, m_vCachedEndPointAttachmentPos, m_vHeightFogColor, m_vPrevEndPointPos, m_vSkyboxTintColor, m_vecAbilitiesClientPrediction, m_vecActionDefinitions, m_vecActivityModifiers, m_vecAdditionalClientsideWearables, m_vecAdditionalEnemyEvents, m_vecAdditionalEnemySpawners, m_vecAdditionalStartingPowerUps, m_vecAnimations, m_vecAttachedParticleIndeces, m_vecAttachedParticles, m_vecAttackParticles, m_vecAttacks, m_vecAuthoredUpgradeChoices, m_vecBaseAttributes, m_vecBlockedNodes, m_vecBodyParts, m_vecBossEvents, m_vecBulletPatterns, m_vecCachedWearables, m_vecCameraDistances, m_vecCancelOptions, m_vecCandyTypes, m_vecCharacters, m_vecChildren, m_vecClickables, m_vecClientQuickBuyState, m_vecClientSideOriginalAbilities, m_vecCreditsBlocks, m_vecCustomOrders, m_vecDefaultRewardOptions, m_vecDemonPortalSpawnPositions, m_vecDemonPortalSpawners, m_vecDropTableCrates, m_vecDropTableHazards, m_vecDropTablePowerups, m_vecEliteRoomChoices, m_vecEliteRoomUnlockTimes, m_vecEncounters, m_vecEnemySpawns, m_vecEventActionGrantAndClaimPairTriggers, m_vecEventActionTriggers, m_vecEvents, m_vecFishTypes, m_vecFortuneForcedReveals, m_vecFortuneTellerFixedReward, m_vecFortuneTellerRewards, m_vecFortuneTellerStoryNodes, m_vecFortuneWeightForUnseenAmount, m_vecFrames, m_vecGameObjects, m_vecGlobalUpgradeAttributes, m_vecGrantAndClaimActionPairs, m_vecHeroItems, m_vecHeroRewards, m_vecHeroStyles, m_vecInnatePowerUps, m_vecIntroActions, m_vecLootEntries, m_vecLootEntryCollections, m_vecLootTable, m_vecMandatoryEnrageHealthThresholds, m_vecMetaProgressionTiers, m_vecMinorUpgradeChoices, m_vecMinorUpgrades, m_vecModelNames, m_vecNewItemFX, m_vecOccupiedPositions, m_vecOnDeathBulletPatterns, m_vecOnstageHomeTeams, m_vecOnstagePlayerSeats, m_vecOutroActions, m_vecOverrideImperiaEnrageHealthThresholds, m_vecOverrides, m_vecOverworldTokens, m_vecParams, m_vecPathColorRules, m_vecPathEvents, m_vecPickupChances, m_vecPowerUps, m_vecProps, m_vecQuestPattern, m_vecQueuedAttackTimers, m_vecQueuedDamageTicks, m_vecQueuedProjectileTimers, m_vecRecipeItems, m_vecReleaseSchedule, m_vecRepeatingActions, m_vecRequiredTokenNames, m_vecRewardSlots, m_vecRoomGroups, m_vecRooms, m_vecScepterTooltipAttributes, m_vecSelfDestroyBulletPatterns, m_vecSeperationLayerData, m_vecServerVelocity, m_vecShowcaseProps, m_vecSlotRewardOptions, m_vecSnotties, m_vecSnottyParticles, m_vecSoundEventOptions, m_vecSpawnedTowers, m_vecSpawnedUnitIDs, m_vecStages, m_vecStartNodeIds, m_vecStartingPowerUps, m_vecSuggestedWardLocationEffects, m_vecTargetExclusions, m_vecTarotCards, m_vecTokenNames, m_vecTokenTypes, m_vecTooltipAttributes, m_vecUnlockMapClasses, m_vecUpgradeAttributes, m_vecUpgradeIDs, m_vecVisitMapClasses, m_vecWeapons, m_worldSpaceBoneComputationOrder, resource, sIcon, vDirections, vecButtons, vecDifficulties, vecInputActions
animationsystem.dll: endframe, fps, framestalltime, m_AdditionalExtRefs, m_Data, m_DecodeDump, m_EventData, m_IKLockArray, m_LegacyKeyValueText, m_SequenceKeys, m_SnapshotType, m_activityArray, m_animArray, m_animationLayers, m_attachmentHandle, m_autoLayerArray, m_b0D, m_b1D, m_b2D, m_b2D_TRI, m_bActiveListening, m_bActiveTalking, m_bAllZeros, m_bAnimGraphAdditive, m_bAutoplay, m_bBonesInWorldSpace, m_bBonesOrientedAlongPositiveX, m_bCalculatePoseParameters, m_bCylepose, m_bDelta, m_bFetchFrame, m_bFixedBlendWeight, m_bHasDecodeDump, m_bHasMorphBitArray, m_bHasMovement, m_bHasMovementBitArray, m_bHasRotation, m_bHasRotationBitArray, m_bHasUserBitArray, m_bImplicitSeqIgnoreDelta, m_bLegacyCyclepose, m_bLegacyDelta, m_bLegacyRealtime, m_bLegacyWorldspace, m_bLocal, m_bModelDoc, m_bMulti, m_bNoBlend, m_bPose, m_bPost, m_bRealtime, m_bRootOffset, m_bScaleWithInts, m_bSnap, m_bSpline, m_bSubtract, m_bX, m_bXFade, m_bY, m_bZ, m_boneArray, m_boneIndex, m_boneSetupMask, m_boneTransforms, m_cmd, m_cmdLayerArray, m_container, m_dataChannelArray, m_decodeKey, m_decodeOps, m_decodedAnims, m_decoderArray, m_eventArray, m_fetch, m_fileName, m_flAngleWeight, m_flBoneScaleArray, m_flBoneWeightArray, m_flDefaultMorphCtrlWeight, m_flEnd, m_flFixedBlendWeightVals, m_flLoop, m_flNextStart, m_flPosWeight, m_flStart, m_flVar1, m_flVar2, m_flexControllers, m_footMotion, m_frameblockArray, m_hierarchyArray, m_includedGroupArray_Handle, m_internalOps, m_keyValues, m_layerAnimations, m_localBoneMaskArray, m_localBoneNameArray, m_localCmdSeqDescArray, m_localHAnimArray_Handle, m_localIKAutoplayLockArray, m_localMultiSeqDescArray, m_localNodeName, m_localPoseParamArray, m_localReferenceArray, m_localS1SeqDescArray, m_localScaleSetArray, m_localSequenceNameArray, m_localSynthAnimDescArray, m_morphArray, m_morphCtrlWeightArray, m_movementArray, m_nChannelElements, m_nDstResult, m_nElementIndexArray, m_nElementMaskArray, m_nEndFrame, m_nFrame, m_nFrameRangeSequence, m_nFrames, m_nFramesPerBlock, m_nGroupSize, m_nLineNumber, m_nLocalBaseReference, m_nLocalBone, m_nLocalBoneArray, m_nLocalBoneMask, m_nLocalBonemask, m_nLocalChannel, m_nLocalCyclePoseParameter, m_nLocalElementMasks, m_nLocalPose, m_nLocalReference, m_nLocalWeightlist, m_nMoodType, m_nPeakFrame, m_nSrcResult, m_nStartFrame, m_nSubCycles, m_nTailFrame, m_nUniqueFrameIndex, m_nVersion, m_nWeight, m_numLocalResults, m_parent, m_peak, m_pos, m_posError, m_poseKeyArray0, m_poseKeyArray1, m_poseParams, m_poseSettingArray, m_processingType, m_qAlignment, m_quat, m_sAttachment, m_sBone, m_sEventName, m_sLegacyOptions, m_sNewParent, m_sPoseParameter, m_sReferenceSequence, m_scale, m_segmentArray, m_segmentIndexArray, m_sequenceParams, m_szChannelClass, m_szDescription, m_szElementNameArray, m_szGrouping, m_szScripts, m_szVariableName, m_tail, m_transition, m_usageDifferences, m_userArray, m_vRootOffset, m_vecBoneWorldMax, m_vecBoneWorldMin, m_vecRootMax, m_vecRootMin, m_xInitialOffset, motionflags, v0, v1, vector
scenesystem.dll: m_BLASes, m_Bounds, m_BoundsWs, m_BufferData, m_DecodedSize, m_IBData, m_InstanceAlbedoData, m_InstanceEmissiveData, m_Instances, m_LayerName, m_Targets, m_TextureId, m_VBData, m_ViewName, m_Views, m_aggregateInstanceStreams, m_aggregateMeshes, m_aggregateSceneObjects, m_albedoFormat, m_allFlags, m_anyFlags, m_bBakedShadowsGamma20, m_bCompressionEnabled, m_bHasBakedGeometryFlag, m_bHasLightmaps, m_bHasTransform, m_bakedShadows, m_boundLs, m_clutterSceneObjects, m_displayText, m_emissiveFormat, m_extraBufferBinding, m_extraVertexStreamOverrides, m_extraVertexStreams, m_fEmissiveFactor, m_fMaxObjectScale, m_fSwitchDistances, m_flBeginCullSize, m_flEmissiveLightingBoost, m_flEndCullSize, m_flFadeEndDistance, m_flFadeStartDistance, m_fragmentTransforms, m_grassFileName, m_inputLayoutFields, m_instancePositions, m_instanceScales, m_instanceStream, m_instanceStreams, m_instanceTintSrgb, m_layerNames, m_lightMaps, m_lodSetups, m_mWorldFromLocal, m_materialOverrides, m_nAdditionalMeshDrawPrimitiveFlags, m_nBLASCount, m_nBLASIndex, m_nBaseVertex, m_nChartPackIterations, m_nCubeMapPrecomputedHandshake, m_nDrawCallIndex, m_nElementSizeInBytes, m_nFirstIndex, m_nFirstInstance, m_nFormat, m_nIndexCount, m_nInstanceStreamOffset, m_nLODGroupMask, m_nLODOverride, m_nLODSetupIndex, m_nLPVEncoding, m_nLastInstance, m_nLayer, m_nLayerId, m_nLightHash, m_nLightProbeVolumePrecomputedHandshake, m_nLightmapEncoding, m_nLightmapGameVersionNumber, m_nLightmapVersionNumber, m_nMapHash, m_nMultisampleNumSamples, m_nNumMipLevels, m_nObjectID, m_nObjectTypeFlags, m_nOverlayRenderOrder, m_nRequestedHeight, m_nRequestedWidth, m_nSceneObjectIndex, m_nShadowChannel, m_nSubSceneObject, m_nVBByteOffset, m_nVertexAlbedoByteOffset, m_nVertexAlbedoStreamOffset, m_nVertexCount, m_nVertexEmissiveByteOffset, m_nVertexEmissiveStreamOffset, m_nViewId, m_nVisClusterMemberCount, m_nVisClusterMemberOffset, m_nVradQuality, m_nodeLightingInfo, m_objectFlags, m_pData, m_pMaterial, m_renderable, m_renderableModel, m_rtProxies, m_sceneObjectLayerIndices, m_sceneObjects, m_tiles, m_vLODOrigin, m_vLightingOrigin, m_vLightmapUvScale, m_vLinearTintColor, m_vTintColorSRGB, m_vTransform, m_vVertexExtentLs, m_vVertexOriginLs, m_vertexAlbedoStream, m_vertexAlbedoStreams, m_vertexEmissiveStream, m_vertexEmissiveStreams, m_viewId, m_visClusterMembership
steamaudio.dll: m_aabb, m_bEnableClustering, m_bEnableCompression, m_bEnablePathing, m_bEnableReflections, m_bExportScene, m_clusteredProbes, m_compressedClusteredData, m_compressedData, m_field, m_flDepthThreshold, m_flIRDuration, m_flInOutBounceLoss, m_flInOutMaxPathLength, m_flInsideThreshold, m_flOutsideThreshold, m_flProbePathRange, m_flProbeVisRadius, m_flProbeVisThreshold, m_flQuality, m_flSizeThreshold, m_flSpatialFilterRadiusFactor, m_grid, m_movables, m_nAmbisonicsOrder, m_nAmbisonicsOrderInsideSizeField, m_nAmbisonicsOrderOutsideField, m_nBands, m_nBins, m_nCubeMapResolution, m_nHammerIdHash, m_nHammerIdHashA, m_nHammerIdHashB, m_nInOutMaxBounces, m_nInOutMode, m_nNumBounces, m_nNumRays, m_nNumVisSamples, m_nProbes, m_nReflectionBounces, m_nReflectionRays, m_nSpatialFilterMode, m_nx, m_ny, m_nz, m_pCompressedData, m_pProbeBatch, m_pScene, m_pStaticMesh, m_probes, m_reverbClusteringSettings, m_reverbCompressionSettings, m_reverbSettings, m_sHammerId, m_settings, m_vecClusterForProbe, m_vecCompressedData, m_vecDictionary, m_vecDynamicObjectPairs, m_vecDynamicObjects, m_vecInOut, m_vecInsideSmallSizeField, m_vecIntervals, m_vecLineSegments, m_vecMaterialTokens, m_vecMaterialWeights, m_vecNumSingularValues, m_vecOutsideField, m_vecPairs, m_vecPathingDeviation, m_vecPathingDeviationDeltas, m_vecPathingDeviationResiduals, m_vecPathingRatio, m_vecPathingRatioDeltas, m_vecPathingRatioResiduals, m_vecProbeIndices, m_vecProbes, m_vecReflectionEnergy, m_vecReflectionEnergyDeltas, m_vecReflectionEnergyResiduals, m_vecSize
materialsystem2.dll: m_bHasBloomParams, m_bHasColorCorrection, m_bHasFogScatteringParams, m_bHasLocalContrastParams, m_bHasLocalExposureParams, m_bHasTonemapParams, m_bHasVignetteParams, m_bloomParams, m_colorCorrectionVolumeData, m_dynamicParams, m_dynamicTextureParams, m_fBoostLocalContrast, m_fCubemapScale, m_fGradientScale, m_fHighlightOffsetEV, m_fScale, m_fShadowOffsetEV, m_fSigma, m_fVolumetricScale, m_fWaterDensity, m_fWaterDepthBlurRadius, m_fWaterScale, m_flBloomStartValue, m_flBloomStrength, m_flBloomThreshold, m_flBloomThresholdWidth, m_flBlurBloomStrength, m_flBlurWeight, m_flComputeBloomEffectsScale, m_flComputeBloomLensDirtBlackLevel, m_flComputeBloomLensDirtStrength, m_flComputeBloomRadius, m_flComputeBloomStrength, m_flComputeBloomThreshold, m_flExposureBias, m_flExposureBiasHighlights, m_flExposureBiasShadows, m_flFeather, m_flLinearAngle, m_flLinearStrength, m_flLocalContrastEdgeStrength, m_flLocalContrastStrength, m_flLocalContrastVignetteBlur, m_flLocalContrastVignetteEnd, m_flLocalContrastVignetteStart, m_flLuminanceSource, m_flMaxHighlightLum, m_flMaxShadowLum, m_flMinHighlightLum, m_flMinShadowLum, m_flRoundness, m_flScreenBloomStrength, m_flShoulderStrength, m_flSkyboxBloomStrength, m_flToeDenom, m_flToeNum, m_flToeStrength, m_flVignetteStrength, m_flWhitePoint, m_floatAttributes, m_floatParams, m_fogScatteringParams, m_intAttributes, m_intParams, m_localConstrastParams, m_localExposureParams, m_materialName, m_nColorCorrectionVolumeDim, m_renderAttributesUsed, m_shaderName, m_stringAttributes, m_textureAttributes, m_textureParams, m_toneMapParams, m_vBlurTint, m_vectorAttributes, m_vectorParams, m_vignetteParams
soundsystem.dll: itemKVString, itemName, itemPos, itemType, itemTypeName, m_Behavior_EntIndex, m_Behavior_EventName, m_Behavior_Opvar, m_Behavior_String, m_EditItems, m_bBlocksEvents, m_bInvertMatch, m_bMatchEventSubString, m_bSyncToVoice, m_dspName, m_flEntIndex, m_flLength, m_flListenerReverbFar, m_flListenerReverbModifierWhenSourceReverbIsActive, m_flListenerReverbNear, m_flMaxDuration, m_flMemberLifespanTime, m_flOpvar, m_flPlayBeatMult, m_flSourceReverbFar, m_flSourceReverbNear, m_flSyncBeatMult, m_flSyncPriority, m_flTailVolume, m_impulseResponseValues, m_matchSoundEventName, m_matchSoundEventSubString, m_mixgroup, m_modifiers, m_nBlockMaxCount, m_nGroupType, m_nMaxCount, m_nNameHashCode, m_nTranspose, m_opvarString, m_playEventType, m_playKeyType, m_playbackType, m_sources, m_submixList, m_syncEventType, m_syncStartType, m_syncType, m_table, m_timeSignature, m_vActions, m_vecActiveTracks, m_vecPatternFloats, m_vecPatternKeys, m_vecPatternMidi, m_vecPatternSndEvts, m_vecPatterns, m_vecSyncPatternKeys, nCenterNote, nDenominator, nMaxNote, nMaxVel, nMinNote, nNextSelection, nNoteNum, nNumSamples, nNumVelocityZones, nNumerator, pSamples, pVelocityZones
rendersystemdx11.dll: m_bAlphaToCoverageEnable, m_bDepthClipEnable, m_bDepthTestEnable, m_bDepthWriteEnable, m_bIndependentBlendEnable, m_bMultisampleEnable, m_bStencilEnable, m_backStencilDepthFailOp, m_backStencilFailOp, m_backStencilFunc, m_backStencilPassOp, m_blendEnableBits, m_blendOpAlphaBits, m_blendOpBits, m_depthFunc, m_depth_elems, m_destBlendAlphaBits, m_destBlendBits, m_flDepthBiasClamp, m_flSlopeScaledDepthBias, m_frontStencilDepthFailOp, m_frontStencilFailOp, m_frontStencilFunc, m_frontStencilPassOp, m_nCullMode, m_nD3DSemanticIndex, m_nDepthBias, m_nFillMode, m_nSemanticIndex, m_nSlot, m_nSlotType, m_nStencilReadMask, m_nStencilWriteMask, m_pD3DSemanticName, m_pName, m_pSemantic, m_pSemanticName, m_renderTargetWriteMaskBits, m_srcBlendAlphaBits, m_srcBlendBits, m_srgbWriteEnableBits, m_stencilState, m_szShaderSemantic
pulse_system.dll: bFail, flWaitValue, m_AsyncChild1, m_AsyncChild2, m_LiveFloatValue, m_LiveStringValue, m_No, m_Out1, m_Out2, m_OutflowList, m_TracePrefix, m_Tracepoints, m_WakeFail, m_WatchForStringValue, m_Yes, m_YieldResume1, m_YieldResume2, m_bExpectingCursorTerminatedDueToMaxInstructions, m_bExpectingToDestroyWithYieldedCursors, m_bExplicitTimeStepping, m_bIsRunningUnitTests, m_bMyBool, m_bPenUp, m_bQuietTracepoints, m_bTestYesOrNoPath, m_flFloatValue1, m_flFloatValue2, m_flHeadingDeg, m_flWatchForFloatValue, m_hSelfCellInstance, m_hSelfCellInstanceUntyped, m_hSelfCursor, m_nCursorValueA, m_nCursorValueB, m_nCursorsTerminatedDueToMaxInstructions, m_nDummy, m_nInstanceValueX, m_nNextValidateIndex, m_nReferenceColor, m_nReferenceFlags, nTestStep
worldrenderer.dll: m_EnclosedClusterListBlock, m_EnclosedClustersBlock, m_MasksBlock, m_NodeBlock, m_RegionBlock, m_bAggregateInstanceStreams, m_bBuildBakedLighting, m_bakedLightingInfo, m_builderParams, m_childLumps, m_connections, m_entityKeyValues, m_entityLumps, m_flMinDrawVolumeSize, m_inputName, m_keyValuesData, m_nBaseClusterCount, m_nCompileFingerprint, m_nCompileTimestamp, m_nPVSBytesPerCluster, m_nSkyVisibilityCluster, m_nSunVisibilityCluster, m_nTimesToFire, m_nVisBlocks, m_outputName, m_overrideParam, m_paramMap, m_targetName, m_targetType, m_worldLightingInfo, m_worldNodePrefix, m_worldNodes
engine2.dll: m_LoopState, m_bFirstTick, m_bIsOncePerFrameAsyncWorkPhase, m_bLastTick, m_bLastTickBeforeClientUpdate, m_bRenderOnly, m_bScheduleSendTickPacket, m_bThreadsActive, m_flRenderFrameTime, m_flRenderFrameTimeUnbounded, m_flRenderFrameTimeUnscaled, m_flRenderTime, m_flTickRemainder, m_flTickStartTime, m_nClientOutputFrames, m_nCurrentTickThisFrame, m_nDummy0, m_nPlatWindowHeight, m_nPlatWindowWidth, m_nRenderHeight, m_nRenderWidth, m_nTotalTicksThisFrame, m_pPayload
schemasystem.dll: m_CTransform, m_CUtlBinaryBlock, m_CUtlString, m_CUtlSymbol, m_DegreeEuler, m_KV3, m_QAngle, m_Quaternion, m_QuaternionStorage, m_RadianEuler, m_ResourceTypes, m_RotationVector, m_Vector, m_Vector2D, m_Vector4D, m_VectorAligned, m_VectorWS, m_matrix3x4_t, m_matrix3x4a_t, m_pKeyValues, m_stringToken, m_stringTokenWithStorage
animationsystem.dll+scenesystem.dll: m_flags, m_nFrameCount
animationsystem.dll+engine2.dll: m_flRealTime
animationsystem.dll+rendersystemdx11.dll: m_elems
animationsystem.dll+server.dll: m_rootToWorld
client.dll+particles.dll+server.dll: m_vecVelocity
client.dll+pulse_system.dll: m_WakeResume
client.dll+steamaudio.dll: m_scene
materialsystem2.dll+server.dll: m_pValue
particles.dll+steamaudio.dll: m_flSpacing
rendersystemdx11.dll+worldrenderer.dll: m_nOffset
resourcesystem.dll: m_child
scenesystem.dll+worldrenderer.dll: m_nElementCount
vphysics2.dll: m_Id
```

