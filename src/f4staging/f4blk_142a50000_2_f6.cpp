// src/f4staging/f4blk_142a50000_2_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a52530
namespace f4m_142a52530 {
// src: PC_PDB_2019 0x142a52530: fEyeLeftRightMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52530 and its atexit
// destructor 0x142bb6810.
SettingT<GameSettingCollection> fEyeLeftRightMaximumAngleDegrees("fEyeLeftRightMaximumAngleDegrees", 45.0f);
}   // namespace f4m_142a52530

// @f4 0x142a52760
namespace f4m_142a52760 {
// src: PC_PDB_2019 0x142a52760: fEyeMaxTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52760 and its atexit
// destructor 0x142bb6950.
SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade("fEyeMaxTimeOnTargetBeforeSaccade", 2.0f);
}   // namespace f4m_142a52760

// @f4 0x142a527d0
namespace f4m_142a527d0 {
// src: PC_PDB_2019 0x142a527d0: fEyeMinTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a527d0 and its atexit
// destructor 0x142bb6990.
SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition("fEyeMinTimeOnSaccadeBeforeTransition", 0.6f);
}   // namespace f4m_142a527d0

// @f4 0x142a528b0
namespace f4m_142a528b0 {
// src: PC_PDB_2019 0x142a528b0: fEyeProjectionDistance. One definition, two functions: its dynamic initializer 0x142a528b0 and its atexit
// destructor 0x142bb6a10.
SettingT<GameSettingCollection> fEyeProjectionDistance("fEyeProjectionDistance", 300.0f);
}   // namespace f4m_142a528b0

// @f4 0x142a52a70
namespace f4m_142a52a70 {
// src: PC_PDB_2019 0x142a52a70: fEyeUpDownOffsetAtNeutralTexCoords. One definition, two functions: its dynamic initializer 0x142a52a70 and its atexit
// destructor 0x142bb6b10.
SettingT<GameSettingCollection> fEyeUpDownOffsetAtNeutralTexCoords("fEyeUpDownOffsetAtNeutralTexCoords", 0.0f);
}   // namespace f4m_142a52a70

// @f4 0x142a52ae0
namespace f4m_142a52ae0 {
// src: PC_PDB_2019 0x142a52ae0: fEyeUpMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52ae0 and its atexit
// destructor 0x142bb6b50.
SettingT<GameSettingCollection> fEyeUpMaximumAngleDegrees("fEyeUpMaximumAngleDegrees", 20.0f);
}   // namespace f4m_142a52ae0

// @f4 0x142a52bc0
namespace f4m_142a52bc0 {
// src: PC_PDB_2019 0x142a52bc0: fEyeUpMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52bc0 and its atexit
// destructor 0x142bb6bd0.
SettingT<GameSettingCollection> fEyeUpMaximumTexCoordOffset("fEyeUpMaximumTexCoordOffset", 0.08f);
}   // namespace f4m_142a52bc0
