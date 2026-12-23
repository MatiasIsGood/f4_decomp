// src/f4staging/f4blk_142a50000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a5b170
namespace f4m_142a5b170 {
// src: PC_PDB_2019 0x142a5b170: bEndOfPathTracksTargetWhenTargetNotFollowingPathS. One definition, two functions: its dynamic initializer 0x142a5b170 and its atexit
// destructor 0x142bba300.
SettingT<INISettingCollection> bEndOfPathTracksTargetWhenTargetNotFollowingPathS("bEndOfPathTracksTargetWhenTargetNotFollowingPath:AI", false);
}   // namespace f4m_142a5b170

// @f4 0x142a5b1d0
namespace f4m_142a5b1d0 {
// src: PC_PDB_2019 0x142a5b1d0: bUseTargetNotFollowingPathBehaviorS. One definition, two functions: its dynamic initializer 0x142a5b1d0 and its atexit
// destructor 0x142bba340.
SettingT<INISettingCollection> bUseTargetNotFollowingPathBehaviorS("bUseTargetNotFollowingPathBehavior:AI", true);
}   // namespace f4m_142a5b1d0

// @f4 0x142a5bb00
namespace f4m_142a5bb00 {
// src: PC_PDB_2019 0x142a5bb00: uFollowingCompanionFailsBeforeWarpAttempt. One definition, two functions: its dynamic initializer 0x142a5bb00 and its atexit
// destructor 0x142bba600.
SettingT<INISettingCollection> uFollowingCompanionFailsBeforeWarpAttempt("uFollowingCompanionFailsBeforeWarpAttempt", 20u);
}   // namespace f4m_142a5bb00
