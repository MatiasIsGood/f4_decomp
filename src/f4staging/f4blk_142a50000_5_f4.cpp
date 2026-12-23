// src/f4staging/f4blk_142a50000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a55d80
namespace f4m_142a55d80 {
// src: PC_PDB_2019 0x142a55d80: iEnumRefsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55d80 and its atexit
// destructor 0x142bb8290.
SettingT<INISettingCollection> iEnumRefsAllowedPerFrame("iEnumRefsAllowedPerFrame:General", 1);
}   // namespace f4m_142a55d80

// @f4 0x142a55de0
namespace f4m_142a55de0 {
// src: PC_PDB_2019 0x142a55de0: iMaxPathRequestsPerFrameTracked. One definition, two functions: its dynamic initializer 0x142a55de0 and its atexit
// destructor 0x142bb82d0.
SettingT<INISettingCollection> iMaxPathRequestsPerFrameTracked("iMaxPathRequestsPerFrameTracked:Pathfinding", 32);
}   // namespace f4m_142a55de0

// @f4 0x142a55e40
namespace f4m_142a55e40 {
// src: PC_PDB_2019 0x142a55e40: iPathRequestsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55e40 and its atexit
// destructor 0x142bb8310.
SettingT<INISettingCollection> iPathRequestsAllowedPerFrame("iPathRequestsAllowedPerFrame:Pathfinding", 2);
}   // namespace f4m_142a55e40

// @f4 0x142a55ea0
namespace f4m_142a55ea0 {
// src: PC_PDB_2019 0x142a55ea0: iUpdateDetectionsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55ea0 and its atexit
// destructor 0x142bb8350.
SettingT<INISettingCollection> iUpdateDetectionsAllowedPerFrame("iUpdateDetectionsAllowedPerFrame:General", 100);
}   // namespace f4m_142a55ea0
