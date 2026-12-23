// src/f4staging/f4blk_142be0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be6010
namespace f4m_142be6010 {
// src: PC_PDB_2019 0x142ab0d30: fLookGraphCoefficient3. One definition, two functions: its dynamic initializer 0x142ab0d30 and its atexit
// destructor 0x142be6010.
SettingT<INISettingCollection> fLookGraphCoefficient3("fLookGraphCoefficient3:Controls", 2.02865f);
}   // namespace f4m_142be6010

// @f4 0x142be6050
namespace f4m_142be6050 {
// src: PC_PDB_2019 0x142ab0da0: fLookGraphCoefficient4. One definition, two functions: its dynamic initializer 0x142ab0da0 and its atexit
// destructor 0x142be6050.
SettingT<INISettingCollection> fLookGraphCoefficient4("fLookGraphCoefficient4:Controls", -0.754499f);
}   // namespace f4m_142be6050

// @f4 0x142be6090
namespace f4m_142be6090 {
// src: PC_PDB_2019 0x142ab0e10: fLookSnapToAxisStrength_G. One definition, two functions: its dynamic initializer 0x142ab0e10 and its atexit
// destructor 0x142be6090.
SettingT<INISettingCollection> fLookSnapToAxisStrength_G("fLookSnapToAxisStrength:Controls", 0.15f);
}   // namespace f4m_142be6090

// @f4 0x142be60d0
namespace f4m_142be60d0 {
// src: PC_PDB_2019 0x142ab0ec0: fMouseHeadingNormalizeMax. One definition, two functions: its dynamic initializer 0x142ab0ec0 and its atexit
// destructor 0x142be60d0.
SettingT<INISettingCollection> fMouseHeadingNormalizeMax("fMouseHeadingNormalizeMax:Controls", 20.0f);
}   // namespace f4m_142be60d0

// @f4 0x142be6110
namespace f4m_142be6110 {
// src: PC_PDB_2019 0x142ab0f30: fMouseHeadingSensitivityDefault. One definition, two functions: its dynamic initializer 0x142ab0f30 and its atexit
// destructor 0x142be6110.
SettingT<INISettingCollection> fMouseHeadingSensitivityDefault("fMouseHeadingSensitivityDefault:Controls", 0.03f);
}   // namespace f4m_142be6110

// @f4 0x142be6190
namespace f4m_142be6190 {
// src: PC_PDB_2019 0x142ab1010: fMouseHeadingXScale. One definition, two functions: its dynamic initializer 0x142ab1010 and its atexit
// destructor 0x142be6190.
SettingT<INISettingCollection> fMouseHeadingXScale("fMouseHeadingXScale:Controls", 0.021f);
}   // namespace f4m_142be6190

// @f4 0x142be61d0
namespace f4m_142be61d0 {
// src: PC_PDB_2019 0x142ab1080: fMouseHeadingYScale. One definition, two functions: its dynamic initializer 0x142ab1080 and its atexit
// destructor 0x142be61d0.
SettingT<INISettingCollection> fMouseHeadingYScale("fMouseHeadingYScale:Controls", 0.021f);
}   // namespace f4m_142be61d0

// @f4 0x142be6210
namespace f4m_142be6210 {
// src: PC_PDB_2019 0x142ab10f0: fMovementAxisDeadzone_G. One definition, two functions: its dynamic initializer 0x142ab10f0 and its atexit
// destructor 0x142be6210.
SettingT<INISettingCollection> fMovementAxisDeadzone_G("fMovementAxisDeadzone:Controls", 0.0f);
}   // namespace f4m_142be6210

// @f4 0x142be6250
namespace f4m_142be6250 {
// src: PC_PDB_2019 0x142ab1160: fPowerArmorExitDelay. One definition, two functions: its dynamic initializer 0x142ab1160 and its atexit
// destructor 0x142be6250.
SettingT<INISettingCollection> fPowerArmorExitDelay("fPowerArmorExitDelay:Controls", 0.4f);
}   // namespace f4m_142be6250

// @f4 0x142be6290
namespace f4m_142be6290 {
// src: PC_PDB_2019 0x142ab11d0: fReloadReadyDelay. One definition, two functions: its dynamic initializer 0x142ab11d0 and its atexit
// destructor 0x142be6290.
SettingT<INISettingCollection> fReloadReadyDelay("fReloadReadyDelay:Controls", 0.4f);
}   // namespace f4m_142be6290

// @f4 0x142be62d0
namespace f4m_142be62d0 {
// src: PC_PDB_2019 0x142ab1240: fReverseDirThreshold_G. One definition, two functions: its dynamic initializer 0x142ab1240 and its atexit
// destructor 0x142be62d0.
SettingT<INISettingCollection> fReverseDirThreshold_G("fReverseDirThreshold:Controls", 0.3f);
}   // namespace f4m_142be62d0

// @f4 0x142be6310
namespace f4m_142be6310 {
// src: PC_PDB_2019 0x142ab12f0: fSubsequentPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab12f0 and its atexit
// destructor 0x142be6310.
SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G("fSubsequentPowerAttackDelay:Controls", 2.0f);
}   // namespace f4m_142be6310

// @f4 0x142be6350
namespace f4m_142be6350 {
// src: PC_PDB_2019 0x142ab1360: fSubsequentPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab1360 and its atexit
// destructor 0x142be6350.
SettingT<INISettingCollection> fSubsequentPowerBashDelay_G("fSubsequentPowerBashDelay:Controls", 2.0f);
}   // namespace f4m_142be6350

// @f4 0x142be6390
namespace f4m_142be6390 {
// src: PC_PDB_2019 0x142ab13d0: fThrowDelay_G. One definition, two functions: its dynamic initializer 0x142ab13d0 and its atexit
// destructor 0x142be6390.
SettingT<INISettingCollection> fThrowDelay_G("fThrowDelay:Controls", 0.3f);
}   // namespace f4m_142be6390

// @f4 0x142be63d0
namespace f4m_142be63d0 {
// src: PC_PDB_2019 0x142ab1440: fTogglePOVDelay. One definition, two functions: its dynamic initializer 0x142ab1440 and its atexit
// destructor 0x142be63d0.
SettingT<INISettingCollection> fTogglePOVDelay("fTogglePOVDelay:Controls", 0.0f);
}   // namespace f4m_142be63d0

// @f4 0x142be6410
namespace f4m_142be6410 {
// src: PC_PDB_2019 0x142ab14b0: fTriggerLatchEngagePercent. One definition, two functions: its dynamic initializer 0x142ab14b0 and its atexit
// destructor 0x142be6410.
SettingT<INISettingCollection> fTriggerLatchEngagePercent("fTriggerLatchEngagePercent:Controls", 0.33f);
}   // namespace f4m_142be6410

// @f4 0x142be6450
namespace f4m_142be6450 {
// src: PC_PDB_2019 0x142ab1520: fTriggerLatchReleasePercent. One definition, two functions: its dynamic initializer 0x142ab1520 and its atexit
// destructor 0x142be6450.
SettingT<INISettingCollection> fTriggerLatchReleasePercent("fTriggerLatchReleasePercent:Controls", 0.15f);
}   // namespace f4m_142be6450

// @f4 0x142be6490
namespace f4m_142be6490 {
// src: PC_PDB_2019 0x142ab1590: fZKeyDelay. One definition, two functions: its dynamic initializer 0x142ab1590 and its atexit
// destructor 0x142be6490.
SettingT<INISettingCollection> fZKeyDelay("fZKeyDelay:Controls", 0.2f);
}   // namespace f4m_142be6490

// @f4 0x142be64f0
namespace f4m_142be64f0 {
// src: PC_PDB_2019 0x142ab1600: uPlayerControlScheme. One definition, two functions: its dynamic initializer 0x142ab1600 and its atexit
// destructor 0x142be64f0.
SettingT<INISettingCollection> uPlayerControlScheme("uPlayerControlScheme:Controls", 0u);
}   // namespace f4m_142be64f0

// @f4 0x142be6a50
namespace f4m_142be6a50 {
// src: PC_PDB_2019 0x142ab2350: bDebugSpectatorThreats. One definition, two functions: its dynamic initializer 0x142ab2350 and its atexit
// destructor 0x142be6a50.
SettingT<INISettingCollection> bDebugSpectatorThreats("bDebugSpectatorThreats:General", false);
}   // namespace f4m_142be6a50
