// src/f4staging/f4blk_1429c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c3270
namespace f4m_1429c3270 {
// src: PC_PDB_2019 0x1429c3270: iMaxArrowsInQuiver. One definition, two functions: its dynamic initializer 0x1429c3270 and its atexit
// destructor 0x142b63ba0.
SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);
}   // namespace f4m_1429c3270

// @f4 0x1429c3390
namespace f4m_1429c3390 {
// src: PC_PDB_2019 0x1429c3390: fEffectShaderFillEdgeMinFadeRate. One definition, two functions: its dynamic initializer 0x1429c3390 and its atexit
// destructor 0x142b63c80.
SettingT<GameSettingCollection> fEffectShaderFillEdgeMinFadeRate("fEffectShaderFillEdgeMinFadeRate", 0.05f);
}   // namespace f4m_1429c3390

// @f4 0x1429c3b00
namespace f4m_1429c3b00 {
// src: PC_PDB_2019 0x1429c3b00: bShowFurnitureEntryMarker. One definition, two functions: its dynamic initializer 0x1429c3b00 and its atexit
// destructor 0x142b63f80.
SettingT<INISettingCollection> bShowFurnitureEntryMarker("bShowFurnitureEntryMarkers:AI", true);
}   // namespace f4m_1429c3b00

// @f4 0x1429c3b60
namespace f4m_1429c3b60 {
// src: PC_PDB_2019 0x1429c3b60: bShowFurnitureExitMarker. One definition, two functions: its dynamic initializer 0x1429c3b60 and its atexit
// destructor 0x142b63fc0.
SettingT<INISettingCollection> bShowFurnitureExitMarker("bShowFurnitureExitMarkers:AI", true);
}   // namespace f4m_1429c3b60

// @f4 0x1429c3bc0
namespace f4m_1429c3bc0 {
// src: PC_PDB_2019 0x1429c3bc0: bSkipFurnitureMarkerVisualization. One definition, two functions: its dynamic initializer 0x1429c3bc0 and its atexit
// destructor 0x142b64000.
SettingT<INISettingCollection> bSkipFurnitureMarkerVisualization("bSkipFurnitureMarkerVisualization", false);
}   // namespace f4m_1429c3bc0
