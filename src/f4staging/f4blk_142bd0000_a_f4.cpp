// src/f4staging/f4blk_142bd0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bda020
namespace f4m_142bda020 {
// src: PC_PDB_2019 0x142a9ffd0: bLaunchVisibilityQueriesInPlayerUpdate. One definition, two functions: its dynamic initializer 0x142a9ffd0 and its atexit
// destructor 0x142bda020.
SettingT<INISettingCollection> bLaunchVisibilityQueriesInPlayerUpdate("bLaunchVisibilityQueriesInPlayerUpdate:General", true);
}   // namespace f4m_142bda020

// @f4 0x142bda060
namespace f4m_142bda060 {
// src: PC_PDB_2019 0x142aa0030: bLoadMarkers. One definition, two functions: its dynamic initializer 0x142aa0030 and its atexit
// destructor 0x142bda060.
SettingT<INISettingCollection> bLoadMarkers("bLoadMarkers:Display", true);
}   // namespace f4m_142bda060

// @f4 0x142bda0a0
namespace f4m_142bda0a0 {
// src: PC_PDB_2019 0x142aa0090: bMergeInstancingOnAllCombinedMeshes. One definition, two functions: its dynamic initializer 0x142aa0090 and its atexit
// destructor 0x142bda0a0.
SettingT<INISettingCollection> bMergeInstancingOnAllCombinedMeshes("bMergeInstancingOnAllCombinedMeshes:Display", false);
}   // namespace f4m_142bda0a0

// @f4 0x142bda0e0
namespace f4m_142bda0e0 {
// src: PC_PDB_2019 0x142aa00f0: bMultiThreadedAccumulation. One definition, two functions: its dynamic initializer 0x142aa00f0 and its atexit
// destructor 0x142bda0e0.
SettingT<INISettingCollection> bMultiThreadedAccumulation("bMultiThreadedAccumulation:Display", true);
}   // namespace f4m_142bda0e0

// @f4 0x142bda120
namespace f4m_142bda120 {
// src: PC_PDB_2019 0x142aa0150: bMultiThreadedRendering. One definition, two functions: its dynamic initializer 0x142aa0150 and its atexit
// destructor 0x142bda120.
SettingT<INISettingCollection> bMultiThreadedRendering("bMultiThreadedRendering:Display", false);
}   // namespace f4m_142bda120

// @f4 0x142bda160
namespace f4m_142bda160 {
// src: PC_PDB_2019 0x142aa01b0: bMultiThreadedRenderingDFL. One definition, two functions: its dynamic initializer 0x142aa01b0 and its atexit
// destructor 0x142bda160.
SettingT<INISettingCollection> bMultiThreadedRenderingDFL("bMultiThreadedRenderingDFL:Display", false);
}   // namespace f4m_142bda160

// @f4 0x142bda1a0
namespace f4m_142bda1a0 {
// src: PC_PDB_2019 0x142aa0210: bMultiThreadedRenderingFWD. One definition, two functions: its dynamic initializer 0x142aa0210 and its atexit
// destructor 0x142bda1a0.
SettingT<INISettingCollection> bMultiThreadedRenderingFWD("bMultiThreadedRenderingFWD:Display", false);
}   // namespace f4m_142bda1a0

// @f4 0x142bda1e0
namespace f4m_142bda1e0 {
// src: PC_PDB_2019 0x142aa0270: bMultiThreadedRenderingPPLD. One definition, two functions: its dynamic initializer 0x142aa0270 and its atexit
// destructor 0x142bda1e0.
SettingT<INISettingCollection> bMultiThreadedRenderingPPLD("bMultiThreadedRenderingPPLD:Display", false);
}   // namespace f4m_142bda1e0

// @f4 0x142bda220
namespace f4m_142bda220 {
// src: PC_PDB_2019 0x142aa02d0: bMultiThreadedRenderingPPM. One definition, two functions: its dynamic initializer 0x142aa02d0 and its atexit
// destructor 0x142bda220.
SettingT<INISettingCollection> bMultiThreadedRenderingPPM("bMultiThreadedRenderingPPM:Display", false);
}   // namespace f4m_142bda220

// @f4 0x142bda260
namespace f4m_142bda260 {
// src: PC_PDB_2019 0x142aa0330: bMultiThreadedRenderingUNP. One definition, two functions: its dynamic initializer 0x142aa0330 and its atexit
// destructor 0x142bda260.
SettingT<INISettingCollection> bMultiThreadedRenderingUNP("bMultiThreadedRenderingUNP:Display", true);
}   // namespace f4m_142bda260

// @f4 0x142bda2a0
namespace f4m_142bda2a0 {
// src: PC_PDB_2019 0x142aa0390: bPauseMenuDrawOptimization. One definition, two functions: its dynamic initializer 0x142aa0390 and its atexit
// destructor 0x142bda2a0.
SettingT<INISettingCollection> bPauseMenuDrawOptimization("bPauseMenuDrawOptimization:Display", true);
}   // namespace f4m_142bda2a0

// @f4 0x142bda320
namespace f4m_142bda320 {
// src: PC_PDB_2019 0x142aa0450: bPipboyCompanionEnabled. One definition, two functions: its dynamic initializer 0x142aa0450 and its atexit
// destructor 0x142bda320.
SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled("bPipboyCompanionEnabled:General", false);
}   // namespace f4m_142bda320

// @f4 0x142bda360
namespace f4m_142bda360 {
// src: PC_PDB_2019 0x142aa04b0: bPreCullActors. One definition, two functions: its dynamic initializer 0x142aa04b0 and its atexit
// destructor 0x142bda360.
SettingT<INISettingCollection> bPreCullActors("bPreCullActors:General", true);
}   // namespace f4m_142bda360

// @f4 0x142bda3a0
namespace f4m_142bda3a0 {
// src: PC_PDB_2019 0x142aa0510: bPreloadPlayerFlyMountPathCells. One definition, two functions: its dynamic initializer 0x142aa0510 and its atexit
// destructor 0x142bda3a0.
SettingT<INISettingCollection> bPreloadPlayerFlyMountPathCells("bPreloadPlayerFlyMountPathCells:General", true);
}   // namespace f4m_142bda3a0

// @f4 0x142bda3e0
namespace f4m_142bda3e0 {
// src: PC_PDB_2019 0x142aa0570: bRunVTuneTest. One definition, two functions: its dynamic initializer 0x142aa0570 and its atexit
// destructor 0x142bda3e0.
SettingT<INISettingCollection> bRunVTuneTest("bRunVTuneTest:General", false);
}   // namespace f4m_142bda3e0

// @f4 0x142bda420
namespace f4m_142bda420 {
// src: PC_PDB_2019 0x142aa05d0: bShowMarkersGame. One definition, two functions: its dynamic initializer 0x142aa05d0 and its atexit
// destructor 0x142bda420.
SettingT<INISettingCollection> bShowMarkersGame("bShowMarkers:Display", false);
}   // namespace f4m_142bda420

// @f4 0x142bda460
namespace f4m_142bda460 {
// src: PC_PDB_2019 0x142aa0630: bSkipStreamInstall. One definition, two functions: its dynamic initializer 0x142aa0630 and its atexit
// destructor 0x142bda460.
SettingT<INISettingCollection> bSkipStreamInstall("bSkipStreamInstall:StreamInstall", true);
}   // namespace f4m_142bda460

// @f4 0x142bda4a0
namespace f4m_142bda4a0 {
// src: PC_PDB_2019 0x142aa0690: bUseArchives. One definition, two functions: its dynamic initializer 0x142aa0690 and its atexit
// destructor 0x142bda4a0.
SettingT<INISettingCollection> bUseArchives("bUseArchives:Archive", true);
}   // namespace f4m_142bda4a0

// @f4 0x142bda4e0
namespace f4m_142bda4e0 {
// src: PC_PDB_2019 0x142aa06f0: bUseBackgroundFileLoader. One definition, two functions: its dynamic initializer 0x142aa06f0 and its atexit
// destructor 0x142bda4e0.
SettingT<INISettingCollection> bUseBackgroundFileLoader("bUseBackgroundFileLoader:BackgroundLoad", false);
}   // namespace f4m_142bda4e0

// @f4 0x142bda520
namespace f4m_142bda520 {
// src: PC_PDB_2019 0x142aa0750: bUseHardDriveCache. One definition, two functions: its dynamic initializer 0x142aa0750 and its atexit
// destructor 0x142bda520.
SettingT<INISettingCollection> bUseHardDriveCache("bUseHardDriveCache:General", false);
}   // namespace f4m_142bda520

// @f4 0x142bda560
namespace f4m_142bda560 {
// src: PC_PDB_2019 0x142aa07b0: bUsePlayerFlyMountCellNextCellQueue. One definition, two functions: its dynamic initializer 0x142aa07b0 and its atexit
// destructor 0x142bda560.
SettingT<INISettingCollection> bUsePlayerFlyMountCellNextCellQueue("bUsePlayerFlyMountCellNextCellQueue:General", true);
}   // namespace f4m_142bda560

// @f4 0x142bda5a0
namespace f4m_142bda5a0 {
// src: PC_PDB_2019 0x142aa0810: bUsePlayerFlyMountCellUpdateCustomGridCenter. One definition, two functions: its dynamic initializer 0x142aa0810 and its atexit
// destructor 0x142bda5a0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateCustomGridCenter("bUsePlayerFlyMountCellUpdateCustomGridCenter:General", true);
}   // namespace f4m_142bda5a0

// @f4 0x142bda5e0
namespace f4m_142bda5e0 {
// src: PC_PDB_2019 0x142aa0870: bUsePlayerFlyMountCellUpdateLogic. One definition, two functions: its dynamic initializer 0x142aa0870 and its atexit
// destructor 0x142bda5e0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateLogic("bUsePlayerFlyMountCellUpdateLogic:General", true);
}   // namespace f4m_142bda5e0

// @f4 0x142bda620
namespace f4m_142bda620 {
// src: PC_PDB_2019 0x142aa08d0: bUsePlayerFlyMountSpeedScale. One definition, two functions: its dynamic initializer 0x142aa08d0 and its atexit
// destructor 0x142bda620.
SettingT<INISettingCollection> bUsePlayerFlyMountSpeedScale("bUsePlayerFlyMountSpeedScale:General", true);
}   // namespace f4m_142bda620

// @f4 0x142bda660
namespace f4m_142bda660 {
// src: PC_PDB_2019 0x142aa0930: bUseSunbeams. One definition, two functions: its dynamic initializer 0x142aa0930 and its atexit
// destructor 0x142bda660.
SettingT<INISettingCollection> bUseSunbeams("bUseSunbeams:Display", false);
}   // namespace f4m_142bda660

// @f4 0x142bda6a0
namespace f4m_142bda6a0 {
// src: PC_PDB_2019 0x142aa0990: bUseThreadedMorpher. One definition, two functions: its dynamic initializer 0x142aa0990 and its atexit
// destructor 0x142bda6a0.
SettingT<INISettingCollection> bUseThreadedMorpher("bUseThreadedMorpher:General", false);
}   // namespace f4m_142bda6a0

// @f4 0x142bda6e0
namespace f4m_142bda6e0 {
// src: PC_PDB_2019 0x142aa09f0: bUseThreadedParticleSystem. One definition, two functions: its dynamic initializer 0x142aa09f0 and its atexit
// destructor 0x142bda6e0.
SettingT<INISettingCollection> bUseThreadedParticleSystem("bUseThreadedParticleSystem:General", false);
}   // namespace f4m_142bda6e0

// @f4 0x142bda720
namespace f4m_142bda720 {
// src: PC_PDB_2019 0x142aa0a50: bUseThreadedTempEffects. One definition, two functions: its dynamic initializer 0x142aa0a50 and its atexit
// destructor 0x142bda720.
SettingT<INISettingCollection> bUseThreadedTempEffects("bUseThreadedTempEffects:General", true);
}   // namespace f4m_142bda720

// @f4 0x142bda760
namespace f4m_142bda760 {
// src: PC_PDB_2019 0x142aa0ab0: bUseWindowsMessageBox. One definition, two functions: its dynamic initializer 0x142aa0ab0 and its atexit
// destructor 0x142bda760.
SettingT<INISettingCollection> bUseWindowsMessageBox("bUseWindowsMessageBox:MESSAGES", false);
}   // namespace f4m_142bda760

// @f4 0x142bda830
namespace f4m_142bda830 {
// src: PC_PDB_2019 0x142aa0c50: fDefaultMasterVolume. One definition, two functions: its dynamic initializer 0x142aa0c50 and its atexit
// destructor 0x142bda830.
SettingT<INISettingCollection> fDefaultMasterVolume("fDefaultMasterVolume:Audio", 1.0f);
}   // namespace f4m_142bda830

// @f4 0x142bda8b0
namespace f4m_142bda8b0 {
// src: PC_PDB_2019 0x142aa0d30: fLODFadeOutActorMultCity. One definition, two functions: its dynamic initializer 0x142aa0d30 and its atexit
// destructor 0x142bda8b0.
SettingT<INISettingCollection> fLODFadeOutActorMultCity("fLODFadeOutActorMultCity:LOD", 1.0f);
}   // namespace f4m_142bda8b0

// @f4 0x142bda8f0
namespace f4m_142bda8f0 {
// src: PC_PDB_2019 0x142aa0da0: fLODFadeOutActorMultComplex. One definition, two functions: its dynamic initializer 0x142aa0da0 and its atexit
// destructor 0x142bda8f0.
SettingT<INISettingCollection> fLODFadeOutActorMultComplex("fLODFadeOutActorMultComplex:LOD", 1.0f);
}   // namespace f4m_142bda8f0

// @f4 0x142bda930
namespace f4m_142bda930 {
// src: PC_PDB_2019 0x142aa0e10: fLODFadeOutActorMultInterior. One definition, two functions: its dynamic initializer 0x142aa0e10 and its atexit
// destructor 0x142bda930.
SettingT<INISettingCollection> fLODFadeOutActorMultInterior("fLODFadeOutActorMultInterior:LOD", 1.0f);
}   // namespace f4m_142bda930

// @f4 0x142bda970
namespace f4m_142bda970 {
// src: PC_PDB_2019 0x142aa0e80: fLODFadeOutItemMultCity. One definition, two functions: its dynamic initializer 0x142aa0e80 and its atexit
// destructor 0x142bda970.
SettingT<INISettingCollection> fLODFadeOutItemMultCity("fLODFadeOutItemMultCity:LOD", 1.0f);
}   // namespace f4m_142bda970

// @f4 0x142bda9b0
namespace f4m_142bda9b0 {
// src: PC_PDB_2019 0x142aa0ef0: fLODFadeOutItemMultComplex. One definition, two functions: its dynamic initializer 0x142aa0ef0 and its atexit
// destructor 0x142bda9b0.
SettingT<INISettingCollection> fLODFadeOutItemMultComplex("fLODFadeOutItemMultComplex:LOD", 1.0f);
}   // namespace f4m_142bda9b0

// @f4 0x142bda9f0
namespace f4m_142bda9f0 {
// src: PC_PDB_2019 0x142aa0f60: fLODFadeOutItemMultInterior. One definition, two functions: its dynamic initializer 0x142aa0f60 and its atexit
// destructor 0x142bda9f0.
SettingT<INISettingCollection> fLODFadeOutItemMultInterior("fLODFadeOutItemMultInterior:LOD", 1.0f);
}   // namespace f4m_142bda9f0

// @f4 0x142bdaa30
namespace f4m_142bdaa30 {
// src: PC_PDB_2019 0x142aa0fd0: fLODFadeOutObjectMultCity. One definition, two functions: its dynamic initializer 0x142aa0fd0 and its atexit
// destructor 0x142bdaa30.
SettingT<INISettingCollection> fLODFadeOutObjectMultCity("fLODFadeOutObjectMultCity:LOD", 1.0f);
}   // namespace f4m_142bdaa30

// @f4 0x142bdaa70
namespace f4m_142bdaa70 {
// src: PC_PDB_2019 0x142aa1040: fLODFadeOutObjectMultComplex. One definition, two functions: its dynamic initializer 0x142aa1040 and its atexit
// destructor 0x142bdaa70.
SettingT<INISettingCollection> fLODFadeOutObjectMultComplex("fLODFadeOutObjectMultComplex:LOD", 1.0f);
}   // namespace f4m_142bdaa70

// @f4 0x142bdaab0
namespace f4m_142bdaab0 {
// src: PC_PDB_2019 0x142aa10b0: fLODFadeOutObjectMultInterior. One definition, two functions: its dynamic initializer 0x142aa10b0 and its atexit
// destructor 0x142bdaab0.
SettingT<INISettingCollection> fLODFadeOutObjectMultInterior("fLODFadeOutObjectMultInterior:LOD", 1.0f);
}   // namespace f4m_142bdaab0

// @f4 0x142bdaaf0
namespace f4m_142bdaaf0 {
// src: PC_PDB_2019 0x142aa1120: fLODLandDropAmount. One definition, two functions: its dynamic initializer 0x142aa1120 and its atexit
// destructor 0x142bdaaf0.
SettingT<INISettingCollection> fLODLandDropAmount("fLODLandDropAmount:LOD", 230.0f);
}   // namespace f4m_142bdaaf0

// @f4 0x142bdab30
namespace f4m_142bdab30 {
// src: PC_PDB_2019 0x142aa1190: fLODLandVerticalBias. One definition, two functions: its dynamic initializer 0x142aa1190 and its atexit
// destructor 0x142bdab30.
SettingT<INISettingCollection> fLODLandVerticalBias("fLODLandVerticalBias:LOD", 0.0f);
}   // namespace f4m_142bdab30

// @f4 0x142bdab70
namespace f4m_142bdab70 {
// src: PC_PDB_2019 0x142aa1200: fLODTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1200 and its atexit
// destructor 0x142bdab70.
SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI("fLODTreeMipMapLODBias:SpeedTree", -0.75f);
}   // namespace f4m_142bdab70

// @f4 0x142bdabb0
namespace f4m_142bdabb0 {
// src: PC_PDB_2019 0x142aa1270: fLocalTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1270 and its atexit
// destructor 0x142bdabb0.
SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI("fLocalTreeMipMapLODBias:SpeedTree", -0.25f);
}   // namespace f4m_142bdabb0

// @f4 0x142bdac30
namespace f4m_142bdac30 {
// src: PC_PDB_2019 0x142aa1390: fMaxFocusShadowMapDistance. One definition, two functions: its dynamic initializer 0x142aa1390 and its atexit
// destructor 0x142bdac30.
SettingT<INIPrefSettingCollection> fMaxFocusShadowMapDistance("fMaxFocusShadowMapDistance:Display", 450.0f);
}   // namespace f4m_142bdac30

// @f4 0x142bdac70
namespace f4m_142bdac70 {
// src: PC_PDB_2019 0x142aa1400: fPlayerFlyMountCellUpdateCustomGridCenterSpeed. One definition, two functions: its dynamic initializer 0x142aa1400 and its atexit
// destructor 0x142bdac70.
SettingT<INISettingCollection> fPlayerFlyMountCellUpdateCustomGridCenterSpeed("fPlayerFlyMountCellUpdateCustomGridCenterSpeed:General", 600.0f);
}   // namespace f4m_142bdac70

// @f4 0x142bdacb0
namespace f4m_142bdacb0 {
// src: PC_PDB_2019 0x142aa1470: fPlayerFlyMountMinSpeed. One definition, two functions: its dynamic initializer 0x142aa1470 and its atexit
// destructor 0x142bdacb0.
SettingT<INISettingCollection> fPlayerFlyMountMinSpeed("fPlayerFlyMountMinSpeed:General", 0.4f);
}   // namespace f4m_142bdacb0

// @f4 0x142bdacf0
namespace f4m_142bdacf0 {
// src: PC_PDB_2019 0x142aa14e0: fScopeScissorAmount. One definition, two functions: its dynamic initializer 0x142aa14e0 and its atexit
// destructor 0x142bdacf0.
SettingT<INISettingCollection> fScopeScissorAmount("fScopeScissorAmount:Display", 0.3f);
}   // namespace f4m_142bdacf0

// @f4 0x142bdad30
namespace f4m_142bdad30 {
// src: PC_PDB_2019 0x142aa1590: fTaskQueueBudgetMS. One definition, two functions: its dynamic initializer 0x142aa1590 and its atexit
// destructor 0x142bdad30.
SettingT<INISettingCollection> fTaskQueueBudgetMS("fTaskQueueBudgetMS:General", 5.0f);
}   // namespace f4m_142bdad30

// @f4 0x142bdad70
namespace f4m_142bdad70 {
// src: PC_PDB_2019 0x142aa1600: fVegetationCollisionActorBaseInfluence. One definition, two functions: its dynamic initializer 0x142aa1600 and its atexit
// destructor 0x142bdad70.
SettingT<INISettingCollection> fVegetationCollisionActorBaseInfluence("fVegetationCollisionActorBaseInfluence:General", 1.5f);
}   // namespace f4m_142bdad70

// @f4 0x142bdadb0
namespace f4m_142bdadb0 {
// src: PC_PDB_2019 0x142aa1670: fVegetationCollisionPAMultiplier. One definition, two functions: its dynamic initializer 0x142aa1670 and its atexit
// destructor 0x142bdadb0.
SettingT<INISettingCollection> fVegetationCollisionPAMultiplier("fVegetationCollisionPAMultiplier:General", 0.5f);
}   // namespace f4m_142bdadb0

// @f4 0x142bdadf0
namespace f4m_142bdadf0 {
// src: PC_PDB_2019 0x142aa16e0: fVegetationCollisionRunningAttenuation. One definition, two functions: its dynamic initializer 0x142aa16e0 and its atexit
// destructor 0x142bdadf0.
SettingT<INISettingCollection> fVegetationCollisionRunningAttenuation("fVegetationCollisionRunningAttenuation:General", 0.2f);
}   // namespace f4m_142bdadf0

// @f4 0x142bdae30
namespace f4m_142bdae30 {
// src: PC_PDB_2019 0x142aa1750: hAsyncReadPriorityThreshold. One definition, two functions: its dynamic initializer 0x142aa1750 and its atexit
// destructor 0x142bdae30.
SettingT<INISettingCollection> hAsyncReadPriorityThreshold("hAsyncReadPriorityThreshold:Audio", (unsigned char)64);
}   // namespace f4m_142bdae30

// @f4 0x142bdae70
namespace f4m_142bdae70 {
// src: PC_PDB_2019 0x142aa17b0: iCameraPathFPS. One definition, two functions: its dynamic initializer 0x142aa17b0 and its atexit
// destructor 0x142bdae70.
SettingT<INISettingCollection> iCameraPathFPS("iFPS:CameraPath", 30);
}   // namespace f4m_142bdae70

// @f4 0x142bdaeb0
namespace f4m_142bdaeb0 {
// src: PC_PDB_2019 0x142aa1810: iCameraPathTake. One definition, two functions: its dynamic initializer 0x142aa1810 and its atexit
// destructor 0x142bdaeb0.
SettingT<INISettingCollection> iCameraPathTake("iTake:CameraPath", 0);
}   // namespace f4m_142bdaeb0

// @f4 0x142bdaef0
namespace f4m_142bdaef0 {
// src: PC_PDB_2019 0x142aa1870: iDebugTextSubPage. One definition, two functions: its dynamic initializer 0x142aa1870 and its atexit
// destructor 0x142bdaef0.
SettingT<INISettingCollection> iDebugTextSubPage("iDebugTextSubPage:Display", 0);
}   // namespace f4m_142bdaef0

// @f4 0x142bdaf30
namespace f4m_142bdaf30 {
// src: PC_PDB_2019 0x142aa18d0: iFPSClamp. One definition, two functions: its dynamic initializer 0x142aa18d0 and its atexit
// destructor 0x142bdaf30.
SettingT<INISettingCollection> iFPSClamp("iFPSClamp:General", 0);
}   // namespace f4m_142bdaf30

// @f4 0x142bdafb0
namespace f4m_142bdafb0 {
// src: PC_PDB_2019 0x142aa1990: iMaxDesiredParticles. One definition, two functions: its dynamic initializer 0x142aa1990 and its atexit
// destructor 0x142bdafb0.
SettingT<INIPrefSettingCollection> iMaxDesiredParticles("iMaxDesired:Particles", 750);
}   // namespace f4m_142bdafb0

// @f4 0x142bdaff0
namespace f4m_142bdaff0 {
// src: PC_PDB_2019 0x142aa19f0: iMaxJobThreads. One definition, two functions: its dynamic initializer 0x142aa19f0 and its atexit
// destructor 0x142bdaff0.
SettingT<INISettingCollection> iMaxJobThreads("iMaxJobThreads:General", 32);
}   // namespace f4m_142bdaff0
