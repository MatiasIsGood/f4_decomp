// src/f4staging/f4blk_142ab0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab6580
namespace f4m_142ab6580 {
// src: PC_PDB_2019 0x142ab6580: bVATSAllowNoKill. One definition, two functions: its dynamic initializer 0x142ab6580 and its atexit
// destructor 0x142be9340.
SettingT<INISettingCollection> bVATSAllowNoKill("bVATSAllowNoKill:VATS", false);
}   // namespace f4m_142ab6580

// @f4 0x142ab65e0
namespace f4m_142ab65e0 {
// src: PC_PDB_2019 0x142ab65e0: bVATSCriticalDeathPlayback. One definition, two functions: its dynamic initializer 0x142ab65e0 and its atexit
// destructor 0x142be9380.
SettingT<INISettingCollection> bVATSCriticalDeathPlayback("bVATSCriticalDeathPlayback:VATS", false);
}   // namespace f4m_142ab65e0

// @f4 0x142ab6640
namespace f4m_142ab6640 {
// src: PC_PDB_2019 0x142ab6640: bVATSDisable. One definition, two functions: its dynamic initializer 0x142ab6640 and its atexit
// destructor 0x142be93c0.
SettingT<INISettingCollection> bVATSDisable("bVATSDisable:VATS", true);
}   // namespace f4m_142ab6640

// @f4 0x142ab66a0
namespace f4m_142ab66a0 {
// src: PC_PDB_2019 0x142ab66a0: bVATSForceRanged. One definition, two functions: its dynamic initializer 0x142ab66a0 and its atexit
// destructor 0x142be9400.
SettingT<INISettingCollection> bVATSForceRanged("bVATSForceRanged:VATS", false);
}   // namespace f4m_142ab66a0

// @f4 0x142ab6700
namespace f4m_142ab6700 {
// src: PC_PDB_2019 0x142ab6700: bVATSIgnoreProjectileTest. One definition, two functions: its dynamic initializer 0x142ab6700 and its atexit
// destructor 0x142be9440.
SettingT<INISettingCollection> bVATSIgnoreProjectileTest("bVATSIgnoreProjectileTest:VATS", false);
}   // namespace f4m_142ab6700

// @f4 0x142ab6760
namespace f4m_142ab6760 {
// src: PC_PDB_2019 0x142ab6760: bVATSMultipleCombatants. One definition, two functions: its dynamic initializer 0x142ab6760 and its atexit
// destructor 0x142be9480.
SettingT<INISettingCollection> bVATSMultipleCombatants("bVATSMultipleCombatants:VATS", false);
}   // namespace f4m_142ab6760

// @f4 0x142ab67c0
namespace f4m_142ab67c0 {
// src: PC_PDB_2019 0x142ab67c0: bVATSPlayerDeath. One definition, two functions: its dynamic initializer 0x142ab67c0 and its atexit
// destructor 0x142be94c0.
SettingT<INISettingCollection> bVATSPlayerDeath("bVATSPlayerDeath:VATS", true);
}   // namespace f4m_142ab67c0

// @f4 0x142ab6820
namespace f4m_142ab6820 {
// src: PC_PDB_2019 0x142ab6820: bVATSRangedSelective. One definition, two functions: its dynamic initializer 0x142ab6820 and its atexit
// destructor 0x142be9500.
SettingT<INISettingCollection> bVATSRangedSelective("bVATSRangedSelective:VATS", true);
}   // namespace f4m_142ab6820

// @f4 0x142ab6880
namespace f4m_142ab6880 {
// src: PC_PDB_2019 0x142ab6880: bVatsDebug. One definition, two functions: its dynamic initializer 0x142ab6880 and its atexit
// destructor 0x142be9540.
SettingT<INISettingCollection> bVatsDebug("bVatsDebug:VATS", false);
}   // namespace f4m_142ab6880

// @f4 0x142ab69f0
namespace f4m_142ab69f0 {
// src: PC_PDB_2019 0x142ab69f0: fVATSCastingAfterKillDelay. One definition, two functions: its dynamic initializer 0x142ab69f0 and its atexit
// destructor 0x142be95c0.
SettingT<INISettingCollection> fVATSCastingAfterKillDelay("fVATSCastingAfterKillDelay:VATS", 1.2f);
}   // namespace f4m_142ab69f0

// @f4 0x142ab6a60
namespace f4m_142ab6a60 {
// src: PC_PDB_2019 0x142ab6a60: fVATSKillMoveEnd. One definition, two functions: its dynamic initializer 0x142ab6a60 and its atexit
// destructor 0x142be9600.
SettingT<INISettingCollection> fVATSKillMoveEnd("fVATSKillMoveEnd:VATS", 4.0f);
}   // namespace f4m_142ab6a60

// @f4 0x142ab6ad0
namespace f4m_142ab6ad0 {
// src: PC_PDB_2019 0x142ab6ad0: fVATSLightAngle. One definition, two functions: its dynamic initializer 0x142ab6ad0 and its atexit
// destructor 0x142be9640.
SettingT<INISettingCollection> fVATSLightAngle("fVATSLightAngle:VATS", 0.0f);
}   // namespace f4m_142ab6ad0

// @f4 0x142ab6b40
namespace f4m_142ab6b40 {
// src: PC_PDB_2019 0x142ab6b40: fVATSLightDistance. One definition, two functions: its dynamic initializer 0x142ab6b40 and its atexit
// destructor 0x142be9680.
SettingT<INISettingCollection> fVATSLightDistance("fVATSLightDistance:VATS", 100.0f);
}   // namespace f4m_142ab6b40

// @f4 0x142ab6c90
namespace f4m_142ab6c90 {
// src: PC_PDB_2019 0x142ab6c90: fVATSLightLevelMin. One definition, two functions: its dynamic initializer 0x142ab6c90 and its atexit
// destructor 0x142be9740.
SettingT<INISettingCollection> fVATSLightLevelMin("fVATSLightLevelMin:VATS", -100.0f);
}   // namespace f4m_142ab6c90
