// src/f4staging/f4blk_142a10000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a100a0
namespace f4m_142a100a0 {
// src: PC_PDB_2019 0x142a100a0: fCombatSuppressiveFireOrderChance. One definition, two functions: its dynamic initializer 0x142a100a0 and its atexit
// destructor 0x142b8f850.
SettingT<GameSettingCollection> fCombatSuppressiveFireOrderChance("fCombatSuppressiveFireOrderChance", 0.5f);
}   // namespace f4m_142a100a0

// @f4 0x142a10110
namespace f4m_142a10110 {
// src: PC_PDB_2019 0x142a10110: fCombatSuppressiveFireOrderChanceFallback. One definition, two functions: its dynamic initializer 0x142a10110 and its atexit
// destructor 0x142b8f890.
SettingT<GameSettingCollection> fCombatSuppressiveFireOrderChanceFallback("fCombatSuppressiveFireOrderChanceFallback", 1.0f);
}   // namespace f4m_142a10110

// @f4 0x142a10180
namespace f4m_142a10180 {
// src: PC_PDB_2019 0x142a10180: fCombatSuppressiveFirePathingWaitTime. One definition, two functions: its dynamic initializer 0x142a10180 and its atexit
// destructor 0x142b8f8d0.
SettingT<GameSettingCollection> fCombatSuppressiveFirePathingWaitTime("fCombatSuppressiveFirePathingWaitTime", 0.5f);
}   // namespace f4m_142a10180

// @f4 0x142a101f0
namespace f4m_142a101f0 {
// src: PC_PDB_2019 0x142a101f0: fCombatSuppressiveFireReloadCheckCoverTime. One definition, two functions: its dynamic initializer 0x142a101f0 and its atexit
// destructor 0x142b8f910.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadCheckCoverTime("fCombatSuppressiveFireReloadCheckCoverTime", 1.0f);
}   // namespace f4m_142a101f0

// @f4 0x142a10260
namespace f4m_142a10260 {
// src: PC_PDB_2019 0x142a10260: fCombatSuppressiveFireReloadCheckTime. One definition, two functions: its dynamic initializer 0x142a10260 and its atexit
// destructor 0x142b8f950.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadCheckTime("fCombatSuppressiveFireReloadCheckTime", 1.5f);
}   // namespace f4m_142a10260

// @f4 0x142a10420
namespace f4m_142a10420 {
// src: PC_PDB_2019 0x142a10420: fCombatSuppressiveFireScoreAngleMax. One definition, two functions: its dynamic initializer 0x142a10420 and its atexit
// destructor 0x142b8fa50.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreAngleMax("fCombatSuppressiveFireScoreAngleMax", 4.0f);
}   // namespace f4m_142a10420

// @f4 0x142a10730
namespace f4m_142a10730 {
// src: PC_PDB_2019 0x142a10730: fCombatTargetEngagedLastSeenDistance. One definition, two functions: its dynamic initializer 0x142a10730 and its atexit
// destructor 0x142b8fc10.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenDistance("fCombatTargetEngagedLastSeenDistance", 128.0f);
}   // namespace f4m_142a10730

// @f4 0x142a10810
namespace f4m_142a10810 {
// src: PC_PDB_2019 0x142a10810: fCombatTargetEngagedLastSeenTimeMin. One definition, two functions: its dynamic initializer 0x142a10810 and its atexit
// destructor 0x142b8fc90.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenTimeMin("fCombatTargetEngagedLastSeenTimeMin", 3.0f);
}   // namespace f4m_142a10810

// @f4 0x142a10880
namespace f4m_142a10880 {
// src: PC_PDB_2019 0x142a10880: fCombatTargetLocationAvoidNodeRadiusOffset. One definition, two functions: its dynamic initializer 0x142a10880 and its atexit
// destructor 0x142b8fcd0.
SettingT<GameSettingCollection> fCombatTargetLocationAvoidNodeRadiusOffset("fCombatTargetLocationAvoidNodeRadiusOffset", -16.0f);
}   // namespace f4m_142a10880

// @f4 0x142a10960
namespace f4m_142a10960 {
// src: PC_PDB_2019 0x142a10960: fCombatTargetLocationGoalDistanceOffsetAngle. One definition, two functions: its dynamic initializer 0x142a10960 and its atexit
// destructor 0x142b8fd50.
SettingT<GameSettingCollection> fCombatTargetLocationGoalDistanceOffsetAngle("fCombatTargetLocationGoalDistanceOffsetAngle", 120.0f);
}   // namespace f4m_142a10960

// @f4 0x142a109d0
namespace f4m_142a109d0 {
// src: PC_PDB_2019 0x142a109d0: fCombatTargetLocationMaxDistance. One definition, two functions: its dynamic initializer 0x142a109d0 and its atexit
// destructor 0x142b8fd90.
SettingT<GameSettingCollection> fCombatTargetLocationMaxDistance("fCombatTargetLocationMaxDistance", 2048.0f);
}   // namespace f4m_142a109d0

// @f4 0x142a10a40
namespace f4m_142a10a40 {
// src: PC_PDB_2019 0x142a10a40: fCombatTargetLocationMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a10a40 and its atexit
// destructor 0x142b8fdd0.
SettingT<GameSettingCollection> fCombatTargetLocationMinDistanceMult("fCombatTargetLocationMinDistanceMult", 0.67f);
}   // namespace f4m_142a10a40

// @f4 0x142a10ab0
namespace f4m_142a10ab0 {
// src: PC_PDB_2019 0x142a10ab0: fCombatTargetLocationRadiusSizeMult. One definition, two functions: its dynamic initializer 0x142a10ab0 and its atexit
// destructor 0x142b8fe10.
SettingT<GameSettingCollection> fCombatTargetLocationRadiusSizeMult("fCombatTargetLocationRadiusSizeMult", 1.25f);
}   // namespace f4m_142a10ab0

// @f4 0x142a10b20
namespace f4m_142a10b20 {
// src: PC_PDB_2019 0x142a10b20: fCombatTargetLocationRepositionAngleMult. One definition, two functions: its dynamic initializer 0x142a10b20 and its atexit
// destructor 0x142b8fe50.
SettingT<GameSettingCollection> fCombatTargetLocationRepositionAngleMult("fCombatTargetLocationRepositionAngleMult", 0.67f);
}   // namespace f4m_142a10b20

// @f4 0x142a10b90
namespace f4m_142a10b90 {
// src: PC_PDB_2019 0x142a10b90: fCombatTargetLocationWidthMax. One definition, two functions: its dynamic initializer 0x142a10b90 and its atexit
// destructor 0x142b8fe90.
SettingT<GameSettingCollection> fCombatTargetLocationWidthMax("fCombatTargetLocationWidthMax", 180.0f);
}   // namespace f4m_142a10b90

// @f4 0x142a10c00
namespace f4m_142a10c00 {
// src: PC_PDB_2019 0x142a10c00: fCombatTargetLocationWidthMin. One definition, two functions: its dynamic initializer 0x142a10c00 and its atexit
// destructor 0x142b8fed0.
SettingT<GameSettingCollection> fCombatTargetLocationWidthMin("fCombatTargetLocationWidthMin", 10.0f);
}   // namespace f4m_142a10c00

// @f4 0x142a10c70
namespace f4m_142a10c70 {
// src: PC_PDB_2019 0x142a10c70: fCombatTargetLocationWidthSizeMult. One definition, two functions: its dynamic initializer 0x142a10c70 and its atexit
// destructor 0x142b8ff10.
SettingT<GameSettingCollection> fCombatTargetLocationWidthSizeMult("fCombatTargetLocationWidthSizeMult", 2.0f);
}   // namespace f4m_142a10c70

// @f4 0x142a10dc0
namespace f4m_142a10dc0 {
// src: PC_PDB_2019 0x142a10dc0: fCombatTargetSelectorAimConeOffset. One definition, two functions: its dynamic initializer 0x142a10dc0 and its atexit
// destructor 0x142b8ffd0.
SettingT<GameSettingCollection> fCombatTargetSelectorAimConeOffset("fCombatTargetSelectorAimConeOffset", 15.0f);
}   // namespace f4m_142a10dc0

// @f4 0x142a10e30
namespace f4m_142a10e30 {
// src: PC_PDB_2019 0x142a10e30: fCombatTargetSelectorDetectionTimeLimit. One definition, two functions: its dynamic initializer 0x142a10e30 and its atexit
// destructor 0x142b90010.
SettingT<GameSettingCollection> fCombatTargetSelectorDetectionTimeLimit("fCombatTargetSelectorDetectionTimeLimit", 2.0f);
}   // namespace f4m_142a10e30
