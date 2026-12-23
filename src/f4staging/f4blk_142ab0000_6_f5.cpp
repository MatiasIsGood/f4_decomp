// src/f4staging/f4blk_142ab0000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab6000
namespace f4m_142ab6000 {
// src: PC_PDB_2019 0x142ab6000: fProjectileDebugDuration. One definition, two functions: its dynamic initializer 0x142ab6000 and its atexit
// destructor 0x142be9080.
SettingT<INISettingCollection> fProjectileDebugDuration("fProjectileDebugDuration:Combat", 5.0f);
}   // namespace f4m_142ab6000

// @f4 0x142ab6070
namespace f4m_142ab6070 {
// src: PC_PDB_2019 0x142ab6070: fProjectileDefaultWaterSplashSize. One definition, two functions: its dynamic initializer 0x142ab6070 and its atexit
// destructor 0x142be90c0.
SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize("fProjectileDefaultWaterSplashSize:Combat", 10.0f);
}   // namespace f4m_142ab6070

// @f4 0x142ab60e0
namespace f4m_142ab60e0 {
// src: PC_PDB_2019 0x142ab60e0: fProjectileMaxPenetration. One definition, two functions: its dynamic initializer 0x142ab60e0 and its atexit
// destructor 0x142be9100.
SettingT<INISettingCollection> fProjectileMaxPenetration("fProjectileMaxPenetration:Combat", 120.0f);
}   // namespace f4m_142ab60e0

// @f4 0x142ab6150
namespace f4m_142ab6150 {
// src: PC_PDB_2019 0x142ab6150: fProjectileNearMissDist. One definition, two functions: its dynamic initializer 0x142ab6150 and its atexit
// destructor 0x142be9140.
SettingT<INISettingCollection> fProjectileNearMissDist("fProjectileNearMissDist:Combat", 400.0f);
}   // namespace f4m_142ab6150

// @f4 0x142ab6980
namespace f4m_142ab6980 {
// src: PC_PDB_2019 0x142ab6980: fVATSAttackTimeSecMin. One definition, two functions: its dynamic initializer 0x142ab6980 and its atexit
// destructor 0x142be9580.
SettingT<INISettingCollection> fVATSAttackTimeSecMin("fVATSAttackTimeSecMin:VATS", 0.3f);
}   // namespace f4m_142ab6980

// @f4 0x142ab6bb0
namespace f4m_142ab6bb0 {
// src: PC_PDB_2019 0x142ab6bb0: fVATSLightElevation. One definition, two functions: its dynamic initializer 0x142ab6bb0 and its atexit
// destructor 0x142be96c0.
SettingT<INISettingCollection> fVATSLightElevation("fVATSLightElevation:VATS", 100.0f);
}   // namespace f4m_142ab6bb0

// @f4 0x142ab6c20
namespace f4m_142ab6c20 {
// src: PC_PDB_2019 0x142ab6c20: fVATSLightLevelMax. One definition, two functions: its dynamic initializer 0x142ab6c20 and its atexit
// destructor 0x142be9700.
SettingT<INISettingCollection> fVATSLightLevelMax("fVATSLightLevelMax:VATS", 400.0f);
}   // namespace f4m_142ab6c20

// @f4 0x142ab6d00
namespace f4m_142ab6d00 {
// src: PC_PDB_2019 0x142ab6d00: fVATSPathGenTimeMax. One definition, two functions: its dynamic initializer 0x142ab6d00 and its atexit
// destructor 0x142be9780.
SettingT<INISettingCollection> fVATSPathGenTimeMax("fVATSPathGenTimeMax:VATS", 1.0f);
}   // namespace f4m_142ab6d00

// @f4 0x142ab6d70
namespace f4m_142ab6d70 {
// src: PC_PDB_2019 0x142ab6d70: fVATSProjectileHide3DAngleDeg. One definition, two functions: its dynamic initializer 0x142ab6d70 and its atexit
// destructor 0x142be97c0.
SettingT<INISettingCollection> fVATSProjectileHide3DAngleDeg("fVATSProjectileHide3DAngleDeg:VATS", 20.0f);
}   // namespace f4m_142ab6d70

// @f4 0x142ab6de0
namespace f4m_142ab6de0 {
// src: PC_PDB_2019 0x142ab6de0: fVATSProjectileMissLimitDeg. One definition, two functions: its dynamic initializer 0x142ab6de0 and its atexit
// destructor 0x142be9800.
SettingT<INISettingCollection> fVATSProjectileMissLimitDeg("fVATSProjectileMissLimitDeg:VATS", 5.0f);
}   // namespace f4m_142ab6de0

// @f4 0x142ab6e50
namespace f4m_142ab6e50 {
// src: PC_PDB_2019 0x142ab6e50: fVATSRangedLongDistance. One definition, two functions: its dynamic initializer 0x142ab6e50 and its atexit
// destructor 0x142be9840.
SettingT<INISettingCollection> fVATSRangedLongDistance("fVATSRangedLongDistance:VATS", 2500.0f);
}   // namespace f4m_142ab6e50

// @f4 0x142ab6ec0
namespace f4m_142ab6ec0 {
// src: PC_PDB_2019 0x142ab6ec0: fVATSRangedLowHealthPercent. One definition, two functions: its dynamic initializer 0x142ab6ec0 and its atexit
// destructor 0x142be9880.
SettingT<INISettingCollection> fVATSRangedLowHealthPercent("fVATSRangedLowHealthPercent:VATS", 5.0f);
}   // namespace f4m_142ab6ec0

// @f4 0x142ab6f30
namespace f4m_142ab6f30 {
// src: PC_PDB_2019 0x142ab6f30: fVATSRangedPercentMin. One definition, two functions: its dynamic initializer 0x142ab6f30 and its atexit
// destructor 0x142be98c0.
SettingT<INISettingCollection> fVATSRangedPercentMin("fVATSRangedPercentMin:VATS", 50.0f);
}   // namespace f4m_142ab6f30

// @f4 0x142ab6fa0
namespace f4m_142ab6fa0 {
// src: PC_PDB_2019 0x142ab6fa0: fVATSRangedPercentSneakKill. One definition, two functions: its dynamic initializer 0x142ab6fa0 and its atexit
// destructor 0x142be9900.
SettingT<INISettingCollection> fVATSRangedPercentSneakKill("fVATSRangedPercentSneakKill:VATS", 20.0f);
}   // namespace f4m_142ab6fa0
