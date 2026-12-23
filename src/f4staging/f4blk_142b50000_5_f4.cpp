// src/f4staging/f4blk_142b50000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b55000
namespace f4m_142b55000 {
// src: PC_PDB_2019 0x1429a7440: sLockLevelNameEasy. One definition, two functions: its dynamic initializer 0x1429a7440 and its atexit
// destructor 0x142b55000.
SettingT<GameSettingCollection> sLockLevelNameEasy("sLockLevelNameEasy", "Easy");
}   // namespace f4m_142b55000

// @f4 0x142b55040
namespace f4m_142b55040 {
// src: PC_PDB_2019 0x1429a74a0: sLockLevelNameHard. One definition, two functions: its dynamic initializer 0x1429a74a0 and its atexit
// destructor 0x142b55040.
SettingT<GameSettingCollection> sLockLevelNameHard("sLockLevelNameHard", "Hard");
}   // namespace f4m_142b55040

// @f4 0x142b55080
namespace f4m_142b55080 {
// src: PC_PDB_2019 0x1429a7500: sLockLevelNameImpossible. One definition, two functions: its dynamic initializer 0x1429a7500 and its atexit
// destructor 0x142b55080.
SettingT<GameSettingCollection> sLockLevelNameImpossible("sLockLevelNameImpossible", "Requires Key");
}   // namespace f4m_142b55080

// @f4 0x142b550c0
namespace f4m_142b550c0 {
// src: PC_PDB_2019 0x1429a7560: sLockLevelNameInaccessible. One definition, two functions: its dynamic initializer 0x1429a7560 and its atexit
// destructor 0x142b550c0.
SettingT<GameSettingCollection> sLockLevelNameInaccessible("sLockLevelNameinaccessible", "Inaccessible");
}   // namespace f4m_142b550c0

// @f4 0x142b55100
namespace f4m_142b55100 {
// src: PC_PDB_2019 0x1429a75c0: sLockLevelNameTerminal. One definition, two functions: its dynamic initializer 0x1429a75c0 and its atexit
// destructor 0x142b55100.
SettingT<GameSettingCollection> sLockLevelNameTerminal("sLockLevelNameTerminal", "Requires Terminal");
}   // namespace f4m_142b55100

// @f4 0x142b55140
namespace f4m_142b55140 {
// src: PC_PDB_2019 0x1429a7620: sLockLevelNameVeryHard. One definition, two functions: its dynamic initializer 0x1429a7620 and its atexit
// destructor 0x142b55140.
SettingT<GameSettingCollection> sLockLevelNameVeryHard("sLockLevelNameVeryHard", "Very Hard");
}   // namespace f4m_142b55140

// @f4 0x142b552e0
namespace f4m_142b552e0 {
// src: PC_PDB_2019 0x1429a7810: bAllowTransitionCells. One definition, two functions: its dynamic initializer 0x1429a7810 and its atexit
// destructor 0x142b552e0.
SettingT<INISettingCollection> bAllowTransitionCells("bAllowTransitionCells:General", true);
}   // namespace f4m_142b552e0

// @f4 0x142b55430
namespace f4m_142b55430 {
// src: PC_PDB_2019 0x1429a7a20: fLODBoundRadiusMult. One definition, two functions: its dynamic initializer 0x1429a7a20 and its atexit
// destructor 0x142b55430.
SettingT<INISettingCollection> fLODBoundRadiusMult("fLODBoundRadiusMult:LOD", 10.0f);
}   // namespace f4m_142b55430

// @f4 0x142b55470
namespace f4m_142b55470 {
// src: PC_PDB_2019 0x1429a7a90: fLODFadeOutPercent. One definition, two functions: its dynamic initializer 0x1429a7a90 and its atexit
// destructor 0x142b55470.
SettingT<INISettingCollection> fLODFadeOutPercent("fLODFadeOutPercent:LOD", 0.6f);
}   // namespace f4m_142b55470

// @f4 0x142b55770
namespace f4m_142b55770 {
// src: PC_PDB_2019 0x1429a7ea0: bAddBipedWhenKeyframed. One definition, two functions: its dynamic initializer 0x1429a7ea0 and its atexit
// destructor 0x142b55770.
SettingT<INISettingCollection> bAddBipedWhenKeyframed("bAddBipedWhenKeyframed:HAVOK", false);
}   // namespace f4m_142b55770

// @f4 0x142b557b0
namespace f4m_142b557b0 {
// src: PC_PDB_2019 0x1429a7f00: bAllowClearOldestBufferedExterior. One definition, two functions: its dynamic initializer 0x1429a7f00 and its atexit
// destructor 0x142b557b0.
SettingT<INISettingCollection> bAllowClearOldestBufferedExterior("bAllowClearOldestBufferedExterior:General", true);
}   // namespace f4m_142b557b0

// @f4 0x142b557f0
namespace f4m_142b557f0 {
// src: PC_PDB_2019 0x1429a7f60: bCheckPurgedTextureList. One definition, two functions: its dynamic initializer 0x1429a7f60 and its atexit
// destructor 0x142b557f0.
SettingT<INISettingCollection> bCheckPurgedTextureList("bCheckPurgedTextureList:General", false);
}   // namespace f4m_142b557f0

// @f4 0x142b55830
namespace f4m_142b55830 {
// src: PC_PDB_2019 0x1429a7fc0: bCommitTexturesOnMenuLoad. One definition, two functions: its dynamic initializer 0x1429a7fc0 and its atexit
// destructor 0x142b55830.
SettingT<INISettingCollection> bCommitTexturesOnMenuLoad("bCommitTexturesOnMenuLoad:General", false);
}   // namespace f4m_142b55830

// @f4 0x142b55870
namespace f4m_142b55870 {
// src: PC_PDB_2019 0x1429a8020: bMinimizeCachedExteriors. One definition, two functions: its dynamic initializer 0x1429a8020 and its atexit
// destructor 0x142b55870.
SettingT<INISettingCollection> bMinimizeCachedExteriors("bMinimizeCachedExteriors:General", false);
}   // namespace f4m_142b55870

// @f4 0x142b558b0
namespace f4m_142b558b0 {
// src: PC_PDB_2019 0x1429a8080: bOnlyQueueCellsWhenRefsLoaded. One definition, two functions: its dynamic initializer 0x1429a8080 and its atexit
// destructor 0x142b558b0.
SettingT<INISettingCollection> bOnlyQueueCellsWhenRefsLoaded("bOnlyQueueCellsWhenRefsLoaded:General", false);
}   // namespace f4m_142b558b0

// @f4 0x142b558f0
namespace f4m_142b558f0 {
// src: PC_PDB_2019 0x1429a80e0: bPreemptivelyUnloadCells. One definition, two functions: its dynamic initializer 0x1429a80e0 and its atexit
// destructor 0x142b558f0.
SettingT<INISettingCollection> bPreemptivelyUnloadCells("bPreemptivelyUnloadCells:General", false);
}   // namespace f4m_142b558f0

// @f4 0x142b55930
namespace f4m_142b55930 {
// src: PC_PDB_2019 0x1429a8140: bQueueWarnings. One definition, two functions: its dynamic initializer 0x1429a8140 and its atexit
// destructor 0x142b55930.
SettingT<INISettingCollection> bQueueWarnings("bQueueWarnings:General", false);
}   // namespace f4m_142b55930

// @f4 0x142b55970
namespace f4m_142b55970 {
// src: PC_PDB_2019 0x1429a81a0: bShowLoadingAreaMessage. One definition, two functions: its dynamic initializer 0x1429a81a0 and its atexit
// destructor 0x142b55970.
SettingT<INISettingCollection> bShowLoadingAreaMessage("bShowLoadingAreaMessage:General", false);
}   // namespace f4m_142b55970

// @f4 0x142b559b0
namespace f4m_142b559b0 {
// src: PC_PDB_2019 0x1429a8200: bTrackFileLoading. One definition, two functions: its dynamic initializer 0x1429a8200 and its atexit
// destructor 0x142b559b0.
SettingT<INISettingCollection> bTrackFileLoading("bTrackFileLoading:Archive", false);
}   // namespace f4m_142b559b0

// @f4 0x142b559f0
namespace f4m_142b559f0 {
// src: PC_PDB_2019 0x1429a8260: bUseMenuLoadCellPreload. One definition, two functions: its dynamic initializer 0x1429a8260 and its atexit
// destructor 0x142b559f0.
SettingT<INISettingCollection> bUseMenuLoadCellPreload("bUseMenuLoadCellPreload:General", true);
}   // namespace f4m_142b559f0

// @f4 0x142b55a30
namespace f4m_142b55a30 {
// src: PC_PDB_2019 0x1429a82c0: bUseMenuLoadThreadPrefs. One definition, two functions: its dynamic initializer 0x1429a82c0 and its atexit
// destructor 0x142b55a30.
SettingT<INISettingCollection> bUseMenuLoadThreadPrefs("bUseMenuLoadThreadPrefs:General", true);
}   // namespace f4m_142b55a30

// @f4 0x142b55a70
namespace f4m_142b55a70 {
// src: PC_PDB_2019 0x1429a8320: bUseMultiThreadedTrees. One definition, two functions: its dynamic initializer 0x1429a8320 and its atexit
// destructor 0x142b55a70.
SettingT<INISettingCollection> bUseMultiThreadedTrees("bUseMultiThreadedTrees:BackgroundLoad", true);
}   // namespace f4m_142b55a70

// @f4 0x142b55ab0
namespace f4m_142b55ab0 {
// src: PC_PDB_2019 0x1429a8380: bWriteTACOutputToFile. One definition, two functions: its dynamic initializer 0x1429a8380 and its atexit
// destructor 0x142b55ab0.
SettingT<INISettingCollection> bWriteTACOutputToFile("bWriteTACOutputToFile:Debug", false);
}   // namespace f4m_142b55ab0

// @f4 0x142b55b30
namespace f4m_142b55b30 {
// src: PC_PDB_2019 0x1429a8470: fCharacterControllerMultipleStepSpeed. One definition, two functions: its dynamic initializer 0x1429a8470 and its atexit
// destructor 0x142b55b30.
SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed("fCharacterControllerMultipleStepSpeed", 25.0f);
}   // namespace f4m_142b55b30

// @f4 0x142b55b70
namespace f4m_142b55b70 {
// src: PC_PDB_2019 0x1429a84e0: fDebrisMaxVelocity. One definition, two functions: its dynamic initializer 0x1429a84e0 and its atexit
// destructor 0x142b55b70.
SettingT<GameSettingCollection> fDebrisMaxVelocity("fDebrisMaxVelocity", 25.0f);
}   // namespace f4m_142b55b70

// @f4 0x142b55bb0
namespace f4m_142b55bb0 {
// src: PC_PDB_2019 0x1429a8550: fDebrisMinExtent. One definition, two functions: its dynamic initializer 0x1429a8550 and its atexit
// destructor 0x142b55bb0.
SettingT<GameSettingCollection> fDebrisMinExtent("fDebrisMinExtent", 2.0f);
}   // namespace f4m_142b55bb0

// @f4 0x142b55bf0
namespace f4m_142b55bf0 {
// src: PC_PDB_2019 0x1429a85c0: fDistanceMultiplier. One definition, two functions: its dynamic initializer 0x1429a85c0 and its atexit
// destructor 0x142b55bf0.
SettingT<INISettingCollection> fDistanceMultiplier("fDistanceMultiplier:LOD", 1.0f);
}   // namespace f4m_142b55bf0

// @f4 0x142b55c30
namespace f4m_142b55c30 {
// src: PC_PDB_2019 0x1429a8630: fFadeInThreshold. One definition, two functions: its dynamic initializer 0x1429a8630 and its atexit
// destructor 0x142b55c30.
SettingT<INISettingCollection> fFadeInThreshold("fFadeInThreshold:LOD", 0.7f);
}   // namespace f4m_142b55c30

// @f4 0x142b55c70
namespace f4m_142b55c70 {
// src: PC_PDB_2019 0x1429a86a0: fFadeInTime. One definition, two functions: its dynamic initializer 0x1429a86a0 and its atexit
// destructor 0x142b55c70.
SettingT<INISettingCollection> fFadeInTime("fFadeInTime:LOD", 1.2f);
}   // namespace f4m_142b55c70

// @f4 0x142b55cb0
namespace f4m_142b55cb0 {
// src: PC_PDB_2019 0x1429a8710: fFadeOutThreshold. One definition, two functions: its dynamic initializer 0x1429a8710 and its atexit
// destructor 0x142b55cb0.
SettingT<INISettingCollection> fFadeOutThreshold("fFadeOutThreshold:LOD", 0.3f);
}   // namespace f4m_142b55cb0

// @f4 0x142b55cf0
namespace f4m_142b55cf0 {
// src: PC_PDB_2019 0x1429a8780: fFadeOutTime. One definition, two functions: its dynamic initializer 0x1429a8780 and its atexit
// destructor 0x142b55cf0.
SettingT<INISettingCollection> fFadeOutTime("fFadeOutTime:LOD", 2.0f);
}   // namespace f4m_142b55cf0

// @f4 0x142b55d30
namespace f4m_142b55d30 {
// src: PC_PDB_2019 0x1429a87f0: fFadeToBlackFadeSeconds. One definition, two functions: its dynamic initializer 0x1429a87f0 and its atexit
// destructor 0x142b55d30.
SettingT<INISettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds:Interface", 1.0f);
}   // namespace f4m_142b55d30

// @f4 0x142b55db0
namespace f4m_142b55db0 {
// src: PC_PDB_2019 0x1429a88d0: fHavokMoveLimitMass. One definition, two functions: its dynamic initializer 0x1429a88d0 and its atexit
// destructor 0x142b55db0.
SettingT<INISettingCollection> fHavokMoveLimitMass("fMoveLimitMass:HAVOK", 95.0f);
}   // namespace f4m_142b55db0

// @f4 0x142b55df0
namespace f4m_142b55df0 {
// src: PC_PDB_2019 0x1429a8940: fLODFadeOutMultActors. One definition, two functions: its dynamic initializer 0x1429a8940 and its atexit
// destructor 0x142b55df0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultActors("fLODFadeOutMultActors:LOD", 6.0f);
}   // namespace f4m_142b55df0

// @f4 0x142b55e30
namespace f4m_142b55e30 {
// src: PC_PDB_2019 0x1429a89b0: fLODFadeOutMultItems. One definition, two functions: its dynamic initializer 0x1429a89b0 and its atexit
// destructor 0x142b55e30.
SettingT<INIPrefSettingCollection> fLODFadeOutMultItems("fLODFadeOutMultItems:LOD", 2.5f);
}   // namespace f4m_142b55e30

// @f4 0x142b55e70
namespace f4m_142b55e70 {
// src: PC_PDB_2019 0x1429a8a20: fLODFadeOutMultObjects. One definition, two functions: its dynamic initializer 0x1429a8a20 and its atexit
// destructor 0x142b55e70.
SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects("fLODFadeOutMultObjects:LOD", 4.5f);
}   // namespace f4m_142b55e70

// @f4 0x142b55eb0
namespace f4m_142b55eb0 {
// src: PC_PDB_2019 0x1429a8a90: fLODFadeOutMultSkyCell. One definition, two functions: its dynamic initializer 0x1429a8a90 and its atexit
// destructor 0x142b55eb0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultSkyCell("fLODFadeOutMultSkyCell:LOD", 1.0f);
}   // namespace f4m_142b55eb0

// @f4 0x142b55ef0
namespace f4m_142b55ef0 {
// src: PC_PDB_2019 0x1429a8b40: fMaxPickTime. One definition, two functions: its dynamic initializer 0x1429a8b40 and its atexit
// destructor 0x142b55ef0.
SettingT<INISettingCollection> fMaxPickTime("fMaxPickTime:HAVOK", 0.003f);
}   // namespace f4m_142b55ef0

// @f4 0x142b55f30
namespace f4m_142b55f30 {
// src: PC_PDB_2019 0x1429a8bb0: fMaxPickTimeDebug. One definition, two functions: its dynamic initializer 0x1429a8bb0 and its atexit
// destructor 0x142b55f30.
SettingT<INISettingCollection> fMaxPickTimeDebug("fMaxPickTimeDebug:HAVOK", 0.06f);
}   // namespace f4m_142b55f30

// @f4 0x142b55f70
namespace f4m_142b55f70 {
// src: PC_PDB_2019 0x1429a8c20: fMaxPickTimeDebugVATS. One definition, two functions: its dynamic initializer 0x1429a8c20 and its atexit
// destructor 0x142b55f70.
SettingT<INISettingCollection> fMaxPickTimeDebugVATS("fMaxPickTimeDebugVATS:HAVOK", 0.6f);
}   // namespace f4m_142b55f70

// @f4 0x142b55fb0
namespace f4m_142b55fb0 {
// src: PC_PDB_2019 0x1429a8c90: fMaxPickTimeVATS. One definition, two functions: its dynamic initializer 0x1429a8c90 and its atexit
// destructor 0x142b55fb0.
SettingT<INISettingCollection> fMaxPickTimeVATS("fMaxPickTimeVATS:HAVOK", 0.03f);
}   // namespace f4m_142b55fb0

// @f4 0x142b55ff0
namespace f4m_142b55ff0 {
// src: PC_PDB_2019 0x1429a8d00: fMinSecondsForLoadFadeIn. One definition, two functions: its dynamic initializer 0x1429a8d00 and its atexit
// destructor 0x142b55ff0.
SettingT<INISettingCollection> fMinSecondsForLoadFadeIn("fMinSecondsForLoadFadeIn:Interface", 1.5f);
}   // namespace f4m_142b55ff0
