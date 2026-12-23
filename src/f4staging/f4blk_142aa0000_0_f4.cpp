// src/f4staging/f4blk_142aa0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa0030
namespace f4m_142aa0030 {
// src: PC_PDB_2019 0x142aa0030: bLoadMarkers. One definition, two functions: its dynamic initializer 0x142aa0030 and its atexit
// destructor 0x142bda060.
SettingT<INISettingCollection> bLoadMarkers("bLoadMarkers:Display", true);
}   // namespace f4m_142aa0030

// @f4 0x142aa0090
namespace f4m_142aa0090 {
// src: PC_PDB_2019 0x142aa0090: bMergeInstancingOnAllCombinedMeshes. One definition, two functions: its dynamic initializer 0x142aa0090 and its atexit
// destructor 0x142bda0a0.
SettingT<INISettingCollection> bMergeInstancingOnAllCombinedMeshes("bMergeInstancingOnAllCombinedMeshes:Display", false);
}   // namespace f4m_142aa0090

// @f4 0x142aa00f0
namespace f4m_142aa00f0 {
// src: PC_PDB_2019 0x142aa00f0: bMultiThreadedAccumulation. One definition, two functions: its dynamic initializer 0x142aa00f0 and its atexit
// destructor 0x142bda0e0.
SettingT<INISettingCollection> bMultiThreadedAccumulation("bMultiThreadedAccumulation:Display", true);
}   // namespace f4m_142aa00f0

// @f4 0x142aa0150
namespace f4m_142aa0150 {
// src: PC_PDB_2019 0x142aa0150: bMultiThreadedRendering. One definition, two functions: its dynamic initializer 0x142aa0150 and its atexit
// destructor 0x142bda120.
SettingT<INISettingCollection> bMultiThreadedRendering("bMultiThreadedRendering:Display", false);
}   // namespace f4m_142aa0150

// @f4 0x142aa01b0
namespace f4m_142aa01b0 {
// src: PC_PDB_2019 0x142aa01b0: bMultiThreadedRenderingDFL. One definition, two functions: its dynamic initializer 0x142aa01b0 and its atexit
// destructor 0x142bda160.
SettingT<INISettingCollection> bMultiThreadedRenderingDFL("bMultiThreadedRenderingDFL:Display", false);
}   // namespace f4m_142aa01b0

// @f4 0x142aa0210
namespace f4m_142aa0210 {
// src: PC_PDB_2019 0x142aa0210: bMultiThreadedRenderingFWD. One definition, two functions: its dynamic initializer 0x142aa0210 and its atexit
// destructor 0x142bda1a0.
SettingT<INISettingCollection> bMultiThreadedRenderingFWD("bMultiThreadedRenderingFWD:Display", false);
}   // namespace f4m_142aa0210

// @f4 0x142aa0270
namespace f4m_142aa0270 {
// src: PC_PDB_2019 0x142aa0270: bMultiThreadedRenderingPPLD. One definition, two functions: its dynamic initializer 0x142aa0270 and its atexit
// destructor 0x142bda1e0.
SettingT<INISettingCollection> bMultiThreadedRenderingPPLD("bMultiThreadedRenderingPPLD:Display", false);
}   // namespace f4m_142aa0270

// @f4 0x142aa02d0
namespace f4m_142aa02d0 {
// src: PC_PDB_2019 0x142aa02d0: bMultiThreadedRenderingPPM. One definition, two functions: its dynamic initializer 0x142aa02d0 and its atexit
// destructor 0x142bda220.
SettingT<INISettingCollection> bMultiThreadedRenderingPPM("bMultiThreadedRenderingPPM:Display", false);
}   // namespace f4m_142aa02d0

// @f4 0x142aa0330
namespace f4m_142aa0330 {
// src: PC_PDB_2019 0x142aa0330: bMultiThreadedRenderingUNP. One definition, two functions: its dynamic initializer 0x142aa0330 and its atexit
// destructor 0x142bda260.
SettingT<INISettingCollection> bMultiThreadedRenderingUNP("bMultiThreadedRenderingUNP:Display", true);
}   // namespace f4m_142aa0330

// @f4 0x142aa0390
namespace f4m_142aa0390 {
// src: PC_PDB_2019 0x142aa0390: bPauseMenuDrawOptimization. One definition, two functions: its dynamic initializer 0x142aa0390 and its atexit
// destructor 0x142bda2a0.
SettingT<INISettingCollection> bPauseMenuDrawOptimization("bPauseMenuDrawOptimization:Display", true);
}   // namespace f4m_142aa0390

// @f4 0x142aa0450
namespace f4m_142aa0450 {
// src: PC_PDB_2019 0x142aa0450: bPipboyCompanionEnabled. One definition, two functions: its dynamic initializer 0x142aa0450 and its atexit
// destructor 0x142bda320.
SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled("bPipboyCompanionEnabled:General", false);
}   // namespace f4m_142aa0450

// @f4 0x142aa04b0
namespace f4m_142aa04b0 {
// src: PC_PDB_2019 0x142aa04b0: bPreCullActors. One definition, two functions: its dynamic initializer 0x142aa04b0 and its atexit
// destructor 0x142bda360.
SettingT<INISettingCollection> bPreCullActors("bPreCullActors:General", true);
}   // namespace f4m_142aa04b0

// @f4 0x142aa0510
namespace f4m_142aa0510 {
// src: PC_PDB_2019 0x142aa0510: bPreloadPlayerFlyMountPathCells. One definition, two functions: its dynamic initializer 0x142aa0510 and its atexit
// destructor 0x142bda3a0.
SettingT<INISettingCollection> bPreloadPlayerFlyMountPathCells("bPreloadPlayerFlyMountPathCells:General", true);
}   // namespace f4m_142aa0510

// @f4 0x142aa0570
namespace f4m_142aa0570 {
// src: PC_PDB_2019 0x142aa0570: bRunVTuneTest. One definition, two functions: its dynamic initializer 0x142aa0570 and its atexit
// destructor 0x142bda3e0.
SettingT<INISettingCollection> bRunVTuneTest("bRunVTuneTest:General", false);
}   // namespace f4m_142aa0570

// @f4 0x142aa05d0
namespace f4m_142aa05d0 {
// src: PC_PDB_2019 0x142aa05d0: bShowMarkersGame. One definition, two functions: its dynamic initializer 0x142aa05d0 and its atexit
// destructor 0x142bda420.
SettingT<INISettingCollection> bShowMarkersGame("bShowMarkers:Display", false);
}   // namespace f4m_142aa05d0

// @f4 0x142aa0630
namespace f4m_142aa0630 {
// src: PC_PDB_2019 0x142aa0630: bSkipStreamInstall. One definition, two functions: its dynamic initializer 0x142aa0630 and its atexit
// destructor 0x142bda460.
SettingT<INISettingCollection> bSkipStreamInstall("bSkipStreamInstall:StreamInstall", true);
}   // namespace f4m_142aa0630

// @f4 0x142aa0690
namespace f4m_142aa0690 {
// src: PC_PDB_2019 0x142aa0690: bUseArchives. One definition, two functions: its dynamic initializer 0x142aa0690 and its atexit
// destructor 0x142bda4a0.
SettingT<INISettingCollection> bUseArchives("bUseArchives:Archive", true);
}   // namespace f4m_142aa0690

// @f4 0x142aa06f0
namespace f4m_142aa06f0 {
// src: PC_PDB_2019 0x142aa06f0: bUseBackgroundFileLoader. One definition, two functions: its dynamic initializer 0x142aa06f0 and its atexit
// destructor 0x142bda4e0.
SettingT<INISettingCollection> bUseBackgroundFileLoader("bUseBackgroundFileLoader:BackgroundLoad", false);
}   // namespace f4m_142aa06f0

// @f4 0x142aa0750
namespace f4m_142aa0750 {
// src: PC_PDB_2019 0x142aa0750: bUseHardDriveCache. One definition, two functions: its dynamic initializer 0x142aa0750 and its atexit
// destructor 0x142bda520.
SettingT<INISettingCollection> bUseHardDriveCache("bUseHardDriveCache:General", false);
}   // namespace f4m_142aa0750

// @f4 0x142aa07b0
namespace f4m_142aa07b0 {
// src: PC_PDB_2019 0x142aa07b0: bUsePlayerFlyMountCellNextCellQueue. One definition, two functions: its dynamic initializer 0x142aa07b0 and its atexit
// destructor 0x142bda560.
SettingT<INISettingCollection> bUsePlayerFlyMountCellNextCellQueue("bUsePlayerFlyMountCellNextCellQueue:General", true);
}   // namespace f4m_142aa07b0

// @f4 0x142aa0810
namespace f4m_142aa0810 {
// src: PC_PDB_2019 0x142aa0810: bUsePlayerFlyMountCellUpdateCustomGridCenter. One definition, two functions: its dynamic initializer 0x142aa0810 and its atexit
// destructor 0x142bda5a0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateCustomGridCenter("bUsePlayerFlyMountCellUpdateCustomGridCenter:General", true);
}   // namespace f4m_142aa0810

// @f4 0x142aa0870
namespace f4m_142aa0870 {
// src: PC_PDB_2019 0x142aa0870: bUsePlayerFlyMountCellUpdateLogic. One definition, two functions: its dynamic initializer 0x142aa0870 and its atexit
// destructor 0x142bda5e0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateLogic("bUsePlayerFlyMountCellUpdateLogic:General", true);
}   // namespace f4m_142aa0870

// @f4 0x142aa08d0
namespace f4m_142aa08d0 {
// src: PC_PDB_2019 0x142aa08d0: bUsePlayerFlyMountSpeedScale. One definition, two functions: its dynamic initializer 0x142aa08d0 and its atexit
// destructor 0x142bda620.
SettingT<INISettingCollection> bUsePlayerFlyMountSpeedScale("bUsePlayerFlyMountSpeedScale:General", true);
}   // namespace f4m_142aa08d0

// @f4 0x142aa0930
namespace f4m_142aa0930 {
// src: PC_PDB_2019 0x142aa0930: bUseSunbeams. One definition, two functions: its dynamic initializer 0x142aa0930 and its atexit
// destructor 0x142bda660.
SettingT<INISettingCollection> bUseSunbeams("bUseSunbeams:Display", false);
}   // namespace f4m_142aa0930

// @f4 0x142aa0990
namespace f4m_142aa0990 {
// src: PC_PDB_2019 0x142aa0990: bUseThreadedMorpher. One definition, two functions: its dynamic initializer 0x142aa0990 and its atexit
// destructor 0x142bda6a0.
SettingT<INISettingCollection> bUseThreadedMorpher("bUseThreadedMorpher:General", false);
}   // namespace f4m_142aa0990

// @f4 0x142aa09f0
namespace f4m_142aa09f0 {
// src: PC_PDB_2019 0x142aa09f0: bUseThreadedParticleSystem. One definition, two functions: its dynamic initializer 0x142aa09f0 and its atexit
// destructor 0x142bda6e0.
SettingT<INISettingCollection> bUseThreadedParticleSystem("bUseThreadedParticleSystem:General", false);
}   // namespace f4m_142aa09f0

// @f4 0x142aa0a50
namespace f4m_142aa0a50 {
// src: PC_PDB_2019 0x142aa0a50: bUseThreadedTempEffects. One definition, two functions: its dynamic initializer 0x142aa0a50 and its atexit
// destructor 0x142bda720.
SettingT<INISettingCollection> bUseThreadedTempEffects("bUseThreadedTempEffects:General", true);
}   // namespace f4m_142aa0a50

// @f4 0x142aa0ab0
namespace f4m_142aa0ab0 {
// src: PC_PDB_2019 0x142aa0ab0: bUseWindowsMessageBox. One definition, two functions: its dynamic initializer 0x142aa0ab0 and its atexit
// destructor 0x142bda760.
SettingT<INISettingCollection> bUseWindowsMessageBox("bUseWindowsMessageBox:MESSAGES", false);
}   // namespace f4m_142aa0ab0
