#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — zero hardcoded RVAs/offsets (hash-based descriptors)

#include "dota/generated/domain_ids.gen.hpp"
#include <cstdint>

namespace dota::engine {

template <InterfaceId Id, uint32_t ModuleHash, uint32_t VersionHash>
struct InterfaceDescriptor {
    static constexpr InterfaceId kId = Id;
    static constexpr uint32_t kModuleHash = ModuleHash;
    static constexpr uint32_t kVersionHash = VersionHash;
};

template <EngineGlobalId Id, uint32_t ModuleHash, uint32_t SymbolHash>
struct GlobalDescriptor {
    static constexpr EngineGlobalId kId = Id;
    static constexpr uint32_t kModuleHash = ModuleHash;
    static constexpr uint32_t kSymbolHash = SymbolHash;
};

template <InButtonId Id>
struct ButtonDescriptor {
    static constexpr InButtonId kId = Id;
};

namespace interfaces {
    namespace animationsystem_dll {
        using AnimationSystemUtils_001 = InterfaceDescriptor<InterfaceId::animationsystem_dll_AnimationSystemUtils_001, 0xC965C64Eu, 0xF8119CB1u>;
        using AnimationSystem_001 = InterfaceDescriptor<InterfaceId::animationsystem_dll_AnimationSystem_001, 0xC965C64Eu, 0xA73DBDF8u>;
    } // namespace animationsystem_dll
    namespace client_dll {
        using ClientToolsInfo_001 = InterfaceDescriptor<InterfaceId::client_dll_ClientToolsInfo_001, 0x6C5A4374u, 0xB1D00C79u>;
        using DOTA_CLIENT_GCCLIENT = InterfaceDescriptor<InterfaceId::client_dll_DOTA_CLIENT_GCCLIENT, 0x6C5A4374u, 0x5456E9EDu>;
        using GameClientExports001 = InterfaceDescriptor<InterfaceId::client_dll_GameClientExports001, 0x6C5A4374u, 0xBF90884Au>;
        using LegacyGameUI001 = InterfaceDescriptor<InterfaceId::client_dll_LegacyGameUI001, 0x6C5A4374u, 0xA7503E5Du>;
        using PanoramaUIClient001 = InterfaceDescriptor<InterfaceId::client_dll_PanoramaUIClient001, 0x6C5A4374u, 0x874CC12Eu>;
        using PlayButtonService001 = InterfaceDescriptor<InterfaceId::client_dll_PlayButtonService001, 0x6C5A4374u, 0x94D82A7Du>;
        using Source2Client002 = InterfaceDescriptor<InterfaceId::client_dll_Source2Client002, 0x6C5A4374u, 0xDB9E8D75u>;
        using Source2ClientConfig001 = InterfaceDescriptor<InterfaceId::client_dll_Source2ClientConfig001, 0x6C5A4374u, 0xAC0D2842u>;
        using Source2ClientPrediction001 = InterfaceDescriptor<InterfaceId::client_dll_Source2ClientPrediction001, 0x6C5A4374u, 0x315379B7u>;
        using Source2ClientUI001 = InterfaceDescriptor<InterfaceId::client_dll_Source2ClientUI001, 0x6C5A4374u, 0x3EC8A37Eu>;
    } // namespace client_dll
    namespace engine2_dll {
        using BenchmarkService001 = InterfaceDescriptor<InterfaceId::engine2_dll_BenchmarkService001, 0xBD69BF81u, 0x59FF7A52u>;
        using BugBugService001 = InterfaceDescriptor<InterfaceId::engine2_dll_BugBugService001, 0xBD69BF81u, 0x8C08498Fu>;
        using BugService001 = InterfaceDescriptor<InterfaceId::engine2_dll_BugService001, 0xBD69BF81u, 0x6F19E33Fu>;
        using ClientServerEngineLoopService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_ClientServerEngineLoopService_001, 0xBD69BF81u, 0x21143E60u>;
        using ClientServerSharedHandleSystem001 = InterfaceDescriptor<InterfaceId::engine2_dll_ClientServerSharedHandleSystem001, 0xBD69BF81u, 0x29DF3EF2u>;
        using EngineGameUI001 = InterfaceDescriptor<InterfaceId::engine2_dll_EngineGameUI001, 0xBD69BF81u, 0x7BFE98FAu>;
        using EngineServiceMgr001 = InterfaceDescriptor<InterfaceId::engine2_dll_EngineServiceMgr001, 0xBD69BF81u, 0xC2DF271Bu>;
        using GameEventSystemClientV001 = InterfaceDescriptor<InterfaceId::engine2_dll_GameEventSystemClientV001, 0xBD69BF81u, 0x4D48993Au>;
        using GameEventSystemServerV001 = InterfaceDescriptor<InterfaceId::engine2_dll_GameEventSystemServerV001, 0xBD69BF81u, 0x60470CB6u>;
        using GameResourceServiceClientV001 = InterfaceDescriptor<InterfaceId::engine2_dll_GameResourceServiceClientV001, 0xBD69BF81u, 0x71664F80u>;
        using GameResourceServiceServerV001 = InterfaceDescriptor<InterfaceId::engine2_dll_GameResourceServiceServerV001, 0xBD69BF81u, 0x4E8DDD14u>;
        using GameUIService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_GameUIService_001, 0xBD69BF81u, 0x40B8B180u>;
        using HostStateMgr001 = InterfaceDescriptor<InterfaceId::engine2_dll_HostStateMgr001, 0xBD69BF81u, 0x101CC9E5u>;
        using INETSUPPORT_001 = InterfaceDescriptor<InterfaceId::engine2_dll_INETSUPPORT_001, 0xBD69BF81u, 0xFD2B0F82u>;
        using InputService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_InputService_001, 0xBD69BF81u, 0x50AE10CEu>;
        using KeyValueCache001 = InterfaceDescriptor<InterfaceId::engine2_dll_KeyValueCache001, 0xBD69BF81u, 0x6E6657B4u>;
        using MapListService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_MapListService_001, 0xBD69BF81u, 0x3EA474F0u>;
        using NetworkClientService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_NetworkClientService_001, 0xBD69BF81u, 0x660E59EDu>;
        using NetworkP2PService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_NetworkP2PService_001, 0xBD69BF81u, 0x5B89FCD8u>;
        using NetworkServerService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_NetworkServerService_001, 0xBD69BF81u, 0x9D1284C9u>;
        using NetworkService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_NetworkService_001, 0xBD69BF81u, 0xA1282A68u>;
        using RenderService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_RenderService_001, 0xBD69BF81u, 0x558E8080u>;
        using ScreenshotService001 = InterfaceDescriptor<InterfaceId::engine2_dll_ScreenshotService001, 0xBD69BF81u, 0x46F82AA3u>;
        using SimpleEngineLoopService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_SimpleEngineLoopService_001, 0xBD69BF81u, 0x167244FAu>;
        using SoundService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_SoundService_001, 0xBD69BF81u, 0x474D899Bu>;
        using Source2EngineToClient001 = InterfaceDescriptor<InterfaceId::engine2_dll_Source2EngineToClient001, 0xBD69BF81u, 0x627ED2DDu>;
        using Source2EngineToClientStringTable001 = InterfaceDescriptor<InterfaceId::engine2_dll_Source2EngineToClientStringTable001, 0xBD69BF81u, 0xAA9BDBF8u>;
        using Source2EngineToServer001 = InterfaceDescriptor<InterfaceId::engine2_dll_Source2EngineToServer001, 0xBD69BF81u, 0xAAB0AC39u>;
        using Source2EngineToServerStringTable001 = InterfaceDescriptor<InterfaceId::engine2_dll_Source2EngineToServerStringTable001, 0xBD69BF81u, 0x5BB8E71Cu>;
        using SplitScreenService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_SplitScreenService_001, 0xBD69BF81u, 0xC9F1C10Au>;
        using StatsService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_StatsService_001, 0xBD69BF81u, 0x8B704BE3u>;
        using ToolService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_ToolService_001, 0xBD69BF81u, 0xE74B0542u>;
        using VENGINE_GAMEUIFUNCS_VERSION005 = InterfaceDescriptor<InterfaceId::engine2_dll_VENGINE_GAMEUIFUNCS_VERSION005, 0xBD69BF81u, 0x494BF10Fu>;
        using VProfService_001 = InterfaceDescriptor<InterfaceId::engine2_dll_VProfService_001, 0xBD69BF81u, 0xE9B13A6Du>;
    } // namespace engine2_dll
    namespace filesystem_stdio_dll {
        using VAsyncFileSystem2_001 = InterfaceDescriptor<InterfaceId::filesystem_stdio_dll_VAsyncFileSystem2_001, 0x4DA4CE6Au, 0x1496F0CAu>;
        using VFileSystem017 = InterfaceDescriptor<InterfaceId::filesystem_stdio_dll_VFileSystem017, 0x4DA4CE6Au, 0x8CFA55B2u>;
    } // namespace filesystem_stdio_dll
    namespace host_dll {
        using DebugDrawQueueManager001 = InterfaceDescriptor<InterfaceId::host_dll_DebugDrawQueueManager001, 0xA57B8FB5u, 0x9484328Fu>;
        using DotaMapUtils001 = InterfaceDescriptor<InterfaceId::host_dll_DotaMapUtils001, 0xA57B8FB5u, 0xEA7A2417u>;
        using GameModelInfo001 = InterfaceDescriptor<InterfaceId::host_dll_GameModelInfo001, 0xA57B8FB5u, 0xC6EED0CBu>;
        using GameSystem2HostHook = InterfaceDescriptor<InterfaceId::host_dll_GameSystem2HostHook, 0xA57B8FB5u, 0x68CD3C29u>;
        using HostUtils001 = InterfaceDescriptor<InterfaceId::host_dll_HostUtils001, 0xA57B8FB5u, 0x298AEDDBu>;
        using PredictionDiffManager001 = InterfaceDescriptor<InterfaceId::host_dll_PredictionDiffManager001, 0xA57B8FB5u, 0x4527EE89u>;
        using SaveRestoreDataVersion001 = InterfaceDescriptor<InterfaceId::host_dll_SaveRestoreDataVersion001, 0xA57B8FB5u, 0x4BE0B0A5u>;
        using SinglePlayerSharedMemory001 = InterfaceDescriptor<InterfaceId::host_dll_SinglePlayerSharedMemory001, 0xA57B8FB5u, 0xA61ABAB1u>;
        using Source2Host001 = InterfaceDescriptor<InterfaceId::host_dll_Source2Host001, 0xA57B8FB5u, 0x785BBA3Bu>;
    } // namespace host_dll
    namespace imemanager_dll {
        using IMEManager001 = InterfaceDescriptor<InterfaceId::imemanager_dll_IMEManager001, 0x680A8B2Bu, 0xDF891578u>;
    } // namespace imemanager_dll
    namespace inputsystem_dll {
        using InputStackSystemVersion001 = InterfaceDescriptor<InterfaceId::inputsystem_dll_InputStackSystemVersion001, 0x4943F878u, 0x59E0556Bu>;
        using InputSystemVersion001 = InterfaceDescriptor<InterfaceId::inputsystem_dll_InputSystemVersion001, 0x4943F878u, 0xF8A8B7BDu>;
    } // namespace inputsystem_dll
    namespace localize_dll {
        using Localize_001 = InterfaceDescriptor<InterfaceId::localize_dll_Localize_001, 0xFC70FD90u, 0xC92FFEC2u>;
    } // namespace localize_dll
    namespace materialsystem2_dll {
        using FontManager_001 = InterfaceDescriptor<InterfaceId::materialsystem2_dll_FontManager_001, 0x637AAC33u, 0x8B2DCFB3u>;
        using MaterialUtils_001 = InterfaceDescriptor<InterfaceId::materialsystem2_dll_MaterialUtils_001, 0x637AAC33u, 0xCD388C45u>;
        using PostProcessingSystem_001 = InterfaceDescriptor<InterfaceId::materialsystem2_dll_PostProcessingSystem_001, 0x637AAC33u, 0x26299065u>;
        using TextLayout_001 = InterfaceDescriptor<InterfaceId::materialsystem2_dll_TextLayout_001, 0x637AAC33u, 0x8E4D7904u>;
        using VMaterialSystem2_001 = InterfaceDescriptor<InterfaceId::materialsystem2_dll_VMaterialSystem2_001, 0x637AAC33u, 0xF1600A25u>;
    } // namespace materialsystem2_dll
    namespace meshsystem_dll {
        using MeshSystem001 = InterfaceDescriptor<InterfaceId::meshsystem_dll_MeshSystem001, 0x2792BA1Fu, 0xB699A964u>;
    } // namespace meshsystem_dll
    namespace navsystem_dll {
        using NavSystem001 = InterfaceDescriptor<InterfaceId::navsystem_dll_NavSystem001, 0xDF250271u, 0x891D1EC6u>;
    } // namespace navsystem_dll
    namespace networksystem_dll {
        using FlattenedSerializersVersion001 = InterfaceDescriptor<InterfaceId::networksystem_dll_FlattenedSerializersVersion001, 0x712A2646u, 0x1FD5D082u>;
        using NetworkMessagesVersion001 = InterfaceDescriptor<InterfaceId::networksystem_dll_NetworkMessagesVersion001, 0x712A2646u, 0xD335E6EAu>;
        using NetworkSystemVersion001 = InterfaceDescriptor<InterfaceId::networksystem_dll_NetworkSystemVersion001, 0x712A2646u, 0x798156F3u>;
        using SerializedEntitiesVersion001 = InterfaceDescriptor<InterfaceId::networksystem_dll_SerializedEntitiesVersion001, 0x712A2646u, 0xD99C0A93u>;
    } // namespace networksystem_dll
    namespace panorama_dll {
        using PanoramaUIEngine001 = InterfaceDescriptor<InterfaceId::panorama_dll_PanoramaUIEngine001, 0x35153F28u, 0x15B79ABDu>;
    } // namespace panorama_dll
    namespace panorama_text_pango_dll {
        using PanoramaTextServices001 = InterfaceDescriptor<InterfaceId::panorama_text_pango_dll_PanoramaTextServices001, 0x1EA84C58u, 0x8F189368u>;
    } // namespace panorama_text_pango_dll
    namespace particles_dll {
        using ParticleSystemMgr003 = InterfaceDescriptor<InterfaceId::particles_dll_ParticleSystemMgr003, 0x63D86C3Eu, 0xF9946F01u>;
    } // namespace particles_dll
    namespace pulse_system_dll {
        using IPulseSystem_001 = InterfaceDescriptor<InterfaceId::pulse_system_dll_IPulseSystem_001, 0xC5000F60u, 0xCA4BAC70u>;
    } // namespace pulse_system_dll
    namespace rendersystemdx11_dll {
        using RenderDeviceMgr001 = InterfaceDescriptor<InterfaceId::rendersystemdx11_dll_RenderDeviceMgr001, 0xDABE20B4u, 0x0972B92Au>;
        using RenderUtils_001 = InterfaceDescriptor<InterfaceId::rendersystemdx11_dll_RenderUtils_001, 0xDABE20B4u, 0x6E543D26u>;
        using VRenderDeviceMgrBackdoor001 = InterfaceDescriptor<InterfaceId::rendersystemdx11_dll_VRenderDeviceMgrBackdoor001, 0xDABE20B4u, 0x18B6E83Fu>;
    } // namespace rendersystemdx11_dll
    namespace resourcesystem_dll {
        using ResourceSystem013 = InterfaceDescriptor<InterfaceId::resourcesystem_dll_ResourceSystem013, 0x66DD5F36u, 0xA6FA21C4u>;
    } // namespace resourcesystem_dll
    namespace scenefilecache_dll {
        using ResponseRulesCache001 = InterfaceDescriptor<InterfaceId::scenefilecache_dll_ResponseRulesCache001, 0xAB8FE0A7u, 0xE169C878u>;
        using SceneFileCache002 = InterfaceDescriptor<InterfaceId::scenefilecache_dll_SceneFileCache002, 0xAB8FE0A7u, 0x3AA8C6C5u>;
    } // namespace scenefilecache_dll
    namespace scenesystem_dll {
        using RenderingPipelines_001 = InterfaceDescriptor<InterfaceId::scenesystem_dll_RenderingPipelines_001, 0xCE783A20u, 0x04FE5C22u>;
        using SceneSystem_002 = InterfaceDescriptor<InterfaceId::scenesystem_dll_SceneSystem_002, 0xCE783A20u, 0x00F644DFu>;
        using SceneUtils_001 = InterfaceDescriptor<InterfaceId::scenesystem_dll_SceneUtils_001, 0xCE783A20u, 0x09F0C240u>;
    } // namespace scenesystem_dll
    namespace schemasystem_dll {
        using SchemaSystem_001 = InterfaceDescriptor<InterfaceId::schemasystem_dll_SchemaSystem_001, 0xB0D6A7EDu, 0x073ACBEBu>;
    } // namespace schemasystem_dll
    namespace server_dll {
        using EntitySubclassUtilsV001 = InterfaceDescriptor<InterfaceId::server_dll_EntitySubclassUtilsV001, 0xE26D30E8u, 0x8C8B6C38u>;
        using NavGameTest001 = InterfaceDescriptor<InterfaceId::server_dll_NavGameTest001, 0xE26D30E8u, 0x30EB5CEFu>;
        using ServerToolsInfo_001 = InterfaceDescriptor<InterfaceId::server_dll_ServerToolsInfo_001, 0xE26D30E8u, 0x00D42D75u>;
        using Source2GameClients001 = InterfaceDescriptor<InterfaceId::server_dll_Source2GameClients001, 0xE26D30E8u, 0xEBA62333u>;
        using Source2GameDirector001 = InterfaceDescriptor<InterfaceId::server_dll_Source2GameDirector001, 0xE26D30E8u, 0xF436A4D7u>;
        using Source2GameEntities001 = InterfaceDescriptor<InterfaceId::server_dll_Source2GameEntities001, 0xE26D30E8u, 0xDEE75F8Au>;
        using Source2Server001 = InterfaceDescriptor<InterfaceId::server_dll_Source2Server001, 0xE26D30E8u, 0xE53C6710u>;
        using Source2ServerConfig001 = InterfaceDescriptor<InterfaceId::server_dll_Source2ServerConfig001, 0xE26D30E8u, 0xFC7C9176u>;
    } // namespace server_dll
    namespace soundsystem_dll {
        using SoundBugBugService001_Client = InterfaceDescriptor<InterfaceId::soundsystem_dll_SoundBugBugService001_Client, 0xBFFC3987u, 0xE25F1F70u>;
        using SoundOpSystem001 = InterfaceDescriptor<InterfaceId::soundsystem_dll_SoundOpSystem001, 0xBFFC3987u, 0x244F8491u>;
        using SoundOpSystemEdit001 = InterfaceDescriptor<InterfaceId::soundsystem_dll_SoundOpSystemEdit001, 0xBFFC3987u, 0x3CE236A5u>;
        using SoundSystem001 = InterfaceDescriptor<InterfaceId::soundsystem_dll_SoundSystem001, 0xBFFC3987u, 0xEDFB924Cu>;
        using VMixEditTool001 = InterfaceDescriptor<InterfaceId::soundsystem_dll_VMixEditTool001, 0xBFFC3987u, 0xF4687D4Eu>;
    } // namespace soundsystem_dll
    namespace steamaudio_dll {
        using SteamAudio001 = InterfaceDescriptor<InterfaceId::steamaudio_dll_SteamAudio001, 0x574D5A65u, 0x44073672u>;
    } // namespace steamaudio_dll
    namespace tier0_dll {
        using TestScriptMgr001 = InterfaceDescriptor<InterfaceId::tier0_dll_TestScriptMgr001, 0x2935FA11u, 0xD6D52ED7u>;
        using VEngineCvar007 = InterfaceDescriptor<InterfaceId::tier0_dll_VEngineCvar007, 0x2935FA11u, 0x09EC6886u>;
        using VProcessUtils002 = InterfaceDescriptor<InterfaceId::tier0_dll_VProcessUtils002, 0x2935FA11u, 0xF9B90F6Bu>;
        using VStringTokenSystem001 = InterfaceDescriptor<InterfaceId::tier0_dll_VStringTokenSystem001, 0x2935FA11u, 0x2FCFE243u>;
    } // namespace tier0_dll
    namespace v8system_dll {
        using Source2V8System001 = InterfaceDescriptor<InterfaceId::v8system_dll_Source2V8System001, 0x6F2CECF0u, 0x412E3AE8u>;
    } // namespace v8system_dll
    namespace vconcomm_dll {
        using VConComm001 = InterfaceDescriptor<InterfaceId::vconcomm_dll_VConComm001, 0x1F2C0A19u, 0xF6E8400Eu>;
    } // namespace vconcomm_dll
    namespace vphysics2_dll {
        using VPhysics2_Interface_001 = InterfaceDescriptor<InterfaceId::vphysics2_dll_VPhysics2_Interface_001, 0x5A9F082Eu, 0xB65AE230u>;
    } // namespace vphysics2_dll
    namespace vscript_dll {
        using VScriptManager010 = InterfaceDescriptor<InterfaceId::vscript_dll_VScriptManager010, 0xB30BA9CCu, 0x60E7297Eu>;
    } // namespace vscript_dll
    namespace worldrenderer_dll {
        using WorldRendererMgr001 = InterfaceDescriptor<InterfaceId::worldrenderer_dll_WorldRendererMgr001, 0x4A5F5896u, 0x0DFC7231u>;
    } // namespace worldrenderer_dll
} // namespace interfaces

namespace offsets {
    namespace client_dll {
        using dwEntityList = GlobalDescriptor<EngineGlobalId::client_dll_dwEntityList, 0x6C5A4374u, 0xD5BFE1DFu>;
        using dwGameEntitySystem = GlobalDescriptor<EngineGlobalId::client_dll_dwGameEntitySystem, 0x6C5A4374u, 0x8240D20Cu>;
        using dwGameEntitySystem_highestEntityIndex = GlobalDescriptor<EngineGlobalId::client_dll_dwGameEntitySystem_highestEntityIndex, 0x6C5A4374u, 0xC61C8EF8u>;
        using dwGlobalVars = GlobalDescriptor<EngineGlobalId::client_dll_dwGlobalVars, 0x6C5A4374u, 0x921D03C1u>;
        using dwLocalPlayerPawn = GlobalDescriptor<EngineGlobalId::client_dll_dwLocalPlayerPawn, 0x6C5A4374u, 0x4D5A981Cu>;
        using dwPrediction = GlobalDescriptor<EngineGlobalId::client_dll_dwPrediction, 0x6C5A4374u, 0xD0E81C69u>;
        using dwViewRender = GlobalDescriptor<EngineGlobalId::client_dll_dwViewRender, 0x6C5A4374u, 0xF5EEA09Du>;
    } // namespace client_dll
    namespace engine2_dll {
        using dwBuildNumber = GlobalDescriptor<EngineGlobalId::engine2_dll_dwBuildNumber, 0xBD69BF81u, 0xCA17EBFDu>;
        using dwNetworkGameClient = GlobalDescriptor<EngineGlobalId::engine2_dll_dwNetworkGameClient, 0xBD69BF81u, 0x6D17AC7Fu>;
        using dwNetworkGameClient_clientTickCount = GlobalDescriptor<EngineGlobalId::engine2_dll_dwNetworkGameClient_clientTickCount, 0xBD69BF81u, 0xD2ED9E9Du>;
        using dwNetworkGameClient_deltaTick = GlobalDescriptor<EngineGlobalId::engine2_dll_dwNetworkGameClient_deltaTick, 0xBD69BF81u, 0x30F7CA73u>;
        using dwNetworkGameClient_isBackgroundMap = GlobalDescriptor<EngineGlobalId::engine2_dll_dwNetworkGameClient_isBackgroundMap, 0xBD69BF81u, 0x9F9ED882u>;
        using dwNetworkGameClient_localPlayer = GlobalDescriptor<EngineGlobalId::engine2_dll_dwNetworkGameClient_localPlayer, 0xBD69BF81u, 0x79EF620Au>;
        using dwNetworkGameClient_maxClients = GlobalDescriptor<EngineGlobalId::engine2_dll_dwNetworkGameClient_maxClients, 0xBD69BF81u, 0x992E3FFAu>;
        using dwNetworkGameClient_serverTickCount = GlobalDescriptor<EngineGlobalId::engine2_dll_dwNetworkGameClient_serverTickCount, 0xBD69BF81u, 0x7D3AC0C9u>;
        using dwNetworkGameClient_signOnState = GlobalDescriptor<EngineGlobalId::engine2_dll_dwNetworkGameClient_signOnState, 0xBD69BF81u, 0x6D094941u>;
        using dwWindowHeight = GlobalDescriptor<EngineGlobalId::engine2_dll_dwWindowHeight, 0xBD69BF81u, 0x1D29D68Bu>;
        using dwWindowWidth = GlobalDescriptor<EngineGlobalId::engine2_dll_dwWindowWidth, 0xBD69BF81u, 0x32E5E59Cu>;
    } // namespace engine2_dll
    namespace inputsystem_dll {
        using dwInputSystem = GlobalDescriptor<EngineGlobalId::inputsystem_dll_dwInputSystem, 0x4943F878u, 0x486431C1u>;
    } // namespace inputsystem_dll
    namespace panorama_dll {
    } // namespace panorama_dll
    namespace soundsystem_dll {
        using dwSoundSystem_engineViewData = GlobalDescriptor<EngineGlobalId::soundsystem_dll_dwSoundSystem_engineViewData, 0xBFFC3987u, 0xE8D96304u>;
    } // namespace soundsystem_dll
} // namespace offsets

} // namespace dota::engine
