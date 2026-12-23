// src/f4staging/f4blk_142a80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a810e0
namespace f4m_142a810e0 {
// src: PC_PDB_2019 0x142a810e0: bAccumulateInstantDamage. One definition, two functions: its dynamic initializer 0x142a810e0 and its atexit
// destructor 0x142bcae00.
SettingT<INISettingCollection> bAccumulateInstantDamage("bAccumulateInstantDamage:Interface", false);
}   // namespace f4m_142a810e0

// @f4 0x142a81230
namespace f4m_142a81230 {
// src: PC_PDB_2019 0x142a81230: uInstantRadiationDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a81230 and its atexit
// destructor 0x142bcae80.
SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS("uInstantRadiationDisplayDurationMS:Interface", 1000u);
}   // namespace f4m_142a81230

// @f4 0x142a81290
namespace f4m_142a81290 {
// src: PC_PDB_2019 0x142a81290: uRadRadiationSoundFadeMS. One definition, two functions: its dynamic initializer 0x142a81290 and its atexit
// destructor 0x142bcaec0.
SettingT<INISettingCollection> uRadRadiationSoundFadeMS("uRadRadiationSoundFadeMS:Interface", 250u);
}   // namespace f4m_142a81290

// @f4 0x142a812f0
namespace f4m_142a812f0 {
// src: PC_PDB_2019 0x142a812f0: uRadWarningDisplayTimeMS. One definition, two functions: its dynamic initializer 0x142a812f0 and its atexit
// destructor 0x142bcaf00.
SettingT<INISettingCollection> uRadWarningDisplayTimeMS("uRadWarningDisplayTimeMS:Interface", 1000u);
}   // namespace f4m_142a812f0

// @f4 0x142a81350
namespace f4m_142a81350 {
// src: PC_PDB_2019 0x142a81350: uRadiationSoundDurationMS. One definition, two functions: its dynamic initializer 0x142a81350 and its atexit
// destructor 0x142bcaf40.
SettingT<INISettingCollection> uRadiationSoundDurationMS("uRadiationSoundDurationMS:Interface", 2000u);
}   // namespace f4m_142a81350

// @f4 0x142a81840
namespace f4m_142a81840 {
// src: PC_PDB_2019 0x142a81840: uMaxSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a81840 and its atexit
// destructor 0x142bcb1a0.
SettingT<INISettingCollection> uMaxSubtitleFontSize("uMaxSubtitleFontSize:Interface", 21u);
}   // namespace f4m_142a81840

// @f4 0x142a818a0
namespace f4m_142a818a0 {
// src: PC_PDB_2019 0x142a818a0: uMidSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a818a0 and its atexit
// destructor 0x142bcb1e0.
SettingT<INISettingCollection> uMidSubtitleFontSize("uMidSubtitleFontSize:Interface", 21u);
}   // namespace f4m_142a818a0

// @f4 0x142a81900
namespace f4m_142a81900 {
// src: PC_PDB_2019 0x142a81900: uMinSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a81900 and its atexit
// destructor 0x142bcb220.
SettingT<INISettingCollection> uMinSubtitleFontSize("uMinSubtitleFontSize:Interface", 12u);
}   // namespace f4m_142a81900

// @f4 0x142a81960
namespace f4m_142a81960 {
// src: PC_PDB_2019 0x142a81960: uSubtitleB. One definition, two functions: its dynamic initializer 0x142a81960 and its atexit
// destructor 0x142bcb260.
SettingT<INISettingCollection> uSubtitleB("uSubtitleB:Interface", 187u);
}   // namespace f4m_142a81960

// @f4 0x142a819c0
namespace f4m_142a819c0 {
// src: PC_PDB_2019 0x142a819c0: uSubtitleG. One definition, two functions: its dynamic initializer 0x142a819c0 and its atexit
// destructor 0x142bcb2a0.
SettingT<INISettingCollection> uSubtitleG("uSubtitleG:Interface", 187u);
}   // namespace f4m_142a819c0

// @f4 0x142a81a20
namespace f4m_142a81a20 {
// src: PC_PDB_2019 0x142a81a20: uSubtitleR. One definition, two functions: its dynamic initializer 0x142a81a20 and its atexit
// destructor 0x142bcb2e0.
SettingT<INISettingCollection> uSubtitleR("uSubtitleR:Interface", 187u);
}   // namespace f4m_142a81a20

// @f4 0x142a81c20
namespace f4m_142a81c20 {
// src: PC_PDB_2019 0x142a81c20: iEnemyHealthDisplayAngle. One definition, two functions: its dynamic initializer 0x142a81c20 and its atexit
// destructor 0x142bcb3c0.
SettingT<GameSettingCollection> iEnemyHealthDisplayAngle("iEnemyHealthDisplayAngle:Interface", 90);
}   // namespace f4m_142a81c20

// @f4 0x142a81c80
namespace f4m_142a81c80 {
// src: PC_PDB_2019 0x142a81c80: iEnemyHealthDisplayTime. One definition, two functions: its dynamic initializer 0x142a81c80 and its atexit
// destructor 0x142bcb400.
SettingT<GameSettingCollection> iEnemyHealthDisplayTime("iEnemyHealthDisplayTime:Interface", 2000);
}   // namespace f4m_142a81c80
