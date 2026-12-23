// src/f4staging/f4blk_142a20000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a212a0
namespace f4m_142a212a0 {
// src: PC_PDB_2019 0x142a212a0: fPerkGrenadeTrajectorySplineSegmentLength. One definition, two functions: its dynamic initializer 0x142a212a0 and its atexit
// destructor 0x142b99370.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLength("fPerkGrenadeTrajectorySplineSegmentLength", 1.0f);
}   // namespace f4m_142a212a0

// @f4 0x142a21310
namespace f4m_142a21310 {
// src: PC_PDB_2019 0x142a21310: fPerkGrenadeTrajectorySplineSegmentLengthMult. One definition, two functions: its dynamic initializer 0x142a21310 and its atexit
// destructor 0x142b993b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLengthMult("fPerkGrenadeTrajectorySplineSegmentLengthMult", 1.1f);
}   // namespace f4m_142a21310

// @f4 0x142a21690
namespace f4m_142a21690 {
// src: PC_PDB_2019 0x142a21690: fPerkLightArmorMasterRatingMult. One definition, two functions: its dynamic initializer 0x142a21690 and its atexit
// destructor 0x142b995b0.
SettingT<GameSettingCollection> fPerkLightArmorMasterRatingMult("fPerkLightArmorMasterRatingMult", 1.5f);
}   // namespace f4m_142a21690

// @f4 0x142a21700
namespace f4m_142a21700 {
// src: PC_PDB_2019 0x142a21700: fPhysicalArmorBase. One definition, two functions: its dynamic initializer 0x142a21700 and its atexit
// destructor 0x142b995f0.
SettingT<GameSettingCollection> fPhysicalArmorBase("fPhysicalArmorBase", 0.0f);
}   // namespace f4m_142a21700
