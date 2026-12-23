// src/f4staging/f4blk_1429a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429a8020
namespace f4m_1429a8020 {
// src: PC_PDB_2019 0x1429a8020: bMinimizeCachedExteriors. One definition, two functions: its dynamic initializer 0x1429a8020 and its atexit
// destructor 0x142b55870.
SettingT<INISettingCollection> bMinimizeCachedExteriors("bMinimizeCachedExteriors:General", false);
}   // namespace f4m_1429a8020

// @f4 0x1429a8080
namespace f4m_1429a8080 {
// src: PC_PDB_2019 0x1429a8080: bOnlyQueueCellsWhenRefsLoaded. One definition, two functions: its dynamic initializer 0x1429a8080 and its atexit
// destructor 0x142b558b0.
SettingT<INISettingCollection> bOnlyQueueCellsWhenRefsLoaded("bOnlyQueueCellsWhenRefsLoaded:General", false);
}   // namespace f4m_1429a8080

// @f4 0x1429a80e0
namespace f4m_1429a80e0 {
// src: PC_PDB_2019 0x1429a80e0: bPreemptivelyUnloadCells. One definition, two functions: its dynamic initializer 0x1429a80e0 and its atexit
// destructor 0x142b558f0.
SettingT<INISettingCollection> bPreemptivelyUnloadCells("bPreemptivelyUnloadCells:General", false);
}   // namespace f4m_1429a80e0

// @f4 0x1429a8140
namespace f4m_1429a8140 {
// src: PC_PDB_2019 0x1429a8140: bQueueWarnings. One definition, two functions: its dynamic initializer 0x1429a8140 and its atexit
// destructor 0x142b55930.
SettingT<INISettingCollection> bQueueWarnings("bQueueWarnings:General", false);
}   // namespace f4m_1429a8140

// @f4 0x1429a81a0
namespace f4m_1429a81a0 {
// src: PC_PDB_2019 0x1429a81a0: bShowLoadingAreaMessage. One definition, two functions: its dynamic initializer 0x1429a81a0 and its atexit
// destructor 0x142b55970.
SettingT<INISettingCollection> bShowLoadingAreaMessage("bShowLoadingAreaMessage:General", false);
}   // namespace f4m_1429a81a0

// @f4 0x1429a8200
namespace f4m_1429a8200 {
// src: PC_PDB_2019 0x1429a8200: bTrackFileLoading. One definition, two functions: its dynamic initializer 0x1429a8200 and its atexit
// destructor 0x142b559b0.
SettingT<INISettingCollection> bTrackFileLoading("bTrackFileLoading:Archive", false);
}   // namespace f4m_1429a8200

// @f4 0x1429a8260
namespace f4m_1429a8260 {
// src: PC_PDB_2019 0x1429a8260: bUseMenuLoadCellPreload. One definition, two functions: its dynamic initializer 0x1429a8260 and its atexit
// destructor 0x142b559f0.
SettingT<INISettingCollection> bUseMenuLoadCellPreload("bUseMenuLoadCellPreload:General", true);
}   // namespace f4m_1429a8260

// @f4 0x1429a82c0
namespace f4m_1429a82c0 {
// src: PC_PDB_2019 0x1429a82c0: bUseMenuLoadThreadPrefs. One definition, two functions: its dynamic initializer 0x1429a82c0 and its atexit
// destructor 0x142b55a30.
SettingT<INISettingCollection> bUseMenuLoadThreadPrefs("bUseMenuLoadThreadPrefs:General", true);
}   // namespace f4m_1429a82c0

// @f4 0x1429a8320
namespace f4m_1429a8320 {
// src: PC_PDB_2019 0x1429a8320: bUseMultiThreadedTrees. One definition, two functions: its dynamic initializer 0x1429a8320 and its atexit
// destructor 0x142b55a70.
SettingT<INISettingCollection> bUseMultiThreadedTrees("bUseMultiThreadedTrees:BackgroundLoad", true);
}   // namespace f4m_1429a8320

// @f4 0x1429a8380
namespace f4m_1429a8380 {
// src: PC_PDB_2019 0x1429a8380: bWriteTACOutputToFile. One definition, two functions: its dynamic initializer 0x1429a8380 and its atexit
// destructor 0x142b55ab0.
SettingT<INISettingCollection> bWriteTACOutputToFile("bWriteTACOutputToFile:Debug", false);
}   // namespace f4m_1429a8380

// @f4 0x1429a8470
namespace f4m_1429a8470 {
// src: PC_PDB_2019 0x1429a8470: fCharacterControllerMultipleStepSpeed. One definition, two functions: its dynamic initializer 0x1429a8470 and its atexit
// destructor 0x142b55b30.
SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed("fCharacterControllerMultipleStepSpeed", 25.0f);
}   // namespace f4m_1429a8470

// @f4 0x1429a84e0
namespace f4m_1429a84e0 {
// src: PC_PDB_2019 0x1429a84e0: fDebrisMaxVelocity. One definition, two functions: its dynamic initializer 0x1429a84e0 and its atexit
// destructor 0x142b55b70.
SettingT<GameSettingCollection> fDebrisMaxVelocity("fDebrisMaxVelocity", 25.0f);
}   // namespace f4m_1429a84e0

// @f4 0x1429a8550
namespace f4m_1429a8550 {
// src: PC_PDB_2019 0x1429a8550: fDebrisMinExtent. One definition, two functions: its dynamic initializer 0x1429a8550 and its atexit
// destructor 0x142b55bb0.
SettingT<GameSettingCollection> fDebrisMinExtent("fDebrisMinExtent", 2.0f);
}   // namespace f4m_1429a8550

// @f4 0x1429a85c0
namespace f4m_1429a85c0 {
// src: PC_PDB_2019 0x1429a85c0: fDistanceMultiplier. One definition, two functions: its dynamic initializer 0x1429a85c0 and its atexit
// destructor 0x142b55bf0.
SettingT<INISettingCollection> fDistanceMultiplier("fDistanceMultiplier:LOD", 1.0f);
}   // namespace f4m_1429a85c0

// @f4 0x1429a8630
namespace f4m_1429a8630 {
// src: PC_PDB_2019 0x1429a8630: fFadeInThreshold. One definition, two functions: its dynamic initializer 0x1429a8630 and its atexit
// destructor 0x142b55c30.
SettingT<INISettingCollection> fFadeInThreshold("fFadeInThreshold:LOD", 0.7f);
}   // namespace f4m_1429a8630

// @f4 0x1429a86a0
namespace f4m_1429a86a0 {
// src: PC_PDB_2019 0x1429a86a0: fFadeInTime. One definition, two functions: its dynamic initializer 0x1429a86a0 and its atexit
// destructor 0x142b55c70.
SettingT<INISettingCollection> fFadeInTime("fFadeInTime:LOD", 1.2f);
}   // namespace f4m_1429a86a0

// @f4 0x1429a8710
namespace f4m_1429a8710 {
// src: PC_PDB_2019 0x1429a8710: fFadeOutThreshold. One definition, two functions: its dynamic initializer 0x1429a8710 and its atexit
// destructor 0x142b55cb0.
SettingT<INISettingCollection> fFadeOutThreshold("fFadeOutThreshold:LOD", 0.3f);
}   // namespace f4m_1429a8710

// @f4 0x1429a8780
namespace f4m_1429a8780 {
// src: PC_PDB_2019 0x1429a8780: fFadeOutTime. One definition, two functions: its dynamic initializer 0x1429a8780 and its atexit
// destructor 0x142b55cf0.
SettingT<INISettingCollection> fFadeOutTime("fFadeOutTime:LOD", 2.0f);
}   // namespace f4m_1429a8780

// @f4 0x1429a87f0
namespace f4m_1429a87f0 {
// src: PC_PDB_2019 0x1429a87f0: fFadeToBlackFadeSeconds. One definition, two functions: its dynamic initializer 0x1429a87f0 and its atexit
// destructor 0x142b55d30.
SettingT<INISettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds:Interface", 1.0f);
}   // namespace f4m_1429a87f0

// @f4 0x1429a88d0
namespace f4m_1429a88d0 {
// src: PC_PDB_2019 0x1429a88d0: fHavokMoveLimitMass. One definition, two functions: its dynamic initializer 0x1429a88d0 and its atexit
// destructor 0x142b55db0.
SettingT<INISettingCollection> fHavokMoveLimitMass("fMoveLimitMass:HAVOK", 95.0f);
}   // namespace f4m_1429a88d0

// @f4 0x1429a8940
namespace f4m_1429a8940 {
// src: PC_PDB_2019 0x1429a8940: fLODFadeOutMultActors. One definition, two functions: its dynamic initializer 0x1429a8940 and its atexit
// destructor 0x142b55df0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultActors("fLODFadeOutMultActors:LOD", 6.0f);
}   // namespace f4m_1429a8940

// @f4 0x1429a89b0
namespace f4m_1429a89b0 {
// src: PC_PDB_2019 0x1429a89b0: fLODFadeOutMultItems. One definition, two functions: its dynamic initializer 0x1429a89b0 and its atexit
// destructor 0x142b55e30.
SettingT<INIPrefSettingCollection> fLODFadeOutMultItems("fLODFadeOutMultItems:LOD", 2.5f);
}   // namespace f4m_1429a89b0

// @f4 0x1429a8a20
namespace f4m_1429a8a20 {
// src: PC_PDB_2019 0x1429a8a20: fLODFadeOutMultObjects. One definition, two functions: its dynamic initializer 0x1429a8a20 and its atexit
// destructor 0x142b55e70.
SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects("fLODFadeOutMultObjects:LOD", 4.5f);
}   // namespace f4m_1429a8a20

// @f4 0x1429a8a90
namespace f4m_1429a8a90 {
// src: PC_PDB_2019 0x1429a8a90: fLODFadeOutMultSkyCell. One definition, two functions: its dynamic initializer 0x1429a8a90 and its atexit
// destructor 0x142b55eb0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultSkyCell("fLODFadeOutMultSkyCell:LOD", 1.0f);
}   // namespace f4m_1429a8a90

// @f4 0x1429a8b40
namespace f4m_1429a8b40 {
// src: PC_PDB_2019 0x1429a8b40: fMaxPickTime. One definition, two functions: its dynamic initializer 0x1429a8b40 and its atexit
// destructor 0x142b55ef0.
SettingT<INISettingCollection> fMaxPickTime("fMaxPickTime:HAVOK", 0.003f);
}   // namespace f4m_1429a8b40

// @f4 0x1429a8bb0
namespace f4m_1429a8bb0 {
// src: PC_PDB_2019 0x1429a8bb0: fMaxPickTimeDebug. One definition, two functions: its dynamic initializer 0x1429a8bb0 and its atexit
// destructor 0x142b55f30.
SettingT<INISettingCollection> fMaxPickTimeDebug("fMaxPickTimeDebug:HAVOK", 0.06f);
}   // namespace f4m_1429a8bb0

// @f4 0x1429a8c20
namespace f4m_1429a8c20 {
// src: PC_PDB_2019 0x1429a8c20: fMaxPickTimeDebugVATS. One definition, two functions: its dynamic initializer 0x1429a8c20 and its atexit
// destructor 0x142b55f70.
SettingT<INISettingCollection> fMaxPickTimeDebugVATS("fMaxPickTimeDebugVATS:HAVOK", 0.6f);
}   // namespace f4m_1429a8c20

// @f4 0x1429a8c90
namespace f4m_1429a8c90 {
// src: PC_PDB_2019 0x1429a8c90: fMaxPickTimeVATS. One definition, two functions: its dynamic initializer 0x1429a8c90 and its atexit
// destructor 0x142b55fb0.
SettingT<INISettingCollection> fMaxPickTimeVATS("fMaxPickTimeVATS:HAVOK", 0.03f);
}   // namespace f4m_1429a8c90

// @f4 0x1429a8d00
namespace f4m_1429a8d00 {
// src: PC_PDB_2019 0x1429a8d00: fMinSecondsForLoadFadeIn. One definition, two functions: its dynamic initializer 0x1429a8d00 and its atexit
// destructor 0x142b55ff0.
SettingT<INISettingCollection> fMinSecondsForLoadFadeIn("fMinSecondsForLoadFadeIn:Interface", 1.5f);
}   // namespace f4m_1429a8d00

// @f4 0x1429a8db0
namespace f4m_1429a8db0 {
// src: PC_PDB_2019 0x1429a8db0: iEntityBatchRemoveRate. One definition, two functions: its dynamic initializer 0x1429a8db0 and its atexit
// destructor 0x142b56030.
SettingT<INISettingCollection> iEntityBatchRemoveRate("iEntityBatchRemoveRate:HAVOK", 100);
}   // namespace f4m_1429a8db0

// @f4 0x1429a8e90
namespace f4m_1429a8e90 {
// src: PC_PDB_2019 0x1429a8e90: iInteriorBufferSize. One definition, two functions: its dynamic initializer 0x1429a8e90 and its atexit
// destructor 0x142b560b0.
SettingT<INISettingCollection> iInteriorBufferSize("uInterior Cell Buffer:General", 3u);
}   // namespace f4m_1429a8e90

// @f4 0x1429a8ef0
namespace f4m_1429a8ef0 {
// src: PC_PDB_2019 0x1429a8ef0: iLargeIntRefCount. One definition, two functions: its dynamic initializer 0x1429a8ef0 and its atexit
// destructor 0x142b560f0.
SettingT<INISettingCollection> iLargeIntRefCount("iLargeIntRefCount:General", 1000);
}   // namespace f4m_1429a8ef0

// @f4 0x1429a8f50
namespace f4m_1429a8f50 {
// src: PC_PDB_2019 0x1429a8f50: iNumHWThreads. One definition, two functions: its dynamic initializer 0x1429a8f50 and its atexit
// destructor 0x142b56130.
SettingT<INISettingCollection> iNumHWThreads("iNumHWThreads:General", 4);
}   // namespace f4m_1429a8f50

// @f4 0x1429a8fb0
namespace f4m_1429a8fb0 {
// src: PC_PDB_2019 0x1429a8fb0: sBumpFadeColor. One definition, two functions: its dynamic initializer 0x1429a8fb0 and its atexit
// destructor 0x142b56180.
SettingT<INISettingCollection> sBumpFadeColor("sBumpFadeColor:Weather", "255,255,255,255");
}   // namespace f4m_1429a8fb0
