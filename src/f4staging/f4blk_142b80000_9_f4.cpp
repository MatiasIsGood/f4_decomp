// src/f4staging/f4blk_142b80000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b89010
namespace f4m_142b89010 {
// src: PC_PDB_2019 0x142a04a30: fCombatMaintainOptimalRangeLateralRotateMult. One definition, two functions: its dynamic initializer 0x142a04a30 and its atexit
// destructor 0x142b89010.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralRotateMult("fCombatMaintainOptimalRangeLateralRotateMult", 2.0f);
}   // namespace f4m_142b89010

// @f4 0x142b89050
namespace f4m_142b89050 {
// src: PC_PDB_2019 0x142a04aa0: fCombatMaintainOptimalRangeLocationWidthMult. One definition, two functions: its dynamic initializer 0x142a04aa0 and its atexit
// destructor 0x142b89050.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLocationWidthMult("fCombatMaintainOptimalRangeLocationWidthMult", 2.0f);
}   // namespace f4m_142b89050

// @f4 0x142b89090
namespace f4m_142b89090 {
// src: PC_PDB_2019 0x142a04b10: fCombatMaintainOptimalRangeMaxBackwardAngle. One definition, two functions: its dynamic initializer 0x142a04b10 and its atexit
// destructor 0x142b89090.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxBackwardAngle("fCombatMaintainOptimalRangeMaxBackwardAngle", 60.0f);
}   // namespace f4m_142b89090

// @f4 0x142b890d0
namespace f4m_142b890d0 {
// src: PC_PDB_2019 0x142a04b80: fCombatMaintainOptimalRangeMaxForwardAngle. One definition, two functions: its dynamic initializer 0x142a04b80 and its atexit
// destructor 0x142b890d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxForwardAngle("fCombatMaintainOptimalRangeMaxForwardAngle", 30.0f);
}   // namespace f4m_142b890d0

// @f4 0x142b89110
namespace f4m_142b89110 {
// src: PC_PDB_2019 0x142a04bf0: fCombatMaintainOptimalRangeMinBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04bf0 and its atexit
// destructor 0x142b89110.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinBackwardDistance("fCombatMaintainOptimalRangeMinBackwardDistance", 64.0f);
}   // namespace f4m_142b89110

// @f4 0x142b89150
namespace f4m_142b89150 {
// src: PC_PDB_2019 0x142a04c60: fCombatMaintainOptimalRangeMinForwardDistance. One definition, two functions: its dynamic initializer 0x142a04c60 and its atexit
// destructor 0x142b89150.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinForwardDistance("fCombatMaintainOptimalRangeMinForwardDistance", 512.0f);
}   // namespace f4m_142b89150

// @f4 0x142b89190
namespace f4m_142b89190 {
// src: PC_PDB_2019 0x142a04cd0: fCombatMaintainOptimalRangeOffsetAngle. One definition, two functions: its dynamic initializer 0x142a04cd0 and its atexit
// destructor 0x142b89190.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetAngle("fCombatMaintainOptimalRangeOffsetAngle", 8.0f);
}   // namespace f4m_142b89190

// @f4 0x142b891d0
namespace f4m_142b891d0 {
// src: PC_PDB_2019 0x142a04d40: fCombatMaintainOptimalRangeOffsetMaxRotateMult. One definition, two functions: its dynamic initializer 0x142a04d40 and its atexit
// destructor 0x142b891d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetMaxRotateMult("fCombatMaintainOptimalRangeOffsetMaxRotateMult", 0.5f);
}   // namespace f4m_142b891d0

// @f4 0x142b89210
namespace f4m_142b89210 {
// src: PC_PDB_2019 0x142a04db0: fCombatMaintainOptimalRangeRepathBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04db0 and its atexit
// destructor 0x142b89210.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathBackwardDistance("fCombatMaintainOptimalRangeRepathBackwardDistance", 256.0f);
}   // namespace f4m_142b89210

// @f4 0x142b89250
namespace f4m_142b89250 {
// src: PC_PDB_2019 0x142a04e20: fCombatMaintainOptimalRangeRepathForwardDistance. One definition, two functions: its dynamic initializer 0x142a04e20 and its atexit
// destructor 0x142b89250.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathForwardDistance("fCombatMaintainOptimalRangeRepathForwardDistance", 128.0f);
}   // namespace f4m_142b89250

// @f4 0x142b89290
namespace f4m_142b89290 {
// src: PC_PDB_2019 0x142a04e90: fCombatMaintainOptimalRangeRepathMinDistance. One definition, two functions: its dynamic initializer 0x142a04e90 and its atexit
// destructor 0x142b89290.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathMinDistance("fCombatMaintainOptimalRangeRepathMinDistance", 192.0f);
}   // namespace f4m_142b89290

// @f4 0x142b892d0
namespace f4m_142b892d0 {
// src: PC_PDB_2019 0x142a04f00: fCombatMaintainOptimalRangeRepathTime. One definition, two functions: its dynamic initializer 0x142a04f00 and its atexit
// destructor 0x142b892d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathTime("fCombatMaintainOptimalRangeRepathTime", 2.5f);
}   // namespace f4m_142b892d0

// @f4 0x142b89310
namespace f4m_142b89310 {
// src: PC_PDB_2019 0x142a04f70: fCombatMaintainOptimalRangeStopMultBackward. One definition, two functions: its dynamic initializer 0x142a04f70 and its atexit
// destructor 0x142b89310.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultBackward("fCombatMaintainOptimalRangeStopMultBackward", 0.25f);
}   // namespace f4m_142b89310

// @f4 0x142b89350
namespace f4m_142b89350 {
// src: PC_PDB_2019 0x142a04fe0: fCombatMaintainOptimalRangeStopMultForward. One definition, two functions: its dynamic initializer 0x142a04fe0 and its atexit
// destructor 0x142b89350.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultForward("fCombatMaintainOptimalRangeStopMultForward", 0.75f);
}   // namespace f4m_142b89350

// @f4 0x142b89390
namespace f4m_142b89390 {
// src: PC_PDB_2019 0x142a05050: fCombatMaintainOptimalRangeSwitchDirectionAimAngle. One definition, two functions: its dynamic initializer 0x142a05050 and its atexit
// destructor 0x142b89390.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAimAngle("fCombatMaintainOptimalRangeSwitchDirectionAimAngle", 1.0f);
}   // namespace f4m_142b89390

// @f4 0x142b893d0
namespace f4m_142b893d0 {
// src: PC_PDB_2019 0x142a050c0: fCombatMaintainOptimalRangeSwitchDirectionAngle. One definition, two functions: its dynamic initializer 0x142a050c0 and its atexit
// destructor 0x142b893d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAngle("fCombatMaintainOptimalRangeSwitchDirectionAngle", 2.0f);
}   // namespace f4m_142b893d0

// @f4 0x142b89410
namespace f4m_142b89410 {
// src: PC_PDB_2019 0x142a05130: fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle. One definition, two functions: its dynamic initializer 0x142a05130 and its atexit
// destructor 0x142b89410.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle("fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle", 1.0f);
}   // namespace f4m_142b89410

// @f4 0x142b89450
namespace f4m_142b89450 {
// src: PC_PDB_2019 0x142a051a0: fCombatMaximumOptimalRange. One definition, two functions: its dynamic initializer 0x142a051a0 and its atexit
// destructor 0x142b89450.
SettingT<GameSettingCollection> fCombatMaximumOptimalRange("fCombatMaximumOptimalRange", 4096.0f);
}   // namespace f4m_142b89450

// @f4 0x142b89490
namespace f4m_142b89490 {
// src: PC_PDB_2019 0x142a05210: fCombatMaximumOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05210 and its atexit
// destructor 0x142b89490.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMax("fCombatMaximumOptimalRangeMultMax", 1.33f);
}   // namespace f4m_142b89490

// @f4 0x142b894d0
namespace f4m_142b894d0 {
// src: PC_PDB_2019 0x142a05280: fCombatMaximumOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05280 and its atexit
// destructor 0x142b894d0.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMid("fCombatMaximumOptimalRangeMultMid", 1.0f);
}   // namespace f4m_142b894d0

// @f4 0x142b89510
namespace f4m_142b89510 {
// src: PC_PDB_2019 0x142a052f0: fCombatMaximumOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a052f0 and its atexit
// destructor 0x142b89510.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMin("fCombatMaximumOptimalRangeMultMin", 0.67f);
}   // namespace f4m_142b89510

// @f4 0x142b89550
namespace f4m_142b89550 {
// src: PC_PDB_2019 0x142a05360: fCombatMaximumProjectileRange. One definition, two functions: its dynamic initializer 0x142a05360 and its atexit
// destructor 0x142b89550.
SettingT<GameSettingCollection> fCombatMaximumProjectileRange("fCombatMaximumProjectileRange", 6400.0f);
}   // namespace f4m_142b89550

// @f4 0x142b89590
namespace f4m_142b89590 {
// src: PC_PDB_2019 0x142a053d0: fCombatMaximumRange. One definition, two functions: its dynamic initializer 0x142a053d0 and its atexit
// destructor 0x142b89590.
SettingT<GameSettingCollection> fCombatMaximumRange("fCombatMaximumRange", 6400.0f);
}   // namespace f4m_142b89590

// @f4 0x142b895d0
namespace f4m_142b895d0 {
// src: PC_PDB_2019 0x142a05440: fCombatMeleeIdleQuickTime. One definition, two functions: its dynamic initializer 0x142a05440 and its atexit
// destructor 0x142b895d0.
SettingT<GameSettingCollection> fCombatMeleeIdleQuickTime("fCombatMeleeIdleQuickTime", 0.05f);
}   // namespace f4m_142b895d0

// @f4 0x142b89610
namespace f4m_142b89610 {
// src: PC_PDB_2019 0x142a054b0: fCombatMeleeIdleTime. One definition, two functions: its dynamic initializer 0x142a054b0 and its atexit
// destructor 0x142b89610.
SettingT<GameSettingCollection> fCombatMeleeIdleTime("fCombatMeleeIdleTime", 0.25f);
}   // namespace f4m_142b89610

// @f4 0x142b89650
namespace f4m_142b89650 {
// src: PC_PDB_2019 0x142a05520: fCombatMeleeTrackTargetDistanceMax. One definition, two functions: its dynamic initializer 0x142a05520 and its atexit
// destructor 0x142b89650.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMax("fCombatMeleeTrackTargetDistanceMax", 512.0f);
}   // namespace f4m_142b89650

// @f4 0x142b89690
namespace f4m_142b89690 {
// src: PC_PDB_2019 0x142a05590: fCombatMeleeTrackTargetDistanceMin. One definition, two functions: its dynamic initializer 0x142a05590 and its atexit
// destructor 0x142b89690.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMin("fCombatMeleeTrackTargetDistanceMin", 128.0f);
}   // namespace f4m_142b89690

// @f4 0x142b896d0
namespace f4m_142b896d0 {
// src: PC_PDB_2019 0x142a05600: fCombatOffensiveBashChanceMax. One definition, two functions: its dynamic initializer 0x142a05600 and its atexit
// destructor 0x142b896d0.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMax("fCombatOffensiveBashChanceMax", 0.05f);
}   // namespace f4m_142b896d0

// @f4 0x142b89710
namespace f4m_142b89710 {
// src: PC_PDB_2019 0x142a05670: fCombatOffensiveBashChanceMin. One definition, two functions: its dynamic initializer 0x142a05670 and its atexit
// destructor 0x142b89710.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMin("fCombatOffensiveBashChanceMin", 0.0f);
}   // namespace f4m_142b89710

// @f4 0x142b89750
namespace f4m_142b89750 {
// src: PC_PDB_2019 0x142a056e0: fCombatOptimalActiveMaxRangeMax. One definition, two functions: its dynamic initializer 0x142a056e0 and its atexit
// destructor 0x142b89750.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeMax("fCombatOptimalActiveMaxRangeMax", 3072.0f);
}   // namespace f4m_142b89750

// @f4 0x142b89790
namespace f4m_142b89790 {
// src: PC_PDB_2019 0x142a05750: fCombatOptimalActiveMaxRangeOffset. One definition, two functions: its dynamic initializer 0x142a05750 and its atexit
// destructor 0x142b89790.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeOffset("fCombatOptimalActiveMaxRangeOffset", 0.0f);
}   // namespace f4m_142b89790

// @f4 0x142b897d0
namespace f4m_142b897d0 {
// src: PC_PDB_2019 0x142a057c0: fCombatOptimalActiveMinRangeMult. One definition, two functions: its dynamic initializer 0x142a057c0 and its atexit
// destructor 0x142b897d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeMult("fCombatOptimalActiveMinRangeMult", 0.33f);
}   // namespace f4m_142b897d0

// @f4 0x142b89810
namespace f4m_142b89810 {
// src: PC_PDB_2019 0x142a05830: fCombatOptimalActiveMinRangeOffset. One definition, two functions: its dynamic initializer 0x142a05830 and its atexit
// destructor 0x142b89810.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeOffset("fCombatOptimalActiveMinRangeOffset", 1024.0f);
}   // namespace f4m_142b89810

// @f4 0x142b89850
namespace f4m_142b89850 {
// src: PC_PDB_2019 0x142a058a0: fCombatOptimalActiveMinimumRangeMax. One definition, two functions: its dynamic initializer 0x142a058a0 and its atexit
// destructor 0x142b89850.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMax("fCombatOptimalActiveMinimumRangeMax", 64.0f);
}   // namespace f4m_142b89850

// @f4 0x142b89890
namespace f4m_142b89890 {
// src: PC_PDB_2019 0x142a05910: fCombatOptimalActiveMinimumRangeMid. One definition, two functions: its dynamic initializer 0x142a05910 and its atexit
// destructor 0x142b89890.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMid("fCombatOptimalActiveMinimumRangeMid", 128.0f);
}   // namespace f4m_142b89890

// @f4 0x142b898d0
namespace f4m_142b898d0 {
// src: PC_PDB_2019 0x142a05980: fCombatOptimalActiveMinimumRangeMin. One definition, two functions: its dynamic initializer 0x142a05980 and its atexit
// destructor 0x142b898d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMin("fCombatOptimalActiveMinimumRangeMin", 384.0f);
}   // namespace f4m_142b898d0

// @f4 0x142b89910
namespace f4m_142b89910 {
// src: PC_PDB_2019 0x142a059f0: fCombatOptimalActiveRangeActorOffset. One definition, two functions: its dynamic initializer 0x142a059f0 and its atexit
// destructor 0x142b89910.
SettingT<GameSettingCollection> fCombatOptimalActiveRangeActorOffset("fCombatOptimalActiveRangeActorOffset", 128.0f);
}   // namespace f4m_142b89910

// @f4 0x142b89950
namespace f4m_142b89950 {
// src: PC_PDB_2019 0x142a05a60: fCombatOptimalMaxRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05a60 and its atexit
// destructor 0x142b89950.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMin("fCombatOptimalMaxRangeOffsetMin", 128.0f);
}   // namespace f4m_142b89950

// @f4 0x142b89990
namespace f4m_142b89990 {
// src: PC_PDB_2019 0x142a05ad0: fCombatOptimalMaxRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05ad0 and its atexit
// destructor 0x142b89990.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMax("fCombatOptimalMaxRangeOffsetMultMax", 0.25f);
}   // namespace f4m_142b89990

// @f4 0x142b899d0
namespace f4m_142b899d0 {
// src: PC_PDB_2019 0x142a05b40: fCombatOptimalMaxRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05b40 and its atexit
// destructor 0x142b899d0.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMid("fCombatOptimalMaxRangeOffsetMultMid", 0.1f);
}   // namespace f4m_142b899d0

// @f4 0x142b89a10
namespace f4m_142b89a10 {
// src: PC_PDB_2019 0x142a05bb0: fCombatOptimalMaxRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05bb0 and its atexit
// destructor 0x142b89a10.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMin("fCombatOptimalMaxRangeOffsetMultMin", 0.1f);
}   // namespace f4m_142b89a10

// @f4 0x142b89a50
namespace f4m_142b89a50 {
// src: PC_PDB_2019 0x142a05c20: fCombatOptimalMinRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05c20 and its atexit
// destructor 0x142b89a50.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMin("fCombatOptimalMinRangeOffsetMin", 128.0f);
}   // namespace f4m_142b89a50

// @f4 0x142b89a90
namespace f4m_142b89a90 {
// src: PC_PDB_2019 0x142a05c90: fCombatOptimalMinRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05c90 and its atexit
// destructor 0x142b89a90.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMax("fCombatOptimalMinRangeOffsetMultMax", 0.1f);
}   // namespace f4m_142b89a90

// @f4 0x142b89ad0
namespace f4m_142b89ad0 {
// src: PC_PDB_2019 0x142a05d00: fCombatOptimalMinRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05d00 and its atexit
// destructor 0x142b89ad0.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMid("fCombatOptimalMinRangeOffsetMultMid", 0.1f);
}   // namespace f4m_142b89ad0

// @f4 0x142b89b10
namespace f4m_142b89b10 {
// src: PC_PDB_2019 0x142a05d70: fCombatOptimalMinRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05d70 and its atexit
// destructor 0x142b89b10.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMin("fCombatOptimalMinRangeOffsetMultMin", 0.33f);
}   // namespace f4m_142b89b10

// @f4 0x142b89b50
namespace f4m_142b89b50 {
// src: PC_PDB_2019 0x142a05de0: fCombatOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05de0 and its atexit
// destructor 0x142b89b50.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMax("fCombatOptimalRangeMultMax", 1.5f);
}   // namespace f4m_142b89b50

// @f4 0x142b89b90
namespace f4m_142b89b90 {
// src: PC_PDB_2019 0x142a05e50: fCombatOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05e50 and its atexit
// destructor 0x142b89b90.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMid("fCombatOptimalRangeMultMid", 1.0f);
}   // namespace f4m_142b89b90

// @f4 0x142b89bd0
namespace f4m_142b89bd0 {
// src: PC_PDB_2019 0x142a05ec0: fCombatOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a05ec0 and its atexit
// destructor 0x142b89bd0.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMin("fCombatOptimalRangeMultMin", 0.1f);
}   // namespace f4m_142b89bd0

// @f4 0x142b89c10
namespace f4m_142b89c10 {
// src: PC_PDB_2019 0x142a05f30: fCombatOptimalRangeTargetVisibilityMultMax. One definition, two functions: its dynamic initializer 0x142a05f30 and its atexit
// destructor 0x142b89c10.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMax("fCombatOptimalRangeTargetVisibilityMultMax", 1.0f);
}   // namespace f4m_142b89c10

// @f4 0x142b89c50
namespace f4m_142b89c50 {
// src: PC_PDB_2019 0x142a05fa0: fCombatOptimalRangeTargetVisibilityMultMin. One definition, two functions: its dynamic initializer 0x142a05fa0 and its atexit
// destructor 0x142b89c50.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMin("fCombatOptimalRangeTargetVisibilityMultMin", 0.33f);
}   // namespace f4m_142b89c50

// @f4 0x142b89c90
namespace f4m_142b89c90 {
// src: PC_PDB_2019 0x142a06010: fCombatOptimalRangeTargetVisibilityThresholdMax. One definition, two functions: its dynamic initializer 0x142a06010 and its atexit
// destructor 0x142b89c90.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMax("fCombatOptimalRangeTargetVisibilityThresholdMax", 0.5f);
}   // namespace f4m_142b89c90

// @f4 0x142b89cd0
namespace f4m_142b89cd0 {
// src: PC_PDB_2019 0x142a06080: fCombatOptimalRangeTargetVisibilityThresholdMin. One definition, two functions: its dynamic initializer 0x142a06080 and its atexit
// destructor 0x142b89cd0.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMin("fCombatOptimalRangeTargetVisibilityThresholdMin", 0.0f);
}   // namespace f4m_142b89cd0

// @f4 0x142b89d10
namespace f4m_142b89d10 {
// src: PC_PDB_2019 0x142a060f0: fCombatOrbitDistance. One definition, two functions: its dynamic initializer 0x142a060f0 and its atexit
// destructor 0x142b89d10.
SettingT<GameSettingCollection> fCombatOrbitDistance("fCombatOrbitDistance", 6000.0f);
}   // namespace f4m_142b89d10

// @f4 0x142b89d50
namespace f4m_142b89d50 {
// src: PC_PDB_2019 0x142a06160: fCombatOrbitTimeMax. One definition, two functions: its dynamic initializer 0x142a06160 and its atexit
// destructor 0x142b89d50.
SettingT<GameSettingCollection> fCombatOrbitTimeMax("fCombatOrbitTimeMax", 12.0f);
}   // namespace f4m_142b89d50

// @f4 0x142b89d90
namespace f4m_142b89d90 {
// src: PC_PDB_2019 0x142a061d0: fCombatOrbitTimeMin. One definition, two functions: its dynamic initializer 0x142a061d0 and its atexit
// destructor 0x142b89d90.
SettingT<GameSettingCollection> fCombatOrbitTimeMin("fCombatOrbitTimeMin", 3.0f);
}   // namespace f4m_142b89d90

// @f4 0x142b89dd0
namespace f4m_142b89dd0 {
// src: PC_PDB_2019 0x142a06240: fCombatParalyzeTacticalDuration. One definition, two functions: its dynamic initializer 0x142a06240 and its atexit
// destructor 0x142b89dd0.
SettingT<GameSettingCollection> fCombatParalyzeTacticalDuration("fCombatParalyzeTacticalDuration", 10.0f);
}   // namespace f4m_142b89dd0

// @f4 0x142b89e10
namespace f4m_142b89e10 {
// src: PC_PDB_2019 0x142a062b0: fCombatParryChanceMax. One definition, two functions: its dynamic initializer 0x142a062b0 and its atexit
// destructor 0x142b89e10.
SettingT<GameSettingCollection> fCombatParryChanceMax("fCombatParryChanceMax", 1.0f);
}   // namespace f4m_142b89e10

// @f4 0x142b89e50
namespace f4m_142b89e50 {
// src: PC_PDB_2019 0x142a06320: fCombatParryChanceMin. One definition, two functions: its dynamic initializer 0x142a06320 and its atexit
// destructor 0x142b89e50.
SettingT<GameSettingCollection> fCombatParryChanceMin("fCombatParryChanceMin", 0.0f);
}   // namespace f4m_142b89e50

// @f4 0x142b89e90
namespace f4m_142b89e90 {
// src: PC_PDB_2019 0x142a06390: fCombatPathingAccelerationMult. One definition, two functions: its dynamic initializer 0x142a06390 and its atexit
// destructor 0x142b89e90.
SettingT<GameSettingCollection> fCombatPathingAccelerationMult("fCombatPathingAccelerationMult", 2.0f);
}   // namespace f4m_142b89e90

// @f4 0x142b89ed0
namespace f4m_142b89ed0 {
// src: PC_PDB_2019 0x142a06400: fCombatPathingAddNodeMaxCost. One definition, two functions: its dynamic initializer 0x142a06400 and its atexit
// destructor 0x142b89ed0.
SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost("fCombatPathingAddNodeMaxCost", 1073741800.0f);
}   // namespace f4m_142b89ed0

// @f4 0x142b89f10
namespace f4m_142b89f10 {
// src: PC_PDB_2019 0x142a06470: fCombatPathingCurvedPathSmoothingMult. One definition, two functions: its dynamic initializer 0x142a06470 and its atexit
// destructor 0x142b89f10.
SettingT<GameSettingCollection> fCombatPathingCurvedPathSmoothingMult("fCombatPathingCurvedPathSmoothingMult", 0.1f);
}   // namespace f4m_142b89f10

// @f4 0x142b89f50
namespace f4m_142b89f50 {
// src: PC_PDB_2019 0x142a064e0: fCombatPathingDecelerationMult. One definition, two functions: its dynamic initializer 0x142a064e0 and its atexit
// destructor 0x142b89f50.
SettingT<GameSettingCollection> fCombatPathingDecelerationMult("fCombatPathingDecelerationMult", 2.0f);
}   // namespace f4m_142b89f50

// @f4 0x142b89f90
namespace f4m_142b89f90 {
// src: PC_PDB_2019 0x142a06550: fCombatPathingDefaultTargetHeight. One definition, two functions: its dynamic initializer 0x142a06550 and its atexit
// destructor 0x142b89f90.
SettingT<GameSettingCollection> fCombatPathingDefaultTargetHeight("fCombatPathingDefaultTargetHeight", 32.0f);
}   // namespace f4m_142b89f90

// @f4 0x142b89fd0
namespace f4m_142b89fd0 {
// src: PC_PDB_2019 0x142a065c0: fCombatPathingFindValidNavmeshLocationBuffer. One definition, two functions: its dynamic initializer 0x142a065c0 and its atexit
// destructor 0x142b89fd0.
SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationBuffer("fCombatPathingFindValidNavmeshLocationBuffer", 16.0f);
}   // namespace f4m_142b89fd0
