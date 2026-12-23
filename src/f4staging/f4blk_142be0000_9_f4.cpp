// src/f4staging/f4blk_142be0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be9080
namespace f4m_142be9080 {
// src: PC_PDB_2019 0x142ab6000: fProjectileDebugDuration. One definition, two functions: its dynamic initializer 0x142ab6000 and its atexit
// destructor 0x142be9080.
SettingT<INISettingCollection> fProjectileDebugDuration("fProjectileDebugDuration:Combat", 5.0f);
}   // namespace f4m_142be9080

// @f4 0x142be90c0
namespace f4m_142be90c0 {
// src: PC_PDB_2019 0x142ab6070: fProjectileDefaultWaterSplashSize. One definition, two functions: its dynamic initializer 0x142ab6070 and its atexit
// destructor 0x142be90c0.
SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize("fProjectileDefaultWaterSplashSize:Combat", 10.0f);
}   // namespace f4m_142be90c0

// @f4 0x142be9100
namespace f4m_142be9100 {
// src: PC_PDB_2019 0x142ab60e0: fProjectileMaxPenetration. One definition, two functions: its dynamic initializer 0x142ab60e0 and its atexit
// destructor 0x142be9100.
SettingT<INISettingCollection> fProjectileMaxPenetration("fProjectileMaxPenetration:Combat", 120.0f);
}   // namespace f4m_142be9100

// @f4 0x142be9140
namespace f4m_142be9140 {
// src: PC_PDB_2019 0x142ab6150: fProjectileNearMissDist. One definition, two functions: its dynamic initializer 0x142ab6150 and its atexit
// destructor 0x142be9140.
SettingT<INISettingCollection> fProjectileNearMissDist("fProjectileNearMissDist:Combat", 400.0f);
}   // namespace f4m_142be9140

// @f4 0x142be9340
namespace f4m_142be9340 {
// src: PC_PDB_2019 0x142ab6580: bVATSAllowNoKill. One definition, two functions: its dynamic initializer 0x142ab6580 and its atexit
// destructor 0x142be9340.
SettingT<INISettingCollection> bVATSAllowNoKill("bVATSAllowNoKill:VATS", false);
}   // namespace f4m_142be9340

// @f4 0x142be9380
namespace f4m_142be9380 {
// src: PC_PDB_2019 0x142ab65e0: bVATSCriticalDeathPlayback. One definition, two functions: its dynamic initializer 0x142ab65e0 and its atexit
// destructor 0x142be9380.
SettingT<INISettingCollection> bVATSCriticalDeathPlayback("bVATSCriticalDeathPlayback:VATS", false);
}   // namespace f4m_142be9380

// @f4 0x142be93c0
namespace f4m_142be93c0 {
// src: PC_PDB_2019 0x142ab6640: bVATSDisable. One definition, two functions: its dynamic initializer 0x142ab6640 and its atexit
// destructor 0x142be93c0.
SettingT<INISettingCollection> bVATSDisable("bVATSDisable:VATS", true);
}   // namespace f4m_142be93c0

// @f4 0x142be9400
namespace f4m_142be9400 {
// src: PC_PDB_2019 0x142ab66a0: bVATSForceRanged. One definition, two functions: its dynamic initializer 0x142ab66a0 and its atexit
// destructor 0x142be9400.
SettingT<INISettingCollection> bVATSForceRanged("bVATSForceRanged:VATS", false);
}   // namespace f4m_142be9400

// @f4 0x142be9440
namespace f4m_142be9440 {
// src: PC_PDB_2019 0x142ab6700: bVATSIgnoreProjectileTest. One definition, two functions: its dynamic initializer 0x142ab6700 and its atexit
// destructor 0x142be9440.
SettingT<INISettingCollection> bVATSIgnoreProjectileTest("bVATSIgnoreProjectileTest:VATS", false);
}   // namespace f4m_142be9440

// @f4 0x142be9480
namespace f4m_142be9480 {
// src: PC_PDB_2019 0x142ab6760: bVATSMultipleCombatants. One definition, two functions: its dynamic initializer 0x142ab6760 and its atexit
// destructor 0x142be9480.
SettingT<INISettingCollection> bVATSMultipleCombatants("bVATSMultipleCombatants:VATS", false);
}   // namespace f4m_142be9480

// @f4 0x142be94c0
namespace f4m_142be94c0 {
// src: PC_PDB_2019 0x142ab67c0: bVATSPlayerDeath. One definition, two functions: its dynamic initializer 0x142ab67c0 and its atexit
// destructor 0x142be94c0.
SettingT<INISettingCollection> bVATSPlayerDeath("bVATSPlayerDeath:VATS", true);
}   // namespace f4m_142be94c0

// @f4 0x142be9500
namespace f4m_142be9500 {
// src: PC_PDB_2019 0x142ab6820: bVATSRangedSelective. One definition, two functions: its dynamic initializer 0x142ab6820 and its atexit
// destructor 0x142be9500.
SettingT<INISettingCollection> bVATSRangedSelective("bVATSRangedSelective:VATS", true);
}   // namespace f4m_142be9500

// @f4 0x142be9540
namespace f4m_142be9540 {
// src: PC_PDB_2019 0x142ab6880: bVatsDebug. One definition, two functions: its dynamic initializer 0x142ab6880 and its atexit
// destructor 0x142be9540.
SettingT<INISettingCollection> bVatsDebug("bVatsDebug:VATS", false);
}   // namespace f4m_142be9540

// @f4 0x142be9580
namespace f4m_142be9580 {
// src: PC_PDB_2019 0x142ab6980: fVATSAttackTimeSecMin. One definition, two functions: its dynamic initializer 0x142ab6980 and its atexit
// destructor 0x142be9580.
SettingT<INISettingCollection> fVATSAttackTimeSecMin("fVATSAttackTimeSecMin:VATS", 0.3f);
}   // namespace f4m_142be9580

// @f4 0x142be95c0
namespace f4m_142be95c0 {
// src: PC_PDB_2019 0x142ab69f0: fVATSCastingAfterKillDelay. One definition, two functions: its dynamic initializer 0x142ab69f0 and its atexit
// destructor 0x142be95c0.
SettingT<INISettingCollection> fVATSCastingAfterKillDelay("fVATSCastingAfterKillDelay:VATS", 1.2f);
}   // namespace f4m_142be95c0

// @f4 0x142be9600
namespace f4m_142be9600 {
// src: PC_PDB_2019 0x142ab6a60: fVATSKillMoveEnd. One definition, two functions: its dynamic initializer 0x142ab6a60 and its atexit
// destructor 0x142be9600.
SettingT<INISettingCollection> fVATSKillMoveEnd("fVATSKillMoveEnd:VATS", 4.0f);
}   // namespace f4m_142be9600

// @f4 0x142be9640
namespace f4m_142be9640 {
// src: PC_PDB_2019 0x142ab6ad0: fVATSLightAngle. One definition, two functions: its dynamic initializer 0x142ab6ad0 and its atexit
// destructor 0x142be9640.
SettingT<INISettingCollection> fVATSLightAngle("fVATSLightAngle:VATS", 0.0f);
}   // namespace f4m_142be9640

// @f4 0x142be9680
namespace f4m_142be9680 {
// src: PC_PDB_2019 0x142ab6b40: fVATSLightDistance. One definition, two functions: its dynamic initializer 0x142ab6b40 and its atexit
// destructor 0x142be9680.
SettingT<INISettingCollection> fVATSLightDistance("fVATSLightDistance:VATS", 100.0f);
}   // namespace f4m_142be9680

// @f4 0x142be96c0
namespace f4m_142be96c0 {
// src: PC_PDB_2019 0x142ab6bb0: fVATSLightElevation. One definition, two functions: its dynamic initializer 0x142ab6bb0 and its atexit
// destructor 0x142be96c0.
SettingT<INISettingCollection> fVATSLightElevation("fVATSLightElevation:VATS", 100.0f);
}   // namespace f4m_142be96c0

// @f4 0x142be9700
namespace f4m_142be9700 {
// src: PC_PDB_2019 0x142ab6c20: fVATSLightLevelMax. One definition, two functions: its dynamic initializer 0x142ab6c20 and its atexit
// destructor 0x142be9700.
SettingT<INISettingCollection> fVATSLightLevelMax("fVATSLightLevelMax:VATS", 400.0f);
}   // namespace f4m_142be9700

// @f4 0x142be9740
namespace f4m_142be9740 {
// src: PC_PDB_2019 0x142ab6c90: fVATSLightLevelMin. One definition, two functions: its dynamic initializer 0x142ab6c90 and its atexit
// destructor 0x142be9740.
SettingT<INISettingCollection> fVATSLightLevelMin("fVATSLightLevelMin:VATS", -100.0f);
}   // namespace f4m_142be9740

// @f4 0x142be9780
namespace f4m_142be9780 {
// src: PC_PDB_2019 0x142ab6d00: fVATSPathGenTimeMax. One definition, two functions: its dynamic initializer 0x142ab6d00 and its atexit
// destructor 0x142be9780.
SettingT<INISettingCollection> fVATSPathGenTimeMax("fVATSPathGenTimeMax:VATS", 1.0f);
}   // namespace f4m_142be9780

// @f4 0x142be97c0
namespace f4m_142be97c0 {
// src: PC_PDB_2019 0x142ab6d70: fVATSProjectileHide3DAngleDeg. One definition, two functions: its dynamic initializer 0x142ab6d70 and its atexit
// destructor 0x142be97c0.
SettingT<INISettingCollection> fVATSProjectileHide3DAngleDeg("fVATSProjectileHide3DAngleDeg:VATS", 20.0f);
}   // namespace f4m_142be97c0

// @f4 0x142be9800
namespace f4m_142be9800 {
// src: PC_PDB_2019 0x142ab6de0: fVATSProjectileMissLimitDeg. One definition, two functions: its dynamic initializer 0x142ab6de0 and its atexit
// destructor 0x142be9800.
SettingT<INISettingCollection> fVATSProjectileMissLimitDeg("fVATSProjectileMissLimitDeg:VATS", 5.0f);
}   // namespace f4m_142be9800

// @f4 0x142be9840
namespace f4m_142be9840 {
// src: PC_PDB_2019 0x142ab6e50: fVATSRangedLongDistance. One definition, two functions: its dynamic initializer 0x142ab6e50 and its atexit
// destructor 0x142be9840.
SettingT<INISettingCollection> fVATSRangedLongDistance("fVATSRangedLongDistance:VATS", 2500.0f);
}   // namespace f4m_142be9840

// @f4 0x142be9880
namespace f4m_142be9880 {
// src: PC_PDB_2019 0x142ab6ec0: fVATSRangedLowHealthPercent. One definition, two functions: its dynamic initializer 0x142ab6ec0 and its atexit
// destructor 0x142be9880.
SettingT<INISettingCollection> fVATSRangedLowHealthPercent("fVATSRangedLowHealthPercent:VATS", 5.0f);
}   // namespace f4m_142be9880

// @f4 0x142be98c0
namespace f4m_142be98c0 {
// src: PC_PDB_2019 0x142ab6f30: fVATSRangedPercentMin. One definition, two functions: its dynamic initializer 0x142ab6f30 and its atexit
// destructor 0x142be98c0.
SettingT<INISettingCollection> fVATSRangedPercentMin("fVATSRangedPercentMin:VATS", 50.0f);
}   // namespace f4m_142be98c0

// @f4 0x142be9900
namespace f4m_142be9900 {
// src: PC_PDB_2019 0x142ab6fa0: fVATSRangedPercentSneakKill. One definition, two functions: its dynamic initializer 0x142ab6fa0 and its atexit
// destructor 0x142be9900.
SettingT<INISettingCollection> fVATSRangedPercentSneakKill("fVATSRangedPercentSneakKill:VATS", 20.0f);
}   // namespace f4m_142be9900

// @f4 0x142be9940
namespace f4m_142be9940 {
// src: PC_PDB_2019 0x142ab7010: fVATSRangedPercentTargetNoThreat. One definition, two functions: its dynamic initializer 0x142ab7010 and its atexit
// destructor 0x142be9940.
SettingT<INISettingCollection> fVATSRangedPercentTargetNoThreat("fVATSRangedPercentTargetNoThreat:VATS", 10.0f);
}   // namespace f4m_142be9940

// @f4 0x142be9980
namespace f4m_142be9980 {
// src: PC_PDB_2019 0x142ab7080: fVATSRangedTargetLowLevelMult. One definition, two functions: its dynamic initializer 0x142ab7080 and its atexit
// destructor 0x142be9980.
SettingT<INISettingCollection> fVATSRangedTargetLowLevelMult("fVATSRangedTargetLowLevelMult:VATS", 0.3f);
}   // namespace f4m_142be9980

// @f4 0x142be99c0
namespace f4m_142be99c0 {
// src: PC_PDB_2019 0x142ab70f0: fVATSReloadMinTimeMult. One definition, two functions: its dynamic initializer 0x142ab70f0 and its atexit
// destructor 0x142be99c0.
SettingT<INISettingCollection> fVATSReloadMinTimeMult("fVATSReloadMinTimeMult:VATS", 0.66f);
}   // namespace f4m_142be99c0

// @f4 0x142be9a00
namespace f4m_142be9a00 {
// src: PC_PDB_2019 0x142ab7160: fVATSSightedEnterSec. One definition, two functions: its dynamic initializer 0x142ab7160 and its atexit
// destructor 0x142be9a00.
SettingT<INISettingCollection> fVATSSightedEnterSec("fVATSSightedEnterSec:VATS", 0.5f);
}   // namespace f4m_142be9a00

// @f4 0x142be9a40
namespace f4m_142be9a40 {
// src: PC_PDB_2019 0x142ab71d0: fVatsLightColorB. One definition, two functions: its dynamic initializer 0x142ab71d0 and its atexit
// destructor 0x142be9a40.
SettingT<INISettingCollection> fVatsLightColorB("fVatsLightColorB:VATS", 0.7f);
}   // namespace f4m_142be9a40

// @f4 0x142be9a80
namespace f4m_142be9a80 {
// src: PC_PDB_2019 0x142ab7240: fVatsLightColorG. One definition, two functions: its dynamic initializer 0x142ab7240 and its atexit
// destructor 0x142be9a80.
SettingT<INISettingCollection> fVatsLightColorG("fVatsLightColorG:VATS", 0.7f);
}   // namespace f4m_142be9a80

// @f4 0x142be9ac0
namespace f4m_142be9ac0 {
// src: PC_PDB_2019 0x142ab72b0: fVatsLightColorR. One definition, two functions: its dynamic initializer 0x142ab72b0 and its atexit
// destructor 0x142be9ac0.
SettingT<INISettingCollection> fVatsLightColorR("fVatsLightColorR:VATS", 0.7f);
}   // namespace f4m_142be9ac0

// @f4 0x142be9ff0
namespace f4m_142be9ff0 {
// src: PC_PDB_2019 0x142ab7c70: bDebugCombatCoverReservations. One definition, two functions: its dynamic initializer 0x142ab7c70 and its atexit
// destructor 0x142be9ff0.
SettingT<INISettingCollection> bDebugCombatCoverReservations("bDebugCombatCoverReservations:Combat", false);
}   // namespace f4m_142be9ff0
