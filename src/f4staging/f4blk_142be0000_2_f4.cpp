// src/f4staging/f4blk_142be0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be2ce0
namespace f4m_142be2ce0 {
// src: PC_PDB_2019 0x142aaa680: fDialogueCameraCollisionCheckDist. One definition, two functions: its dynamic initializer 0x142aaa680 and its atexit
// destructor 0x142be2ce0.
SettingT<INISettingCollection> fDialogueCameraCollisionCheckDist("fDialogueCameraCollisionCheckDist:Interface", 128.0f);
}   // namespace f4m_142be2ce0

// @f4 0x142be2d20
namespace f4m_142be2d20 {
// src: PC_PDB_2019 0x142aaa6f0: fDialogueCameraResumeTime. One definition, two functions: its dynamic initializer 0x142aaa6f0 and its atexit
// destructor 0x142be2d20.
SettingT<INISettingCollection> fDialogueCameraResumeTime("fDialogueCameraResumeTime:Dialogue", 1.0f);
}   // namespace f4m_142be2d20

// @f4 0x142be2d60
namespace f4m_142be2d60 {
// src: PC_PDB_2019 0x142aaa760: fDialogueRotationPitchOffset. One definition, two functions: its dynamic initializer 0x142aaa760 and its atexit
// destructor 0x142be2d60.
SettingT<INISettingCollection> fDialogueRotationPitchOffset("fDialogueRotationPitchOffset:Dialogue", 0.2f);
}   // namespace f4m_142be2d60

// @f4 0x142be2da0
namespace f4m_142be2da0 {
// src: PC_PDB_2019 0x142aaa7d0: fDialogueRotationPitchOffsetFurniture. One definition, two functions: its dynamic initializer 0x142aaa7d0 and its atexit
// destructor 0x142be2da0.
SettingT<INISettingCollection> fDialogueRotationPitchOffsetFurniture("fDialogueRotationPitchOffsetFurniture:Dialogue", 0.2f);
}   // namespace f4m_142be2da0

// @f4 0x142be2de0
namespace f4m_142be2de0 {
// src: PC_PDB_2019 0x142aaa840: fDialogueRotationSecs. One definition, two functions: its dynamic initializer 0x142aaa840 and its atexit
// destructor 0x142be2de0.
SettingT<INISettingCollection> fDialogueRotationSecs("fDialogueRotationSecs:Dialogue", 1.85f);
}   // namespace f4m_142be2de0

// @f4 0x142be2e20
namespace f4m_142be2e20 {
// src: PC_PDB_2019 0x142aaa8b0: fEncumberedReminderTimer. One definition, two functions: its dynamic initializer 0x142aaa8b0 and its atexit
// destructor 0x142be2e20.
SettingT<INISettingCollection> fEncumberedReminderTimer("fEncumberedReminderTimer:General", 30.0f);
}   // namespace f4m_142be2e20

// @f4 0x142be2ea0
namespace f4m_142be2ea0 {
// src: PC_PDB_2019 0x142aaa990: fHorseClampAngle. One definition, two functions: its dynamic initializer 0x142aaa990 and its atexit
// destructor 0x142be2ea0.
SettingT<INISettingCollection> fHorseClampAngle("fHorseClampAngle:Controls", 10.0f);
}   // namespace f4m_142be2ea0

// @f4 0x142be2ee0
namespace f4m_142be2ee0 {
// src: PC_PDB_2019 0x142aaaa00: fIronSightsFOVRotateMult. One definition, two functions: its dynamic initializer 0x142aaaa00 and its atexit
// destructor 0x142be2ee0.
SettingT<INISettingCollection> fIronSightsFOVRotateMult("fIronSightsFOVRotateMult", 1.0f);
}   // namespace f4m_142be2ee0

// @f4 0x142be2f20
namespace f4m_142be2f20 {
// src: PC_PDB_2019 0x142aaaa70: fIronSightsPitchSpeedRatio. One definition, two functions: its dynamic initializer 0x142aaaa70 and its atexit
// destructor 0x142be2f20.
SettingT<INISettingCollection> fIronSightsPitchSpeedRatio("fIronSightsPitchSpeedRatio:Controls", 0.8f);
}   // namespace f4m_142be2f20
