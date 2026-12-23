// src/f4staging/f4blk_142bb0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bb7330
namespace f4m_142bb7330 {
// src: PC_PDB_2019 0x142a53840: bDebugFaceGenCriticalSection. One definition, two functions: its dynamic initializer 0x142a53840 and its atexit
// destructor 0x142bb7330.
SettingT<INISettingCollection> bDebugFaceGenCriticalSection("bDebugFaceGenCriticalSection:Debug", false);
}   // namespace f4m_142bb7330

// @f4 0x142bb7370
namespace f4m_142bb7370 {
// src: PC_PDB_2019 0x142a538a0: bDebugFaceGenMultithreading. One definition, two functions: its dynamic initializer 0x142a538a0 and its atexit
// destructor 0x142bb7370.
SettingT<INISettingCollection> bDebugFaceGenMultithreading("bDebugFaceGenMultithreading:Debug", false);
}   // namespace f4m_142bb7370

// @f4 0x142bb73b0
namespace f4m_142bb73b0 {
// src: PC_PDB_2019 0x142a53900: bFaceGenWarnings. One definition, two functions: its dynamic initializer 0x142a53900 and its atexit
// destructor 0x142bb73b0.
SettingT<INISettingCollection> bFaceGenWarnings("bFaceGenWarnings:MESSAGES", false);
}   // namespace f4m_142bb73b0

// @f4 0x142bb7520
namespace f4m_142bb7520 {
// src: PC_PDB_2019 0x142a54200: bFacegenDisableMorphs. One definition, two functions: its dynamic initializer 0x142a54200 and its atexit
// destructor 0x142bb7520.
SettingT<INISettingCollection> bFacegenDisableMorphs("bFacegenDisableMorphs:General", false);
}   // namespace f4m_142bb7520

// @f4 0x142bb78d0
namespace f4m_142bb78d0 {
// src: PC_PDB_2019 0x142a548b0: fFlutterTurbulentC0. One definition, two functions: its dynamic initializer 0x142a548b0 and its atexit
// destructor 0x142bb78d0.
SettingT<INISettingCollection> fFlutterTurbulentC0("fFlutterTurbulentC0:Trees", 1.0f);
}   // namespace f4m_142bb78d0

// @f4 0x142bb7910
namespace f4m_142bb7910 {
// src: PC_PDB_2019 0x142a54920: fFlutterTurbulentC1. One definition, two functions: its dynamic initializer 0x142a54920 and its atexit
// destructor 0x142bb7910.
SettingT<INISettingCollection> fFlutterTurbulentC1("fFlutterTurbulentC1:Trees", 3.0f);
}   // namespace f4m_142bb7910

// @f4 0x142bb7950
namespace f4m_142bb7950 {
// src: PC_PDB_2019 0x142a54990: fFlutterTurbulentC2. One definition, two functions: its dynamic initializer 0x142a54990 and its atexit
// destructor 0x142bb7950.
SettingT<INISettingCollection> fFlutterTurbulentC2("fFlutterTurbulentC2:Trees", 5.0f);
}   // namespace f4m_142bb7950

// @f4 0x142bb7990
namespace f4m_142bb7990 {
// src: PC_PDB_2019 0x142a54a00: fFlutterTurbulentC3. One definition, two functions: its dynamic initializer 0x142a54a00 and its atexit
// destructor 0x142bb7990.
SettingT<INISettingCollection> fFlutterTurbulentC3("fFlutterTurbulentC3:Trees", 7.0f);
}   // namespace f4m_142bb7990

// @f4 0x142bb79d0
namespace f4m_142bb79d0 {
// src: PC_PDB_2019 0x142a54a70: fFlutterTurbulentSinC0. One definition, two functions: its dynamic initializer 0x142a54a70 and its atexit
// destructor 0x142bb79d0.
SettingT<INISettingCollection> fFlutterTurbulentSinC0("fFlutterTurbulentSinC0:Trees", 25.0f);
}   // namespace f4m_142bb79d0

// @f4 0x142bb7a10
namespace f4m_142bb7a10 {
// src: PC_PDB_2019 0x142a54ae0: fFlutterTurbulentSinC1. One definition, two functions: its dynamic initializer 0x142a54ae0 and its atexit
// destructor 0x142bb7a10.
SettingT<INISettingCollection> fFlutterTurbulentSinC1("fFlutterTurbulentSinC1:Trees", -0.1f);
}   // namespace f4m_142bb7a10

// @f4 0x142bb7a50
namespace f4m_142bb7a50 {
// src: PC_PDB_2019 0x142a54b50: fFlutterTurbulentSinC2. One definition, two functions: its dynamic initializer 0x142a54b50 and its atexit
// destructor 0x142bb7a50.
SettingT<INISettingCollection> fFlutterTurbulentSinC2("fFlutterTurbulentSinC2:Trees", 0.0f);
}   // namespace f4m_142bb7a50

// @f4 0x142bb7a90
namespace f4m_142bb7a90 {
// src: PC_PDB_2019 0x142a54bc0: fFlutterTurbulentSinC3. One definition, two functions: its dynamic initializer 0x142a54bc0 and its atexit
// destructor 0x142bb7a90.
SettingT<INISettingCollection> fFlutterTurbulentSinC3("fFlutterTurbulentSinC3:Trees", 0.25f);
}   // namespace f4m_142bb7a90

// @f4 0x142bb7ad0
namespace f4m_142bb7ad0 {
// src: PC_PDB_2019 0x142a54c30: fUpdateBudget. One definition, two functions: its dynamic initializer 0x142a54c30 and its atexit
// destructor 0x142bb7ad0.
SettingT<INISettingCollection> fUpdateBudget("fUpdateBudget:Trees", 1.5f);
}   // namespace f4m_142bb7ad0

// @f4 0x142bb7ba0
namespace f4m_142bb7ba0 {
// src: PC_PDB_2019 0x142a54d60: fActionPointsAttackMagic. One definition, two functions: its dynamic initializer 0x142a54d60 and its atexit
// destructor 0x142bb7ba0.
SettingT<GameSettingCollection> fActionPointsAttackMagic("fActionPointsAttackMagic", 1.0f);
}   // namespace f4m_142bb7ba0

// @f4 0x142bb7be0
namespace f4m_142bb7be0 {
// src: PC_PDB_2019 0x142a54dd0: fActionPointsAttackOneHandMelee. One definition, two functions: its dynamic initializer 0x142a54dd0 and its atexit
// destructor 0x142bb7be0.
SettingT<GameSettingCollection> fActionPointsAttackOneHandMelee("fActionPointsAttackOneHandMelee", 1.0f);
}   // namespace f4m_142bb7be0

// @f4 0x142bb7c20
namespace f4m_142bb7c20 {
// src: PC_PDB_2019 0x142a54e40: fActionPointsAttackRanged. One definition, two functions: its dynamic initializer 0x142a54e40 and its atexit
// destructor 0x142bb7c20.
SettingT<GameSettingCollection> fActionPointsAttackRanged("fActionPointsAttackRanged", 20.0f);
}   // namespace f4m_142bb7c20

// @f4 0x142bb7c60
namespace f4m_142bb7c60 {
// src: PC_PDB_2019 0x142a54eb0: fActionPointsAttackTwoHandMelee. One definition, two functions: its dynamic initializer 0x142a54eb0 and its atexit
// destructor 0x142bb7c60.
SettingT<GameSettingCollection> fActionPointsAttackTwoHandMelee("fActionPointsAttackTwoHandMelee", 1.0f);
}   // namespace f4m_142bb7c60

// @f4 0x142bb7ca0
namespace f4m_142bb7ca0 {
// src: PC_PDB_2019 0x142a54f20: fActionPointsAttackUnarmed. One definition, two functions: its dynamic initializer 0x142a54f20 and its atexit
// destructor 0x142bb7ca0.
SettingT<GameSettingCollection> fActionPointsAttackUnarmed("fActionPointsAttackUnarmed", 1.0f);
}   // namespace f4m_142bb7ca0

// @f4 0x142bb7ce0
namespace f4m_142bb7ce0 {
// src: PC_PDB_2019 0x142a54f90: fActionPointsHeal. One definition, two functions: its dynamic initializer 0x142a54f90 and its atexit
// destructor 0x142bb7ce0.
SettingT<GameSettingCollection> fActionPointsHeal("fActionPointsHeal", 1.0f);
}   // namespace f4m_142bb7ce0

// @f4 0x142bb7d20
namespace f4m_142bb7d20 {
// src: PC_PDB_2019 0x142a55000: fActionPointsPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a55000 and its atexit
// destructor 0x142bb7d20.
SettingT<GameSettingCollection> fActionPointsPowerAttackMult("fActionPointsPowerAttackMult", 1.5f);
}   // namespace f4m_142bb7d20

// @f4 0x142bb7d60
namespace f4m_142bb7d60 {
// src: PC_PDB_2019 0x142a55070: fActionPointsReload. One definition, two functions: its dynamic initializer 0x142a55070 and its atexit
// destructor 0x142bb7d60.
SettingT<GameSettingCollection> fActionPointsReload("fActionPointsReload", 10.0f);
}   // namespace f4m_142bb7d60

// @f4 0x142bb7da0
namespace f4m_142bb7da0 {
// src: PC_PDB_2019 0x142a550e0: fActionPointsRestoreRate. One definition, two functions: its dynamic initializer 0x142a550e0 and its atexit
// destructor 0x142bb7da0.
SettingT<GameSettingCollection> fActionPointsRestoreRate("fActionPointsRestoreRate", 1.0f);
}   // namespace f4m_142bb7da0

// @f4 0x142bb7de0
namespace f4m_142bb7de0 {
// src: PC_PDB_2019 0x142a55150: fActionPointsRunAndGunMult. One definition, two functions: its dynamic initializer 0x142a55150 and its atexit
// destructor 0x142bb7de0.
SettingT<GameSettingCollection> fActionPointsRunAndGunMult("fActionPointsRunAndGunMult", 0.5f);
}   // namespace f4m_142bb7de0

// @f4 0x142bb7e20
namespace f4m_142bb7e20 {
// src: PC_PDB_2019 0x142a551c0: fActionPointsSwitchWeapon. One definition, two functions: its dynamic initializer 0x142a551c0 and its atexit
// destructor 0x142bb7e20.
SettingT<GameSettingCollection> fActionPointsSwitchWeapon("fActionPointsSwitchWeapon", 1.0f);
}   // namespace f4m_142bb7e20

// @f4 0x142bb7e60
namespace f4m_142bb7e60 {
// src: PC_PDB_2019 0x142a55230: fActionPointsToggleWeaponDrawn. One definition, two functions: its dynamic initializer 0x142a55230 and its atexit
// destructor 0x142bb7e60.
SettingT<GameSettingCollection> fActionPointsToggleWeaponDrawn("fActionPointsToggleWeaponDrawn", 1.0f);
}   // namespace f4m_142bb7e60

// @f4 0x142bb7ea0
namespace f4m_142bb7ea0 {
// src: PC_PDB_2019 0x142a552a0: fActionPointsVATSMeleeMult. One definition, two functions: its dynamic initializer 0x142a552a0 and its atexit
// destructor 0x142bb7ea0.
SettingT<GameSettingCollection> fActionPointsVATSMeleeMult("fActionPointsVATSMeleeMult", 5.0f);
}   // namespace f4m_142bb7ea0
