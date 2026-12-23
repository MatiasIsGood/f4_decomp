// src/f4staging/f4blk_142a80000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a85020
namespace f4m_142a85020 {
// src: PC_PDB_2019 0x142a85020: fLooksMenuDirectionRepeatRateLong. One definition, two functions: its dynamic initializer 0x142a85020 and its atexit
// destructor 0x142bcccb0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateLong("fLooksMenuDirectionRepeatRateLong:Interface", 0.2f);
}   // namespace f4m_142a85020

// @f4 0x142a85090
namespace f4m_142a85090 {
// src: PC_PDB_2019 0x142a85090: fLooksMenuDirectionRepeatRateShort. One definition, two functions: its dynamic initializer 0x142a85090 and its atexit
// destructor 0x142bcccf0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateShort("fLooksMenuDirectionRepeatRateShort:Interface", 0.05f);
}   // namespace f4m_142a85090

// @f4 0x142a85100
namespace f4m_142a85100 {
// src: PC_PDB_2019 0x142a85100: fLooksMenuHeadMousePitchScale. One definition, two functions: its dynamic initializer 0x142a85100 and its atexit
// destructor 0x142bccd30.
SettingT<INISettingCollection> fLooksMenuHeadMousePitchScale("fLooksMenuHeadMousePitchScale:Interface", 0.11f);
}   // namespace f4m_142a85100

// @f4 0x142a85170
namespace f4m_142a85170 {
// src: PC_PDB_2019 0x142a85170: fLooksMenuHeadMouseSculptScale. One definition, two functions: its dynamic initializer 0x142a85170 and its atexit
// destructor 0x142bccd70.
SettingT<INISettingCollection> fLooksMenuHeadMouseSculptScale("fLooksMenuHeadMouseSculptScale:Interface", 0.1f);
}   // namespace f4m_142a85170

// @f4 0x142a851e0
namespace f4m_142a851e0 {
// src: PC_PDB_2019 0x142a851e0: fLooksMenuHeadMouseYawScale. One definition, two functions: its dynamic initializer 0x142a851e0 and its atexit
// destructor 0x142bccdb0.
SettingT<INISettingCollection> fLooksMenuHeadMouseYawScale("fLooksMenuHeadMouseYawScale:Interface", 0.11f);
}   // namespace f4m_142a851e0

// @f4 0x142a85250
namespace f4m_142a85250 {
// src: PC_PDB_2019 0x142a85250: fLooksMenuHeadTrackPitchMax. One definition, two functions: its dynamic initializer 0x142a85250 and its atexit
// destructor 0x142bccdf0.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMax("fLooksMenuHeadTrackPitchMax:Interface", 30.0f);
}   // namespace f4m_142a85250

// @f4 0x142a852c0
namespace f4m_142a852c0 {
// src: PC_PDB_2019 0x142a852c0: fLooksMenuHeadTrackPitchMin. One definition, two functions: its dynamic initializer 0x142a852c0 and its atexit
// destructor 0x142bcce30.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMin("fLooksMenuHeadTrackPitchMin:Interface", -30.0f);
}   // namespace f4m_142a852c0

// @f4 0x142a85330
namespace f4m_142a85330 {
// src: PC_PDB_2019 0x142a85330: fLooksMenuHeadTrackPitchScale. One definition, two functions: its dynamic initializer 0x142a85330 and its atexit
// destructor 0x142bcce70.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchScale("fLooksMenuHeadTrackPitchScale:Interface", 70.0f);
}   // namespace f4m_142a85330

// @f4 0x142a854f0
namespace f4m_142a854f0 {
// src: PC_PDB_2019 0x142a854f0: fLooksMenuLookAtHeadOnGain. One definition, two functions: its dynamic initializer 0x142a854f0 and its atexit
// destructor 0x142bccf70.
SettingT<INISettingCollection> fLooksMenuLookAtHeadOnGain("fLooksMenuLookAtHeadOnGain:Interface", 0.1f);
}   // namespace f4m_142a854f0

// @f4 0x142a85b40
namespace f4m_142a85b40 {
// src: PC_PDB_2019 0x142a85b40: fSteamPollDuration. One definition, two functions: its dynamic initializer 0x142a85b40 and its atexit
// destructor 0x142bcd550.
SettingT<INISettingCollection> fSteamPollDuration("fSteamPollDuration:Bethesda.net", 90.0f);
}   // namespace f4m_142a85b40
