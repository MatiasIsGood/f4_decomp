// src/f4staging/f4blk_142aa0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa1750
namespace f4m_142aa1750 {
// src: PC_PDB_2019 0x142aa1750: hAsyncReadPriorityThreshold. One definition, two functions: its dynamic initializer 0x142aa1750 and its atexit
// destructor 0x142bdae30.
SettingT<INISettingCollection> hAsyncReadPriorityThreshold("hAsyncReadPriorityThreshold:Audio", (unsigned char)64);
}   // namespace f4m_142aa1750

// @f4 0x142aa17b0
namespace f4m_142aa17b0 {
// src: PC_PDB_2019 0x142aa17b0: iCameraPathFPS. One definition, two functions: its dynamic initializer 0x142aa17b0 and its atexit
// destructor 0x142bdae70.
SettingT<INISettingCollection> iCameraPathFPS("iFPS:CameraPath", 30);
}   // namespace f4m_142aa17b0

// @f4 0x142aa1810
namespace f4m_142aa1810 {
// src: PC_PDB_2019 0x142aa1810: iCameraPathTake. One definition, two functions: its dynamic initializer 0x142aa1810 and its atexit
// destructor 0x142bdaeb0.
SettingT<INISettingCollection> iCameraPathTake("iTake:CameraPath", 0);
}   // namespace f4m_142aa1810

// @f4 0x142aa1870
namespace f4m_142aa1870 {
// src: PC_PDB_2019 0x142aa1870: iDebugTextSubPage. One definition, two functions: its dynamic initializer 0x142aa1870 and its atexit
// destructor 0x142bdaef0.
SettingT<INISettingCollection> iDebugTextSubPage("iDebugTextSubPage:Display", 0);
}   // namespace f4m_142aa1870

// @f4 0x142aa18d0
namespace f4m_142aa18d0 {
// src: PC_PDB_2019 0x142aa18d0: iFPSClamp. One definition, two functions: its dynamic initializer 0x142aa18d0 and its atexit
// destructor 0x142bdaf30.
SettingT<INISettingCollection> iFPSClamp("iFPSClamp:General", 0);
}   // namespace f4m_142aa18d0

// @f4 0x142aa1990
namespace f4m_142aa1990 {
// src: PC_PDB_2019 0x142aa1990: iMaxDesiredParticles. One definition, two functions: its dynamic initializer 0x142aa1990 and its atexit
// destructor 0x142bdafb0.
SettingT<INIPrefSettingCollection> iMaxDesiredParticles("iMaxDesired:Particles", 750);
}   // namespace f4m_142aa1990

// @f4 0x142aa19f0
namespace f4m_142aa19f0 {
// src: PC_PDB_2019 0x142aa19f0: iMaxJobThreads. One definition, two functions: its dynamic initializer 0x142aa19f0 and its atexit
// destructor 0x142bdaff0.
SettingT<INISettingCollection> iMaxJobThreads("iMaxJobThreads:General", 32);
}   // namespace f4m_142aa19f0

// @f4 0x142aa1a50
namespace f4m_142aa1a50 {
// src: PC_PDB_2019 0x142aa1a50: iMultiplexDecompressionBufferSize. One definition, two functions: its dynamic initializer 0x142aa1a50 and its atexit
// destructor 0x142bdb030.
SettingT<INISettingCollection> iMultiplexDecompressionBufferSize("iMultiplexDecompressionBufferSize:Archive", 65536);
}   // namespace f4m_142aa1a50

// @f4 0x142aa1ab0
namespace f4m_142aa1ab0 {
// src: PC_PDB_2019 0x142aa1ab0: iPlayerFlyMountHighQueuedRefCount. One definition, two functions: its dynamic initializer 0x142aa1ab0 and its atexit
// destructor 0x142bdb070.
SettingT<INISettingCollection> iPlayerFlyMountHighQueuedRefCount("iPlayerFlyMountHighQueuedRefCount:General", 200);
}   // namespace f4m_142aa1ab0

// @f4 0x142aa1b10
namespace f4m_142aa1b10 {
// src: PC_PDB_2019 0x142aa1b10: iPreloadPlayerFlyMountPathCellsGridSize. One definition, two functions: its dynamic initializer 0x142aa1b10 and its atexit
// destructor 0x142bdb0b0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsGridSize("iPreloadPlayerFlyMountPathCellsGridSize:General", 3);
}   // namespace f4m_142aa1b10

// @f4 0x142aa1b70
namespace f4m_142aa1b70 {
// src: PC_PDB_2019 0x142aa1b70: iPreloadPlayerFlyMountPathCellsMax. One definition, two functions: its dynamic initializer 0x142aa1b70 and its atexit
// destructor 0x142bdb0f0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsMax("iPreloadPlayerFlyMountPathCellsMax:General", 6);
}   // namespace f4m_142aa1b70

// @f4 0x142aa1bd0
namespace f4m_142aa1bd0 {
// src: PC_PDB_2019 0x142aa1bd0: iRetainDirectoryStringTable. One definition, two functions: its dynamic initializer 0x142aa1bd0 and its atexit
// destructor 0x142bdb130.
SettingT<INISettingCollection> iRetainDirectoryStringTable("iRetainDirectoryStringTable:Archive", 1);
}   // namespace f4m_142aa1bd0

// @f4 0x142aa1c30
namespace f4m_142aa1c30 {
// src: PC_PDB_2019 0x142aa1c30: iRetainFilenameOffsetTable. One definition, two functions: its dynamic initializer 0x142aa1c30 and its atexit
// destructor 0x142bdb170.
SettingT<INISettingCollection> iRetainFilenameOffsetTable("iRetainFilenameOffsetTable:Archive", 1);
}   // namespace f4m_142aa1c30

// @f4 0x142aa1c90
namespace f4m_142aa1c90 {
// src: PC_PDB_2019 0x142aa1c90: iRetainFilenameStringTable. One definition, two functions: its dynamic initializer 0x142aa1c90 and its atexit
// destructor 0x142bdb1b0.
SettingT<INISettingCollection> iRetainFilenameStringTable("iRetainFilenameStringTable:Archive", 1);
}   // namespace f4m_142aa1c90

// @f4 0x142aa1d00
namespace f4m_142aa1d00 {
// src: PC_PDB_2019 0x142aa1d00: pAbortText. One definition, two functions: its dynamic initializer 0x142aa1d00 and its atexit
// destructor 0x142bdb210.
SettingT<GameSettingCollection> pAbortText("sAbortText", "Abort");
}   // namespace f4m_142aa1d00

// @f4 0x142aa1d60
namespace f4m_142aa1d60 {
// src: PC_PDB_2019 0x142aa1d60: pContinueText. One definition, two functions: its dynamic initializer 0x142aa1d60 and its atexit
// destructor 0x142bdb250.
SettingT<GameSettingCollection> pContinueText("sContinueText", "Continue Running Executable?");
}   // namespace f4m_142aa1d60

// @f4 0x142aa1dc0
namespace f4m_142aa1dc0 {
// src: PC_PDB_2019 0x142aa1dc0: pIgnoreText. One definition, two functions: its dynamic initializer 0x142aa1dc0 and its atexit
// destructor 0x142bdb290.
SettingT<GameSettingCollection> pIgnoreText("sIgnoreText", "Ignore");
}   // namespace f4m_142aa1dc0

// @f4 0x142aa1e20
namespace f4m_142aa1e20 {
// src: PC_PDB_2019 0x142aa1e20: pNoText. One definition, two functions: its dynamic initializer 0x142aa1e20 and its atexit
// destructor 0x142bdb2d0.
SettingT<GameSettingCollection> pNoText("sNoText", "No");
}   // namespace f4m_142aa1e20

// @f4 0x142aa1e80
namespace f4m_142aa1e80 {
// src: PC_PDB_2019 0x142aa1e80: pOKText. One definition, two functions: its dynamic initializer 0x142aa1e80 and its atexit
// destructor 0x142bdb310.
SettingT<GameSettingCollection> pOKText("sOKText", "OK");
}   // namespace f4m_142aa1e80

// @f4 0x142aa1ef0
namespace f4m_142aa1ef0 {
// src: PC_PDB_2019 0x142aa1ef0: pRetryText. One definition, two functions: its dynamic initializer 0x142aa1ef0 and its atexit
// destructor 0x142bdb380.
SettingT<GameSettingCollection> pRetryText("sRetryText", "Retry");
}   // namespace f4m_142aa1ef0

// @f4 0x142aa1f50
namespace f4m_142aa1f50 {
// src: PC_PDB_2019 0x142aa1f50: pYesText. One definition, two functions: its dynamic initializer 0x142aa1f50 and its atexit
// destructor 0x142bdb3c0.
SettingT<GameSettingCollection> pYesText("sYesText", "Yes");
}   // namespace f4m_142aa1f50

// @f4 0x142aa1fb0
namespace f4m_142aa1fb0 {
// src: PC_PDB_2019 0x142aa1fb0: pYesToAllText. One definition, two functions: its dynamic initializer 0x142aa1fb0 and its atexit
// destructor 0x142bdb400.
SettingT<GameSettingCollection> pYesToAllText("sYesToAllText", "Yes to All");
}   // namespace f4m_142aa1fb0
