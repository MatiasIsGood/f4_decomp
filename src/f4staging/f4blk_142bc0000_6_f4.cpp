// src/f4staging/f4blk_142bc0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bc68f0
namespace f4m_142bc68f0 {
// src: PC_PDB_2019 0x142a74c40: bUseFuzzyPicking. One definition, two functions: its dynamic initializer 0x142a74c40 and its atexit
// destructor 0x142bc68f0.
SettingT<INISettingCollection> bUseFuzzyPicking("bUseFuzzyPicking:Interface", true);
}   // namespace f4m_142bc68f0

// @f4 0x142bc6930
namespace f4m_142bc6930 {
// src: PC_PDB_2019 0x142a74ca0: f3rdPersonCameraBoneHeightMult_G. One definition, two functions: its dynamic initializer 0x142a74ca0 and its atexit
// destructor 0x142bc6930.
SettingT<INISettingCollection> f3rdPersonCameraBoneHeightMult_G("f3rdPersonCameraBoneHeightMult:Interface", 3.0f);
}   // namespace f4m_142bc6930

// @f4 0x142bc6970
namespace f4m_142bc6970 {
// src: PC_PDB_2019 0x142a74d10: f3rdPersonCameraPickBoost_G. One definition, two functions: its dynamic initializer 0x142a74d10 and its atexit
// destructor 0x142bc6970.
SettingT<INISettingCollection> f3rdPersonCameraPickBoost_G("f3rdPersonCameraPickBoost:Interface", 20.0f);
}   // namespace f4m_142bc6970

// @f4 0x142bc69b0
namespace f4m_142bc69b0 {
// src: PC_PDB_2019 0x142a74d80: fActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74d80 and its atexit
// destructor 0x142bc69b0.
SettingT<INISettingCollection> fActivatePickLength_G("fActivatePickLength:Interface", 180.0f);
}   // namespace f4m_142bc69b0

// @f4 0x142bc69f0
namespace f4m_142bc69f0 {
// src: PC_PDB_2019 0x142a74df0: fActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74df0 and its atexit
// destructor 0x142bc69f0.
SettingT<INISettingCollection> fActivatePickRadius_G("fActivatePickRadius:Interface", 16.0f);
}   // namespace f4m_142bc69f0

// @f4 0x142bc6a30
namespace f4m_142bc6a30 {
// src: PC_PDB_2019 0x142a74e80: fCommandActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74e80 and its atexit
// destructor 0x142bc6a30.
SettingT<INISettingCollection> fCommandActivatePickRadius_G("fCommandActivatePickRadius:Interface", 32.0f);
}   // namespace f4m_142bc6a30

// @f4 0x142bc6a70
namespace f4m_142bc6a70 {
// src: PC_PDB_2019 0x142a74ef0: fLargeActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74ef0 and its atexit
// destructor 0x142bc6a70.
SettingT<INISettingCollection> fLargeActivatePickLength_G("fLargeActivatePickLength_G:Interface", 500.0f);
}   // namespace f4m_142bc6a70

// @f4 0x142bc6b30
namespace f4m_142bc6b30 {
// src: PC_PDB_2019 0x142a750f0: fTeammateCommandMenuDegrees. One definition, two functions: its dynamic initializer 0x142a750f0 and its atexit
// destructor 0x142bc6b30.
SettingT<INISettingCollection> fTeammateCommandMenuDegrees("fTeammateCommandMenuDegrees:Combat", 16.0f);
}   // namespace f4m_142bc6b30

// @f4 0x142bc6b70
namespace f4m_142bc6b70 {
// src: PC_PDB_2019 0x142a75160: iMaxViewCasterPicksFuzzy. One definition, two functions: its dynamic initializer 0x142a75160 and its atexit
// destructor 0x142bc6b70.
SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy("iMaxViewCasterPicksFuzzy:Interface", 5);
}   // namespace f4m_142bc6b70

// @f4 0x142bc6bb0
namespace f4m_142bc6bb0 {
// src: PC_PDB_2019 0x142a751c0: iMaxViewCasterPicksGamebryo. One definition, two functions: its dynamic initializer 0x142a751c0 and its atexit
// destructor 0x142bc6bb0.
SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo("iMaxViewCasterPicksGamebryo:Interface", 10);
}   // namespace f4m_142bc6bb0

// @f4 0x142bc6bf0
namespace f4m_142bc6bf0 {
// src: PC_PDB_2019 0x142a75220: iMaxViewCasterPicksHavok. One definition, two functions: its dynamic initializer 0x142a75220 and its atexit
// destructor 0x142bc6bf0.
SettingT<INISettingCollection> iMaxViewCasterPicksHavok("iMaxViewCasterPicksHavok:Interface", 10);
}   // namespace f4m_142bc6bf0

// @f4 0x142bc6cd0
namespace f4m_142bc6cd0 {
// src: PC_PDB_2019 0x142a75550: fUIBackgroundModel_TranslateX. One definition, two functions: its dynamic initializer 0x142a75550 and its atexit
// destructor 0x142bc6cd0.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateX("fUIBackgroundModel_TranslateX:Interface", 0.0f);
}   // namespace f4m_142bc6cd0

// @f4 0x142bc6d10
namespace f4m_142bc6d10 {
// src: PC_PDB_2019 0x142a755c0: fUIBackgroundModel_TranslateY. One definition, two functions: its dynamic initializer 0x142a755c0 and its atexit
// destructor 0x142bc6d10.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateY("fUIBackgroundModel_TranslateY:Interface", 475.0f);
}   // namespace f4m_142bc6d10

// @f4 0x142bc6d50
namespace f4m_142bc6d50 {
// src: PC_PDB_2019 0x142a75630: fUIBackgroundModel_TranslateZ. One definition, two functions: its dynamic initializer 0x142a75630 and its atexit
// destructor 0x142bc6d50.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateZ("fUIBackgroundModel_TranslateZ:Interface", 0.0f);
}   // namespace f4m_142bc6d50

// @f4 0x142bc6d90
namespace f4m_142bc6d90 {
// src: PC_PDB_2019 0x142a756f0: fSecsBeforeIdle. One definition, two functions: its dynamic initializer 0x142a756f0 and its atexit
// destructor 0x142bc6d90.
SettingT<INISettingCollection> fSecsBeforeIdle("fSecsBeforeIdle:General", 120.0f);
}   // namespace f4m_142bc6d90
