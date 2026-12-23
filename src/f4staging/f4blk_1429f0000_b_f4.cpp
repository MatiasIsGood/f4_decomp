// src/f4staging/f4blk_1429f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429fb110
namespace f4m_1429fb110 {
// src: PC_PDB_2019 0x1429fb110: fCombatCoveredPathCheckCoverLocationMinRange. One definition, two functions: its dynamic initializer 0x1429fb110 and its atexit
// destructor 0x142b83890.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationMinRange("fCombatCoveredPathCheckCoverLocationMinRange", 384.0f);
}   // namespace f4m_1429fb110

// @f4 0x1429fb180
namespace f4m_1429fb180 {
// src: PC_PDB_2019 0x1429fb180: fCombatCoveredPathCheckCoverLocationTime. One definition, two functions: its dynamic initializer 0x1429fb180 and its atexit
// destructor 0x142b838d0.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationTime("fCombatCoveredPathCheckCoverLocationTime", 0.25f);
}   // namespace f4m_1429fb180

// @f4 0x1429fb1f0
namespace f4m_1429fb1f0 {
// src: PC_PDB_2019 0x1429fb1f0: fCombatCoveredPathCoverSearchRadius. One definition, two functions: its dynamic initializer 0x1429fb1f0 and its atexit
// destructor 0x142b83910.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadius("fCombatCoveredPathCoverSearchRadius", 512.0f);
}   // namespace f4m_1429fb1f0

// @f4 0x1429fb260
namespace f4m_1429fb260 {
// src: PC_PDB_2019 0x1429fb260: fCombatCoveredPathCoverSearchRadiusEnd. One definition, two functions: its dynamic initializer 0x1429fb260 and its atexit
// destructor 0x142b83950.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusEnd("fCombatCoveredPathCoverSearchRadiusEnd", 128.0f);
}   // namespace f4m_1429fb260

// @f4 0x1429fb2d0
namespace f4m_1429fb2d0 {
// src: PC_PDB_2019 0x1429fb2d0: fCombatCoveredPathCoverSearchRadiusStartMax. One definition, two functions: its dynamic initializer 0x1429fb2d0 and its atexit
// destructor 0x142b83990.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMax("fCombatCoveredPathCoverSearchRadiusStartMax", 128.0f);
}   // namespace f4m_1429fb2d0

// @f4 0x1429fb340
namespace f4m_1429fb340 {
// src: PC_PDB_2019 0x1429fb340: fCombatCoveredPathCoverSearchRadiusStartMin. One definition, two functions: its dynamic initializer 0x1429fb340 and its atexit
// destructor 0x142b839d0.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMin("fCombatCoveredPathCoverSearchRadiusStartMin", 32.0f);
}   // namespace f4m_1429fb340

// @f4 0x1429fb3b0
namespace f4m_1429fb3b0 {
// src: PC_PDB_2019 0x1429fb3b0: fCombatCoveredPathCoverSearchRadiusTaperDistance. One definition, two functions: its dynamic initializer 0x1429fb3b0 and its atexit
// destructor 0x142b83a10.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusTaperDistance("fCombatCoveredPathCoverSearchRadiusTaperDistance", 768.0f);
}   // namespace f4m_1429fb3b0

// @f4 0x1429fb420
namespace f4m_1429fb420 {
// src: PC_PDB_2019 0x1429fb420: fCombatCoveredPathInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb420 and its atexit
// destructor 0x142b83a50.
SettingT<GameSettingCollection> fCombatCoveredPathInitialAdvanceDistance("fCombatCoveredPathInitialAdvanceDistance", 192.0f);
}   // namespace f4m_1429fb420

// @f4 0x1429fb490
namespace f4m_1429fb490 {
// src: PC_PDB_2019 0x1429fb490: fCombatCoveredPathInvestigateAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb490 and its atexit
// destructor 0x142b83a90.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateAdvanceDistance("fCombatCoveredPathInvestigateAdvanceDistance", 512.0f);
}   // namespace f4m_1429fb490

// @f4 0x1429fb500
namespace f4m_1429fb500 {
// src: PC_PDB_2019 0x1429fb500: fCombatCoveredPathInvestigateInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb500 and its atexit
// destructor 0x142b83ad0.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateInitialAdvanceDistance("fCombatCoveredPathInvestigateInitialAdvanceDistance", 384.0f);
}   // namespace f4m_1429fb500

// @f4 0x1429fb570
namespace f4m_1429fb570 {
// src: PC_PDB_2019 0x1429fb570: fCombatCoveredPathInvestigateStopDistance. One definition, two functions: its dynamic initializer 0x1429fb570 and its atexit
// destructor 0x142b83b10.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateStopDistance("fCombatCoveredPathInvestigateStopDistance", 64.0f);
}   // namespace f4m_1429fb570

// @f4 0x1429fb5e0
namespace f4m_1429fb5e0 {
// src: PC_PDB_2019 0x1429fb5e0: fCombatCoveredPathMinRange. One definition, two functions: its dynamic initializer 0x1429fb5e0 and its atexit
// destructor 0x142b83b50.
SettingT<GameSettingCollection> fCombatCoveredPathMinRange("fCombatCoveredPathMinRange", 1024.0f);
}   // namespace f4m_1429fb5e0

// @f4 0x1429fb650
namespace f4m_1429fb650 {
// src: PC_PDB_2019 0x1429fb650: fCombatCoveredPathPathSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429fb650 and its atexit
// destructor 0x142b83b90.
SettingT<GameSettingCollection> fCombatCoveredPathPathSearchRadiusOffset("fCombatCoveredPathPathSearchRadiusOffset", 128.0f);
}   // namespace f4m_1429fb650

// @f4 0x1429fb6c0
namespace f4m_1429fb6c0 {
// src: PC_PDB_2019 0x1429fb6c0: fCombatCoveredPathPeekTime. One definition, two functions: its dynamic initializer 0x1429fb6c0 and its atexit
// destructor 0x142b83bd0.
SettingT<GameSettingCollection> fCombatCoveredPathPeekTime("fCombatCoveredPathPeekTime", 2.0f);
}   // namespace f4m_1429fb6c0

// @f4 0x1429fb730
namespace f4m_1429fb730 {
// src: PC_PDB_2019 0x1429fb730: fCombatCoveredPathPeekWaitTime. One definition, two functions: its dynamic initializer 0x1429fb730 and its atexit
// destructor 0x142b83c10.
SettingT<GameSettingCollection> fCombatCoveredPathPeekWaitTime("fCombatCoveredPathPeekWaitTime", 0.0f);
}   // namespace f4m_1429fb730

// @f4 0x1429fb7a0
namespace f4m_1429fb7a0 {
// src: PC_PDB_2019 0x1429fb7a0: fCombatCoveredPathSearchEndDistance. One definition, two functions: its dynamic initializer 0x1429fb7a0 and its atexit
// destructor 0x142b83c50.
SettingT<GameSettingCollection> fCombatCoveredPathSearchEndDistance("fCombatCoveredPathSearchEndDistance", 64.0f);
}   // namespace f4m_1429fb7a0

// @f4 0x1429fb810
namespace f4m_1429fb810 {
// src: PC_PDB_2019 0x1429fb810: fCombatCoveredPathSearchMinDistance. One definition, two functions: its dynamic initializer 0x1429fb810 and its atexit
// destructor 0x142b83c90.
SettingT<GameSettingCollection> fCombatCoveredPathSearchMinDistance("fCombatCoveredPathSearchMinDistance", 32.0f);
}   // namespace f4m_1429fb810

// @f4 0x1429fb880
namespace f4m_1429fb880 {
// src: PC_PDB_2019 0x1429fb880: fCombatCoveredPathSearchStartDistance. One definition, two functions: its dynamic initializer 0x1429fb880 and its atexit
// destructor 0x142b83cd0.
SettingT<GameSettingCollection> fCombatCoveredPathSearchStartDistance("fCombatCoveredPathSearchStartDistance", 128.0f);
}   // namespace f4m_1429fb880

// @f4 0x1429fb8f0
namespace f4m_1429fb8f0 {
// src: PC_PDB_2019 0x1429fb8f0: fCombatCoveredPathStopDistance. One definition, two functions: its dynamic initializer 0x1429fb8f0 and its atexit
// destructor 0x142b83d10.
SettingT<GameSettingCollection> fCombatCoveredPathStopDistance("fCombatCoveredPathStopDistance", 256.0f);
}   // namespace f4m_1429fb8f0

// @f4 0x1429fb960
namespace f4m_1429fb960 {
// src: PC_PDB_2019 0x1429fb960: fCombatCoveredPathStopUnknownDistance. One definition, two functions: its dynamic initializer 0x1429fb960 and its atexit
// destructor 0x142b83d50.
SettingT<GameSettingCollection> fCombatCoveredPathStopUnknownDistance("fCombatCoveredPathStopUnknownDistance", 128.0f);
}   // namespace f4m_1429fb960

// @f4 0x1429fb9d0
namespace f4m_1429fb9d0 {
// src: PC_PDB_2019 0x1429fb9d0: fCombatCoveredPathSuppressiveFireScoreThreatDistance. One definition, two functions: its dynamic initializer 0x1429fb9d0 and its atexit
// destructor 0x142b83d90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireScoreThreatDistance("fCombatCoveredPathSuppressiveFireScoreThreatDistance", 8192.0f);
}   // namespace f4m_1429fb9d0

// @f4 0x1429fba40
namespace f4m_1429fba40 {
// src: PC_PDB_2019 0x1429fba40: fCombatCoveredPathSuppressiveFireSuppressorAimAngle. One definition, two functions: its dynamic initializer 0x1429fba40 and its atexit
// destructor 0x142b83dd0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorAimAngle("fCombatCoveredPathSuppressiveFireSuppressorAimAngle", 30.0f);
}   // namespace f4m_1429fba40

// @f4 0x1429fbab0
namespace f4m_1429fbab0 {
// src: PC_PDB_2019 0x1429fbab0: fCombatCoveredPathSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fbab0 and its atexit
// destructor 0x142b83e10.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorDistance("fCombatCoveredPathSuppressiveFireSuppressorDistance", 1024.0f);
}   // namespace f4m_1429fbab0

// @f4 0x1429fbb20
namespace f4m_1429fbb20 {
// src: PC_PDB_2019 0x1429fbb20: fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle. One definition, two functions: its dynamic initializer 0x1429fbb20 and its atexit
// destructor 0x142b83e50.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle("fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle", 45.0f);
}   // namespace f4m_1429fbb20

// @f4 0x1429fbb90
namespace f4m_1429fbb90 {
// src: PC_PDB_2019 0x1429fbb90: fCombatCoveredPathSuppressiveFireSuppressorTimeLimit. One definition, two functions: its dynamic initializer 0x1429fbb90 and its atexit
// destructor 0x142b83e90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorTimeLimit("fCombatCoveredPathSuppressiveFireSuppressorTimeLimit", 5.0f);
}   // namespace f4m_1429fbb90

// @f4 0x1429fbc00
namespace f4m_1429fbc00 {
// src: PC_PDB_2019 0x1429fbc00: fCombatCoveredPathSuppressiveFireThreatDistance. One definition, two functions: its dynamic initializer 0x1429fbc00 and its atexit
// destructor 0x142b83ed0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireThreatDistance("fCombatCoveredPathSuppressiveFireThreatDistance", 1024.0f);
}   // namespace f4m_1429fbc00

// @f4 0x1429fbc70
namespace f4m_1429fbc70 {
// src: PC_PDB_2019 0x1429fbc70: fCombatCoveredPathThreatLocationAngleThreshold. One definition, two functions: its dynamic initializer 0x1429fbc70 and its atexit
// destructor 0x142b83f10.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationAngleThreshold("fCombatCoveredPathThreatLocationAngleThreshold", 30.0f);
}   // namespace f4m_1429fbc70

// @f4 0x1429fbce0
namespace f4m_1429fbce0 {
// src: PC_PDB_2019 0x1429fbce0: fCombatCoveredPathThreatLocationOffsetMax. One definition, two functions: its dynamic initializer 0x1429fbce0 and its atexit
// destructor 0x142b83f50.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMax("fCombatCoveredPathThreatLocationOffsetMax", 1024.0f);
}   // namespace f4m_1429fbce0

// @f4 0x1429fbd50
namespace f4m_1429fbd50 {
// src: PC_PDB_2019 0x1429fbd50: fCombatCoveredPathThreatLocationOffsetMin. One definition, two functions: its dynamic initializer 0x1429fbd50 and its atexit
// destructor 0x142b83f90.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMin("fCombatCoveredPathThreatLocationOffsetMin", 64.0f);
}   // namespace f4m_1429fbd50

// @f4 0x1429fbdc0
namespace f4m_1429fbdc0 {
// src: PC_PDB_2019 0x1429fbdc0: fCombatCoveredPathUpdatePathDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbdc0 and its atexit
// destructor 0x142b83fd0.
SettingT<GameSettingCollection> fCombatCoveredPathUpdatePathDistanceThreshold("fCombatCoveredPathUpdatePathDistanceThreshold", 1536.0f);
}   // namespace f4m_1429fbdc0

// @f4 0x1429fbe30
namespace f4m_1429fbe30 {
// src: PC_PDB_2019 0x1429fbe30: fCombatCoveredPathUpdateStartDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbe30 and its atexit
// destructor 0x142b84010.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateStartDistanceThreshold("fCombatCoveredPathUpdateStartDistanceThreshold", 32.0f);
}   // namespace f4m_1429fbe30

// @f4 0x1429fbea0
namespace f4m_1429fbea0 {
// src: PC_PDB_2019 0x1429fbea0: fCombatCoveredPathUpdateTime. One definition, two functions: its dynamic initializer 0x1429fbea0 and its atexit
// destructor 0x142b84050.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateTime("fCombatCoveredPathUpdateTime", 0.25f);
}   // namespace f4m_1429fbea0

// @f4 0x1429fbf10
namespace f4m_1429fbf10 {
// src: PC_PDB_2019 0x1429fbf10: fCombatCoveredPathWaitTime. One definition, two functions: its dynamic initializer 0x1429fbf10 and its atexit
// destructor 0x142b84090.
SettingT<GameSettingCollection> fCombatCoveredPathWaitTime("fCombatCoveredPathWaitTime", 1.0f);
}   // namespace f4m_1429fbf10

// @f4 0x1429fbf80
namespace f4m_1429fbf80 {
// src: PC_PDB_2019 0x1429fbf80: fCombatCrouchChanceMax. One definition, two functions: its dynamic initializer 0x1429fbf80 and its atexit
// destructor 0x142b840d0.
SettingT<GameSettingCollection> fCombatCrouchChanceMax("fCombatCrouchChanceMax", 1.0f);
}   // namespace f4m_1429fbf80

// @f4 0x1429fbff0
namespace f4m_1429fbff0 {
// src: PC_PDB_2019 0x1429fbff0: fCombatCrouchChanceMin. One definition, two functions: its dynamic initializer 0x1429fbff0 and its atexit
// destructor 0x142b84110.
SettingT<GameSettingCollection> fCombatCrouchChanceMin("fCombatCrouchChanceMin", 0.0f);
}   // namespace f4m_1429fbff0
