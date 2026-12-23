// src/f4staging/f4blk_142bd0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bde010
namespace f4m_142bde010 {
// src: PC_PDB_2019 0x142aa5cd0: fHitEffectThresholdMod. One definition, two functions: its dynamic initializer 0x142aa5cd0 and its atexit
// destructor 0x142bde010.
SettingT<INISettingCollection> fHitEffectThresholdMod("fHitEffectThresholdMod:Combat", 0.04f);
}   // namespace f4m_142bde010

// @f4 0x142bde050
namespace f4m_142bde050 {
// src: PC_PDB_2019 0x142aa5d40: fHitEffectThresholdSevere. One definition, two functions: its dynamic initializer 0x142aa5d40 and its atexit
// destructor 0x142bde050.
SettingT<INISettingCollection> fHitEffectThresholdSevere("fHitEffectThresholdSevere:Combat", 0.043f);
}   // namespace f4m_142bde050

// @f4 0x142bde090
namespace f4m_142bde090 {
// src: PC_PDB_2019 0x142aa5db0: fHitVectorDelay. One definition, two functions: its dynamic initializer 0x142aa5db0 and its atexit
// destructor 0x142bde090.
SettingT<INISettingCollection> fHitVectorDelay("fHitVectorDelay:Combat", 0.4f);
}   // namespace f4m_142bde090

// @f4 0x142bde0d0
namespace f4m_142bde0d0 {
// src: PC_PDB_2019 0x142aa5e20: fJumpAnimDelay. One definition, two functions: its dynamic initializer 0x142aa5e20 and its atexit
// destructor 0x142bde0d0.
SettingT<INISettingCollection> fJumpAnimDelay("fJumpAnimDelay:HAVOK", 0.75f);
}   // namespace f4m_142bde0d0

// @f4 0x142bde110
namespace f4m_142bde110 {
// src: PC_PDB_2019 0x142aa5e90: fLookAtPointZOffsetS. One definition, two functions: its dynamic initializer 0x142aa5e90 and its atexit
// destructor 0x142bde110.
SettingT<INISettingCollection> fLookAtPointZOffsetS("fLookAtPointZOffset:Pathfinding", 30.0f);
}   // namespace f4m_142bde110

// @f4 0x142bde150
namespace f4m_142bde150 {
// src: PC_PDB_2019 0x142aa5f40: fMaxFrameCounterDifferenceToConsiderVisibleS. One definition, two functions: its dynamic initializer 0x142aa5f40 and its atexit
// destructor 0x142bde150.
SettingT<INISettingCollection> fMaxFrameCounterDifferenceToConsiderVisibleS("fMaxFrameCounterDifferenceToConsiderVisible:Animation", 0.06666667f);
}   // namespace f4m_142bde150

// @f4 0x142bde190
namespace f4m_142bde190 {
// src: PC_PDB_2019 0x142aa5fb0: fMaxPathLookAtPointDistSC. One definition, two functions: its dynamic initializer 0x142aa5fb0 and its atexit
// destructor 0x142bde190.
SettingT<INISettingCollection> fMaxPathLookAtPointDistSC("fMaxPathLookAtPointDist:HeadTracking", 512.0f);
}   // namespace f4m_142bde190

// @f4 0x142bde1d0
namespace f4m_142bde1d0 {
// src: PC_PDB_2019 0x142aa6020: fMaxSpeedPercentageDifferenceToAttemptFootSyncS. One definition, two functions: its dynamic initializer 0x142aa6020 and its atexit
// destructor 0x142bde1d0.
SettingT<INISettingCollection> fMaxSpeedPercentageDifferenceToAttemptFootSyncS("fMaxSpeedPercentageDifferenceToAttemptFootSync:Pathfinding", 0.05f);
}   // namespace f4m_142bde1d0

// @f4 0x142bde210
namespace f4m_142bde210 {
// src: PC_PDB_2019 0x142aa6090: fMinBloodDamage. One definition, two functions: its dynamic initializer 0x142aa6090 and its atexit
// destructor 0x142bde210.
SettingT<INISettingCollection> fMinBloodDamage("fMinBloodDamage:Combat", 1.0f);
}   // namespace f4m_142bde210

// @f4 0x142bde250
namespace f4m_142bde250 {
// src: PC_PDB_2019 0x142aa6100: fMinPathLookAtPointDistSC. One definition, two functions: its dynamic initializer 0x142aa6100 and its atexit
// destructor 0x142bde250.
SettingT<INISettingCollection> fMinPathLookAtPointDistSC("fMinPathLookAtPointDist:HeadTracking", 128.0f);
}   // namespace f4m_142bde250

// @f4 0x142bde2d0
namespace f4m_142bde2d0 {
// src: PC_PDB_2019 0x142aa61e0: fPathLookAtPointTimeSC. One definition, two functions: its dynamic initializer 0x142aa61e0 and its atexit
// destructor 0x142bde2d0.
SettingT<INISettingCollection> fPathLookAtPointTimeSC("fPathLookAtPointTime:HeadTracking", 2.0f);
}   // namespace f4m_142bde2d0

// @f4 0x142bde310
namespace f4m_142bde310 {
// src: PC_PDB_2019 0x142aa6250: fPlayerFlyingMountBaseTargetSpeed. One definition, two functions: its dynamic initializer 0x142aa6250 and its atexit
// destructor 0x142bde310.
SettingT<INISettingCollection> fPlayerFlyingMountBaseTargetSpeed("fPlayerFlyingMountBaseTargetSpeed:GENERAL", 700.0f);
}   // namespace f4m_142bde310

// @f4 0x142bde350
namespace f4m_142bde350 {
// src: PC_PDB_2019 0x142aa62c0: fPlayerMaxLookDown. One definition, two functions: its dynamic initializer 0x142aa62c0 and its atexit
// destructor 0x142bde350.
SettingT<INISettingCollection> fPlayerMaxLookDown("fPlayerMaxLookDown:Controls", -80.0f);
}   // namespace f4m_142bde350

// @f4 0x142bde390
namespace f4m_142bde390 {
// src: PC_PDB_2019 0x142aa6330: fPlayerMaxLookUp. One definition, two functions: its dynamic initializer 0x142aa6330 and its atexit
// destructor 0x142bde390.
SettingT<INISettingCollection> fPlayerMaxLookUp("fPlayerMaxLookUp:Controls", 80.0f);
}   // namespace f4m_142bde390

// @f4 0x142bde3d0
namespace f4m_142bde3d0 {
// src: PC_PDB_2019 0x142aa63a0: fQuadrupedPitchMult. One definition, two functions: its dynamic initializer 0x142aa63a0 and its atexit
// destructor 0x142bde3d0.
SettingT<INISettingCollection> fQuadrupedPitchMult("fQuadrupedPitchMult:HAVOK", 5.7f);
}   // namespace f4m_142bde3d0

// @f4 0x142bde410
namespace f4m_142bde410 {
// src: PC_PDB_2019 0x142aa6410: fRotSpeedCondScaleMinSC. One definition, two functions: its dynamic initializer 0x142aa6410 and its atexit
// destructor 0x142bde410.
SettingT<INISettingCollection> fRotSpeedCondScaleMinSC("fRotSpeedCondScaleMin:Pathfinding", 0.5f);
}   // namespace f4m_142bde410

// @f4 0x142bde450
namespace f4m_142bde450 {
// src: PC_PDB_2019 0x142aa64c0: fUpdateDelaySecondsMax. One definition, two functions: its dynamic initializer 0x142aa64c0 and its atexit
// destructor 0x142bde450.
SettingT<INISettingCollection> fUpdateDelaySecondsMax("fUpdateDelaySecondsMax:HeadTracking", 1.5f);
}   // namespace f4m_142bde450

// @f4 0x142bde530
namespace f4m_142bde530 {
// src: PC_PDB_2019 0x142aa6610: iDetectionHighNumPicks. One definition, two functions: its dynamic initializer 0x142aa6610 and its atexit
// destructor 0x142bde530.
SettingT<INISettingCollection> iDetectionHighNumPicks("iDetectionHighNumPicks", 40);
}   // namespace f4m_142bde530

// @f4 0x142bde570
namespace f4m_142bde570 {
// src: PC_PDB_2019 0x142aa6670: iDetectionPicks. One definition, two functions: its dynamic initializer 0x142aa6670 and its atexit
// destructor 0x142bde570.
SettingT<INISettingCollection> iDetectionPicks("iDetectionPicks:GamePlay", 21);
}   // namespace f4m_142bde570

// @f4 0x142bde670
namespace f4m_142bde670 {
// src: PC_PDB_2019 0x142aa67f0: iShowHitVector. One definition, two functions: its dynamic initializer 0x142aa67f0 and its atexit
// destructor 0x142bde670.
SettingT<INISettingCollection> iShowHitVector("iShowHitVector:Combat", 0);
}   // namespace f4m_142bde670

// @f4 0x142bde6b0
namespace f4m_142bde6b0 {
// src: PC_PDB_2019 0x142aa6850: iUpdateActorsPerFrame. One definition, two functions: its dynamic initializer 0x142aa6850 and its atexit
// destructor 0x142bde6b0.
SettingT<INISettingCollection> iUpdateActorsPerFrame("iUpdateActorsPerFrame:HeadTracking", 10);
}   // namespace f4m_142bde6b0

// @f4 0x142bde740
namespace f4m_142bde740 {
// src: PC_PDB_2019 0x142aa68b0: uAwakeSoundTransitionTimeMS. One definition, two functions: its dynamic initializer 0x142aa68b0 and its atexit
// destructor 0x142bde740.
SettingT<INISettingCollection> uAwakeSoundTransitionTimeMS("uAwakeSoundTransitionTimeMS:Audio", 500u);
}   // namespace f4m_142bde740

// @f4 0x142bde780
namespace f4m_142bde780 {
// src: PC_PDB_2019 0x142aa6910: uiAnimationVariableCacheSizeS. One definition, two functions: its dynamic initializer 0x142aa6910 and its atexit
// destructor 0x142bde780.
SettingT<INISettingCollection> uiAnimationVariableCacheSizeS("uVariableCacheSize:Animation", 64u);
}   // namespace f4m_142bde780

// @f4 0x142bde870
namespace f4m_142bde870 {
// src: PC_PDB_2019 0x142aa6b00: bPlayerUnequipAttackCondition. One definition, two functions: its dynamic initializer 0x142aa6b00 and its atexit
// destructor 0x142bde870.
SettingT<INISettingCollection> bPlayerUnequipAttackCondition("bPlayerUnequipAttackCondition:Combat", true);
}   // namespace f4m_142bde870

// @f4 0x142bdea60
namespace f4m_142bdea60 {
// src: PC_PDB_2019 0x142aa6dd0: bCombatDisableAmmoUsage. One definition, two functions: its dynamic initializer 0x142aa6dd0 and its atexit
// destructor 0x142bdea60.
SettingT<INISettingCollection> bCombatDisableAmmoUsage("bCombatDisableAmmoUsage:Combat", false);
}   // namespace f4m_142bdea60

// @f4 0x142bdeaa0
namespace f4m_142bdeaa0 {
// src: PC_PDB_2019 0x142aa6e30: bPlayerAlwaysStaggered. One definition, two functions: its dynamic initializer 0x142aa6e30 and its atexit
// destructor 0x142bdeaa0.
SettingT<INISettingCollection> bPlayerAlwaysStaggered("bPlayerAlwaysStaggered:Combat", true);
}   // namespace f4m_142bdeaa0
