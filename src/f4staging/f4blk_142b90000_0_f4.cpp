// src/f4staging/f4blk_142b90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b90010
namespace f4m_142b90010 {
// src: PC_PDB_2019 0x142a10e30: fCombatTargetSelectorDetectionTimeLimit. One definition, two functions: its dynamic initializer 0x142a10e30 and its atexit
// destructor 0x142b90010.
SettingT<GameSettingCollection> fCombatTargetSelectorDetectionTimeLimit("fCombatTargetSelectorDetectionTimeLimit", 2.0f);
}   // namespace f4m_142b90010

// @f4 0x142b90050
namespace f4m_142b90050 {
// src: PC_PDB_2019 0x142a10ea0: fCombatTargetSelectorDistanceHeightMult. One definition, two functions: its dynamic initializer 0x142a10ea0 and its atexit
// destructor 0x142b90050.
SettingT<GameSettingCollection> fCombatTargetSelectorDistanceHeightMult("fCombatTargetSelectorDistanceHeightMult", 2.0f);
}   // namespace f4m_142b90050

// @f4 0x142b90090
namespace f4m_142b90090 {
// src: PC_PDB_2019 0x142a10f10: fCombatTargetSelectorDistanceMax. One definition, two functions: its dynamic initializer 0x142a10f10 and its atexit
// destructor 0x142b90090.
SettingT<GameSettingCollection> fCombatTargetSelectorDistanceMax("fCombatTargetSelectorDistanceMax", 4096.0f);
}   // namespace f4m_142b90090

// @f4 0x142b900d0
namespace f4m_142b900d0 {
// src: PC_PDB_2019 0x142a10f80: fCombatTargetSelectorFocusTargetDistance. One definition, two functions: its dynamic initializer 0x142a10f80 and its atexit
// destructor 0x142b900d0.
SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetDistance("fCombatTargetSelectorFocusTargetDistance", 512.0f);
}   // namespace f4m_142b900d0

// @f4 0x142b90110
namespace f4m_142b90110 {
// src: PC_PDB_2019 0x142a10ff0: fCombatTargetSelectorFocusTargetLastAttackTime. One definition, two functions: its dynamic initializer 0x142a10ff0 and its atexit
// destructor 0x142b90110.
SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetLastAttackTime("fCombatTargetSelectorFocusTargetLastAttackTime", 5.0f);
}   // namespace f4m_142b90110

// @f4 0x142b90150
namespace f4m_142b90150 {
// src: PC_PDB_2019 0x142a11060: fCombatTargetSelectorLastAttackTimeLimit. One definition, two functions: its dynamic initializer 0x142a11060 and its atexit
// destructor 0x142b90150.
SettingT<GameSettingCollection> fCombatTargetSelectorLastAttackTimeLimit("fCombatTargetSelectorLastAttackTimeLimit", 5.0f);
}   // namespace f4m_142b90150

// @f4 0x142b90190
namespace f4m_142b90190 {
// src: PC_PDB_2019 0x142a110d0: fCombatTargetSelectorLastKnownTimeLimit. One definition, two functions: its dynamic initializer 0x142a110d0 and its atexit
// destructor 0x142b90190.
SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeLimit("fCombatTargetSelectorLastKnownTimeLimit", 1.0f);
}   // namespace f4m_142b90190

// @f4 0x142b901d0
namespace f4m_142b901d0 {
// src: PC_PDB_2019 0x142a11140: fCombatTargetSelectorLastKnownTimeMax. One definition, two functions: its dynamic initializer 0x142a11140 and its atexit
// destructor 0x142b901d0.
SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeMax("fCombatTargetSelectorLastKnownTimeMax", 120.0f);
}   // namespace f4m_142b901d0

// @f4 0x142b90210
namespace f4m_142b90210 {
// src: PC_PDB_2019 0x142a111b0: fCombatTargetSelectorLastSuspectedTimeLimit. One definition, two functions: its dynamic initializer 0x142a111b0 and its atexit
// destructor 0x142b90210.
SettingT<GameSettingCollection> fCombatTargetSelectorLastSuspectedTimeLimit("fCombatTargetSelectorLastSuspectedTimeLimit", 30.0f);
}   // namespace f4m_142b90210

// @f4 0x142b90250
namespace f4m_142b90250 {
// src: PC_PDB_2019 0x142a11220: fCombatTargetSelectorOptimalRangeMult. One definition, two functions: its dynamic initializer 0x142a11220 and its atexit
// destructor 0x142b90250.
SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeMult("fCombatTargetSelectorOptimalRangeMult", 0.5f);
}   // namespace f4m_142b90250

// @f4 0x142b90290
namespace f4m_142b90290 {
// src: PC_PDB_2019 0x142a11290: fCombatTargetSelectorOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x142a11290 and its atexit
// destructor 0x142b90290.
SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeOffset("fCombatTargetSelectorOptimalRangeOffset", 384.0f);
}   // namespace f4m_142b90290

// @f4 0x142b902d0
namespace f4m_142b902d0 {
// src: PC_PDB_2019 0x142a11300: fCombatTargetSelectorRecentLOSTimeLimit. One definition, two functions: its dynamic initializer 0x142a11300 and its atexit
// destructor 0x142b902d0.
SettingT<GameSettingCollection> fCombatTargetSelectorRecentLOSTimeLimit("fCombatTargetSelectorRecentLOSTimeLimit", 2.0f);
}   // namespace f4m_142b902d0

// @f4 0x142b90310
namespace f4m_142b90310 {
// src: PC_PDB_2019 0x142a11370: fCombatTargetSelectorScore360LOS. One definition, two functions: its dynamic initializer 0x142a11370 and its atexit
// destructor 0x142b90310.
SettingT<GameSettingCollection> fCombatTargetSelectorScore360LOS("fCombatTargetSelectorScore360LOS", 1000.0f);
}   // namespace f4m_142b90310

// @f4 0x142b90350
namespace f4m_142b90350 {
// src: PC_PDB_2019 0x142a113e0: fCombatTargetSelectorScoreCurrentTarget. One definition, two functions: its dynamic initializer 0x142a113e0 and its atexit
// destructor 0x142b90350.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreCurrentTarget("fCombatTargetSelectorScoreCurrentTarget", 100.0f);
}   // namespace f4m_142b90350

// @f4 0x142b90390
namespace f4m_142b90390 {
// src: PC_PDB_2019 0x142a11450: fCombatTargetSelectorScoreDistanceMax. One definition, two functions: its dynamic initializer 0x142a11450 and its atexit
// destructor 0x142b90390.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMax("fCombatTargetSelectorScoreDistanceMax", 1000.0f);
}   // namespace f4m_142b90390

// @f4 0x142b903d0
namespace f4m_142b903d0 {
// src: PC_PDB_2019 0x142a114c0: fCombatTargetSelectorScoreDistanceMin. One definition, two functions: its dynamic initializer 0x142a114c0 and its atexit
// destructor 0x142b903d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMin("fCombatTargetSelectorScoreDistanceMin", 1250.0f);
}   // namespace f4m_142b903d0

// @f4 0x142b90410
namespace f4m_142b90410 {
// src: PC_PDB_2019 0x142a11530: fCombatTargetSelectorScoreFocusTarget. One definition, two functions: its dynamic initializer 0x142a11530 and its atexit
// destructor 0x142b90410.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreFocusTarget("fCombatTargetSelectorScoreFocusTarget", -500.0f);
}   // namespace f4m_142b90410

// @f4 0x142b90450
namespace f4m_142b90450 {
// src: PC_PDB_2019 0x142a115a0: fCombatTargetSelectorScoreLastKnownTime. One definition, two functions: its dynamic initializer 0x142a115a0 and its atexit
// destructor 0x142b90450.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreLastKnownTime("fCombatTargetSelectorScoreLastKnownTime", -1.0f);
}   // namespace f4m_142b90450

// @f4 0x142b90490
namespace f4m_142b90490 {
// src: PC_PDB_2019 0x142a11610: fCombatTargetSelectorScorePreferredTarget. One definition, two functions: its dynamic initializer 0x142a11610 and its atexit
// destructor 0x142b90490.
SettingT<GameSettingCollection> fCombatTargetSelectorScorePreferredTarget("fCombatTargetSelectorScorePreferredTarget", 10000.0f);
}   // namespace f4m_142b90490

// @f4 0x142b904d0
namespace f4m_142b904d0 {
// src: PC_PDB_2019 0x142a11680: fCombatTargetSelectorScoreTargetBehind. One definition, two functions: its dynamic initializer 0x142a11680 and its atexit
// destructor 0x142b904d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetBehind("fCombatTargetSelectorScoreTargetBehind ", 100.0f);
}   // namespace f4m_142b904d0

// @f4 0x142b90510
namespace f4m_142b90510 {
// src: PC_PDB_2019 0x142a116f0: fCombatTargetSelectorScoreTargetClose. One definition, two functions: its dynamic initializer 0x142a116f0 and its atexit
// destructor 0x142b90510.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetClose("fCombatTargetSelectorScoreTargetClose", 50.0f);
}   // namespace f4m_142b90510

// @f4 0x142b90550
namespace f4m_142b90550 {
// src: PC_PDB_2019 0x142a11760: fCombatTargetSelectorScoreTargetDirection. One definition, two functions: its dynamic initializer 0x142a11760 and its atexit
// destructor 0x142b90550.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDirection("fCombatTargetSelectorScoreTargetDirection", 100.0f);
}   // namespace f4m_142b90550

// @f4 0x142b90590
namespace f4m_142b90590 {
// src: PC_PDB_2019 0x142a117d0: fCombatTargetSelectorScoreTargetDying. One definition, two functions: its dynamic initializer 0x142a117d0 and its atexit
// destructor 0x142b90590.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDying("fCombatTargetSelectorScoreTargetDying", -500.0f);
}   // namespace f4m_142b90590

// @f4 0x142b905d0
namespace f4m_142b905d0 {
// src: PC_PDB_2019 0x142a11840: fCombatTargetSelectorScoreTargetEngaged. One definition, two functions: its dynamic initializer 0x142a11840 and its atexit
// destructor 0x142b905d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetEngaged("fCombatTargetSelectorScoreTargetEngaged", 100.0f);
}   // namespace f4m_142b905d0

// @f4 0x142b90610
namespace f4m_142b90610 {
// src: PC_PDB_2019 0x142a118b0: fCombatTargetSelectorScoreTargetFleeing. One definition, two functions: its dynamic initializer 0x142a118b0 and its atexit
// destructor 0x142b90610.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetFleeing("fCombatTargetSelectorScoreTargetFleeing", -500.0f);
}   // namespace f4m_142b90610

// @f4 0x142b90650
namespace f4m_142b90650 {
// src: PC_PDB_2019 0x142a11920: fCombatTargetSelectorScoreTargetMountedMelee. One definition, two functions: its dynamic initializer 0x142a11920 and its atexit
// destructor 0x142b90650.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetMountedMelee("fCombatTargetSelectorScoreTargetMountedMelee", -1000.0f);
}   // namespace f4m_142b90650

// @f4 0x142b90690
namespace f4m_142b90690 {
// src: PC_PDB_2019 0x142a11990: fCombatTargetSelectorScoreTargetSharedBonus. One definition, two functions: its dynamic initializer 0x142a11990 and its atexit
// destructor 0x142b90690.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedBonus("fCombatTargetSelectorScoreTargetSharedBonus", 50.0f);
}   // namespace f4m_142b90690

// @f4 0x142b906d0
namespace f4m_142b906d0 {
// src: PC_PDB_2019 0x142a11a00: fCombatTargetSelectorScoreTargetSharedPenalty. One definition, two functions: its dynamic initializer 0x142a11a00 and its atexit
// destructor 0x142b906d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedPenalty("fCombatTargetSelectorScoreTargetSharedPenalty", -100.0f);
}   // namespace f4m_142b906d0

// @f4 0x142b90710
namespace f4m_142b90710 {
// src: PC_PDB_2019 0x142a11a70: fCombatTargetSelectorScoreTargetSpaceInvalid. One definition, two functions: its dynamic initializer 0x142a11a70 and its atexit
// destructor 0x142b90710.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSpaceInvalid("fCombatTargetSelectorScoreTargetSpaceInvalid", -2500.0f);
}   // namespace f4m_142b90710

// @f4 0x142b90750
namespace f4m_142b90750 {
// src: PC_PDB_2019 0x142a11ae0: fCombatTargetSelectorScoreTargetUnreachable. One definition, two functions: its dynamic initializer 0x142a11ae0 and its atexit
// destructor 0x142b90750.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetUnreachable("fCombatTargetSelectorScoreTargetUnreachable", -2000.0f);
}   // namespace f4m_142b90750

// @f4 0x142b90790
namespace f4m_142b90790 {
// src: PC_PDB_2019 0x142a11b50: fCombatTargetSelectorScoreThreatPercent1. One definition, two functions: its dynamic initializer 0x142a11b50 and its atexit
// destructor 0x142b90790.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent1("fCombatTargetSelectorScoreThreatPercent1", -500.0f);
}   // namespace f4m_142b90790

// @f4 0x142b907d0
namespace f4m_142b907d0 {
// src: PC_PDB_2019 0x142a11bc0: fCombatTargetSelectorScoreThreatPercent2. One definition, two functions: its dynamic initializer 0x142a11bc0 and its atexit
// destructor 0x142b907d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent2("fCombatTargetSelectorScoreThreatPercent2", -250.0f);
}   // namespace f4m_142b907d0

// @f4 0x142b90810
namespace f4m_142b90810 {
// src: PC_PDB_2019 0x142a11c30: fCombatTargetSelectorScoreThreatPercent3. One definition, two functions: its dynamic initializer 0x142a11c30 and its atexit
// destructor 0x142b90810.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent3("fCombatTargetSelectorScoreThreatPercent3", 0.0f);
}   // namespace f4m_142b90810

// @f4 0x142b90850
namespace f4m_142b90850 {
// src: PC_PDB_2019 0x142a11ca0: fCombatTargetSelectorScoreThreatPercent4. One definition, two functions: its dynamic initializer 0x142a11ca0 and its atexit
// destructor 0x142b90850.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent4("fCombatTargetSelectorScoreThreatPercent4", 150.0f);
}   // namespace f4m_142b90850

// @f4 0x142b90890
namespace f4m_142b90890 {
// src: PC_PDB_2019 0x142a11d10: fCombatTargetSelectorScoreThreatPercent5. One definition, two functions: its dynamic initializer 0x142a11d10 and its atexit
// destructor 0x142b90890.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent5("fCombatTargetSelectorScoreThreatPercent5", 250.0f);
}   // namespace f4m_142b90890

// @f4 0x142b908d0
namespace f4m_142b908d0 {
// src: PC_PDB_2019 0x142a11d80: fCombatTargetSelectorScoreUndetected. One definition, two functions: its dynamic initializer 0x142a11d80 and its atexit
// destructor 0x142b908d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreUndetected("fCombatTargetSelectorScoreUndetected", -100000.0f);
}   // namespace f4m_142b908d0

// @f4 0x142b90910
namespace f4m_142b90910 {
// src: PC_PDB_2019 0x142a11df0: fCombatTargetSelectorScoreWeaponType. One definition, two functions: its dynamic initializer 0x142a11df0 and its atexit
// destructor 0x142b90910.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreWeaponType("fCombatTargetSelectorScoreWeaponType", 100.0f);
}   // namespace f4m_142b90910

// @f4 0x142b90950
namespace f4m_142b90950 {
// src: PC_PDB_2019 0x142a11e60: fCombatTargetSelectorSwitchedUpdateTime. One definition, two functions: its dynamic initializer 0x142a11e60 and its atexit
// destructor 0x142b90950.
SettingT<GameSettingCollection> fCombatTargetSelectorSwitchedUpdateTime("fCombatTargetSelectorSwitchedUpdateTime", 3.0f);
}   // namespace f4m_142b90950

// @f4 0x142b90990
namespace f4m_142b90990 {
// src: PC_PDB_2019 0x142a11ed0: fCombatTargetSelectorTargetBehindLastAttackTime. One definition, two functions: its dynamic initializer 0x142a11ed0 and its atexit
// destructor 0x142b90990.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetBehindLastAttackTime("fCombatTargetSelectorTargetBehindLastAttackTime", 5.0f);
}   // namespace f4m_142b90990

// @f4 0x142b909d0
namespace f4m_142b909d0 {
// src: PC_PDB_2019 0x142a11f40: fCombatTargetSelectorTargetCloseDistance. One definition, two functions: its dynamic initializer 0x142a11f40 and its atexit
// destructor 0x142b909d0.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetCloseDistance("fCombatTargetSelectorTargetCloseDistance", 256.0f);
}   // namespace f4m_142b909d0

// @f4 0x142b90a10
namespace f4m_142b90a10 {
// src: PC_PDB_2019 0x142a11fb0: fCombatTargetSelectorTargetDirectionCone. One definition, two functions: its dynamic initializer 0x142a11fb0 and its atexit
// destructor 0x142b90a10.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetDirectionCone("fCombatTargetSelectorTargetDirectionCone", 120.0f);
}   // namespace f4m_142b90a10

// @f4 0x142b90a50
namespace f4m_142b90a50 {
// src: PC_PDB_2019 0x142a12020: fCombatTargetSelectorThreatDistanceMax. One definition, two functions: its dynamic initializer 0x142a12020 and its atexit
// destructor 0x142b90a50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMax("fCombatTargetSelectorThreatDistanceMax", 3072.0f);
}   // namespace f4m_142b90a50

// @f4 0x142b90a90
namespace f4m_142b90a90 {
// src: PC_PDB_2019 0x142a12090: fCombatTargetSelectorThreatDistanceMin. One definition, two functions: its dynamic initializer 0x142a12090 and its atexit
// destructor 0x142b90a90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMin("fCombatTargetSelectorThreatDistanceMin", 1536.0f);
}   // namespace f4m_142b90a90

// @f4 0x142b90ad0
namespace f4m_142b90ad0 {
// src: PC_PDB_2019 0x142a12100: fCombatTargetSelectorThreatDistanceMultMax. One definition, two functions: its dynamic initializer 0x142a12100 and its atexit
// destructor 0x142b90ad0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMax("fCombatTargetSelectorThreatDistanceMultMax", 0.25f);
}   // namespace f4m_142b90ad0

// @f4 0x142b90b10
namespace f4m_142b90b10 {
// src: PC_PDB_2019 0x142a12170: fCombatTargetSelectorThreatDistanceMultMin. One definition, two functions: its dynamic initializer 0x142a12170 and its atexit
// destructor 0x142b90b10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMin("fCombatTargetSelectorThreatDistanceMultMin", 1.0f);
}   // namespace f4m_142b90b10

// @f4 0x142b90b50
namespace f4m_142b90b50 {
// src: PC_PDB_2019 0x142a121e0: fCombatTargetSelectorThreatEngagedDistanceOffset. One definition, two functions: its dynamic initializer 0x142a121e0 and its atexit
// destructor 0x142b90b50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatEngagedDistanceOffset("fCombatTargetSelectorThreatEngagedDistanceOffset", 768.0f);
}   // namespace f4m_142b90b50

// @f4 0x142b90b90
namespace f4m_142b90b90 {
// src: PC_PDB_2019 0x142a12250: fCombatTargetSelectorThreatPercent1. One definition, two functions: its dynamic initializer 0x142a12250 and its atexit
// destructor 0x142b90b90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent1("fCombatTargetSelectorThreatPercent1", 0.01f);
}   // namespace f4m_142b90b90

// @f4 0x142b90bd0
namespace f4m_142b90bd0 {
// src: PC_PDB_2019 0x142a122c0: fCombatTargetSelectorThreatPercent2. One definition, two functions: its dynamic initializer 0x142a122c0 and its atexit
// destructor 0x142b90bd0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent2("fCombatTargetSelectorThreatPercent2", 0.05f);
}   // namespace f4m_142b90bd0

// @f4 0x142b90c10
namespace f4m_142b90c10 {
// src: PC_PDB_2019 0x142a12330: fCombatTargetSelectorThreatPercent3. One definition, two functions: its dynamic initializer 0x142a12330 and its atexit
// destructor 0x142b90c10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent3("fCombatTargetSelectorThreatPercent3", 0.1f);
}   // namespace f4m_142b90c10

// @f4 0x142b90c50
namespace f4m_142b90c50 {
// src: PC_PDB_2019 0x142a123a0: fCombatTargetSelectorThreatPercent4. One definition, two functions: its dynamic initializer 0x142a123a0 and its atexit
// destructor 0x142b90c50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent4("fCombatTargetSelectorThreatPercent4", 0.25f);
}   // namespace f4m_142b90c50

// @f4 0x142b90c90
namespace f4m_142b90c90 {
// src: PC_PDB_2019 0x142a12410: fCombatTargetSelectorThreatPercent5. One definition, two functions: its dynamic initializer 0x142a12410 and its atexit
// destructor 0x142b90c90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent5("fCombatTargetSelectorThreatPercent5", 0.5f);
}   // namespace f4m_142b90c90

// @f4 0x142b90cd0
namespace f4m_142b90cd0 {
// src: PC_PDB_2019 0x142a12480: fCombatTargetSelectorThreatPercentMemberHealthMultMax. One definition, two functions: its dynamic initializer 0x142a12480 and its atexit
// destructor 0x142b90cd0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMax("fCombatTargetSelectorThreatPercentMemberHealthMultMax", 0.33f);
}   // namespace f4m_142b90cd0

// @f4 0x142b90d10
namespace f4m_142b90d10 {
// src: PC_PDB_2019 0x142a124f0: fCombatTargetSelectorThreatPercentMemberHealthMultMin. One definition, two functions: its dynamic initializer 0x142a124f0 and its atexit
// destructor 0x142b90d10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMin("fCombatTargetSelectorThreatPercentMemberHealthMultMin", 0.1f);
}   // namespace f4m_142b90d10

// @f4 0x142b90d50
namespace f4m_142b90d50 {
// src: PC_PDB_2019 0x142a12560: fCombatTargetSelectorUpdateTime. One definition, two functions: its dynamic initializer 0x142a12560 and its atexit
// destructor 0x142b90d50.
SettingT<GameSettingCollection> fCombatTargetSelectorUpdateTime("fCombatTargetSelectorUpdateTime", 1.0f);
}   // namespace f4m_142b90d50

// @f4 0x142b90d90
namespace f4m_142b90d90 {
// src: PC_PDB_2019 0x142a125d0: fCombatTargetThreatenedDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a125d0 and its atexit
// destructor 0x142b90d90.
SettingT<GameSettingCollection> fCombatTargetThreatenedDistanceThreshold("fCombatTargetThreatenedDistanceThreshold", 512.0f);
}   // namespace f4m_142b90d90

// @f4 0x142b90dd0
namespace f4m_142b90dd0 {
// src: PC_PDB_2019 0x142a12640: fCombatTargetValidLastSeenTime. One definition, two functions: its dynamic initializer 0x142a12640 and its atexit
// destructor 0x142b90dd0.
SettingT<GameSettingCollection> fCombatTargetValidLastSeenTime("fCombatTargetValidLastSeenTime", 60.0f);
}   // namespace f4m_142b90dd0

// @f4 0x142b90e10
namespace f4m_142b90e10 {
// src: PC_PDB_2019 0x142a126b0: fCombatTargetVisibilityDecayRate. One definition, two functions: its dynamic initializer 0x142a126b0 and its atexit
// destructor 0x142b90e10.
SettingT<GameSettingCollection> fCombatTargetVisibilityDecayRate("fCombatTargetVisibilityDecayRate", 0.1f);
}   // namespace f4m_142b90e10

// @f4 0x142b90e50
namespace f4m_142b90e50 {
// src: PC_PDB_2019 0x142a12720: fCombatTargetVisibilityGrowthRate. One definition, two functions: its dynamic initializer 0x142a12720 and its atexit
// destructor 0x142b90e50.
SettingT<GameSettingCollection> fCombatTargetVisibilityGrowthRate("fCombatTargetVisibilityGrowthRate", 0.15f);
}   // namespace f4m_142b90e50

// @f4 0x142b90e90
namespace f4m_142b90e90 {
// src: PC_PDB_2019 0x142a12790: fCombatThreatAnticipateTime. One definition, two functions: its dynamic initializer 0x142a12790 and its atexit
// destructor 0x142b90e90.
SettingT<GameSettingCollection> fCombatThreatAnticipateTime("fCombatThreatAnticipateTime", 1.0f);
}   // namespace f4m_142b90e90

// @f4 0x142b90ed0
namespace f4m_142b90ed0 {
// src: PC_PDB_2019 0x142a12800: fCombatThreatBufferRadius. One definition, two functions: its dynamic initializer 0x142a12800 and its atexit
// destructor 0x142b90ed0.
SettingT<GameSettingCollection> fCombatThreatBufferRadius("fCombatThreatBufferRadius", 16.0f);
}   // namespace f4m_142b90ed0

// @f4 0x142b90f10
namespace f4m_142b90f10 {
// src: PC_PDB_2019 0x142a12870: fCombatThreatCacheVelocityTime. One definition, two functions: its dynamic initializer 0x142a12870 and its atexit
// destructor 0x142b90f10.
SettingT<GameSettingCollection> fCombatThreatCacheVelocityTime("fCombatThreatCacheVelocityTime", 0.33f);
}   // namespace f4m_142b90f10

// @f4 0x142b90f50
namespace f4m_142b90f50 {
// src: PC_PDB_2019 0x142a128e0: fCombatThreatCheckLocationTime. One definition, two functions: its dynamic initializer 0x142a128e0 and its atexit
// destructor 0x142b90f50.
SettingT<GameSettingCollection> fCombatThreatCheckLocationTime("fCombatThreatCheckLocationTime", 3.0f);
}   // namespace f4m_142b90f50

// @f4 0x142b90f90
namespace f4m_142b90f90 {
// src: PC_PDB_2019 0x142a12950: fCombatThreatCollisionMaximumMoveTime. One definition, two functions: its dynamic initializer 0x142a12950 and its atexit
// destructor 0x142b90f90.
SettingT<GameSettingCollection> fCombatThreatCollisionMaximumMoveTime("fCombatThreatCollisionMaximumMoveTime", 0.5f);
}   // namespace f4m_142b90f90

// @f4 0x142b90fd0
namespace f4m_142b90fd0 {
// src: PC_PDB_2019 0x142a129c0: fCombatThreatDangerousObjectHealth. One definition, two functions: its dynamic initializer 0x142a129c0 and its atexit
// destructor 0x142b90fd0.
SettingT<GameSettingCollection> fCombatThreatDangerousObjectHealth("fCombatThreatDangerousObjectHealth", 30.0f);
}   // namespace f4m_142b90fd0
