// src/f4staging/f4blk_142b90000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b99030
namespace f4m_142b99030 {
// src: PC_PDB_2019 0x142a20cf0: fMinesBlinkMax. One definition, two functions: its dynamic initializer 0x142a20cf0 and its atexit
// destructor 0x142b99030.
SettingT<GameSettingCollection> fMinesBlinkMax("fMinesBlinkMax", 2.0f);
}   // namespace f4m_142b99030

// @f4 0x142b99070
namespace f4m_142b99070 {
// src: PC_PDB_2019 0x142a20d60: fMinesBlinkSlow. One definition, two functions: its dynamic initializer 0x142a20d60 and its atexit
// destructor 0x142b99070.
SettingT<GameSettingCollection> fMinesBlinkSlow("fMinesBlinkSlow", 0.25f);
}   // namespace f4m_142b99070

// @f4 0x142b990b0
namespace f4m_142b990b0 {
// src: PC_PDB_2019 0x142a20dd0: fMinesDelayMin. One definition, two functions: its dynamic initializer 0x142a20dd0 and its atexit
// destructor 0x142b990b0.
SettingT<GameSettingCollection> fMinesDelayMin("fMinesDelayMin", 0.1f);
}   // namespace f4m_142b990b0

// @f4 0x142b990f0
namespace f4m_142b990f0 {
// src: PC_PDB_2019 0x142a20e40: fMissileIgnoreNearCollisionDist. One definition, two functions: its dynamic initializer 0x142a20e40 and its atexit
// destructor 0x142b990f0.
SettingT<GameSettingCollection> fMissileIgnoreNearCollisionDist("fMissileIgnoreNearCollisionDist", 300.0f);
}   // namespace f4m_142b990f0

// @f4 0x142b99130
namespace f4m_142b99130 {
// src: PC_PDB_2019 0x142a20eb0: fMissileSeekStrength. One definition, two functions: its dynamic initializer 0x142a20eb0 and its atexit
// destructor 0x142b99130.
SettingT<GameSettingCollection> fMissileSeekStrength("fMissileSeekStrength", 0.00084f);
}   // namespace f4m_142b99130

// @f4 0x142b99170
namespace f4m_142b99170 {
// src: PC_PDB_2019 0x142a20f20: fMotionBlur. One definition, two functions: its dynamic initializer 0x142a20f20 and its atexit
// destructor 0x142b99170.
SettingT<GameSettingCollection> fMotionBlur("fMotionBlur", 0.0f);
}   // namespace f4m_142b99170

// @f4 0x142b991b0
namespace f4m_142b991b0 {
// src: PC_PDB_2019 0x142a20f90: fMovementNearTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a20f90 and its atexit
// destructor 0x142b991b0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidCost("fMovementNearTargetAvoidCost", 25.0f);
}   // namespace f4m_142b991b0

// @f4 0x142b991f0
namespace f4m_142b991f0 {
// src: PC_PDB_2019 0x142a21000: fMovementNearTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a21000 and its atexit
// destructor 0x142b991f0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidRadius("fMovementNearTargetAvoidRadius", 64.0f);
}   // namespace f4m_142b991f0

// @f4 0x142b99230
namespace f4m_142b99230 {
// src: PC_PDB_2019 0x142a21070: fMovementTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a21070 and its atexit
// destructor 0x142b99230.
SettingT<GameSettingCollection> fMovementTargetAvoidCost("fMovementTargetAvoidCost", 25.0f);
}   // namespace f4m_142b99230

// @f4 0x142b99270
namespace f4m_142b99270 {
// src: PC_PDB_2019 0x142a210e0: fMovementTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a210e0 and its atexit
// destructor 0x142b99270.
SettingT<GameSettingCollection> fMovementTargetAvoidRadius("fMovementTargetAvoidRadius", 512.0f);
}   // namespace f4m_142b99270

// @f4 0x142b992b0
namespace f4m_142b992b0 {
// src: PC_PDB_2019 0x142a21150: fMovementTargetAvoidRadiusMult. One definition, two functions: its dynamic initializer 0x142a21150 and its atexit
// destructor 0x142b992b0.
SettingT<GameSettingCollection> fMovementTargetAvoidRadiusMult("fMovementTargetAvoidRadiusMult", 1.25f);
}   // namespace f4m_142b992b0

// @f4 0x142b992f0
namespace f4m_142b992f0 {
// src: PC_PDB_2019 0x142a211c0: fObjectMotionBlur. One definition, two functions: its dynamic initializer 0x142a211c0 and its atexit
// destructor 0x142b992f0.
SettingT<GameSettingCollection> fObjectMotionBlur("fObjectMotionBlur", 100.0f);
}   // namespace f4m_142b992f0

// @f4 0x142b99330
namespace f4m_142b99330 {
// src: PC_PDB_2019 0x142a21230: fPerkGrenadeTrajectoryAimDistance. One definition, two functions: its dynamic initializer 0x142a21230 and its atexit
// destructor 0x142b99330.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryAimDistance("fPerkGrenadeTrajectoryAimDistance", 8192.0f);
}   // namespace f4m_142b99330

// @f4 0x142b99370
namespace f4m_142b99370 {
// src: PC_PDB_2019 0x142a212a0: fPerkGrenadeTrajectorySplineSegmentLength. One definition, two functions: its dynamic initializer 0x142a212a0 and its atexit
// destructor 0x142b99370.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLength("fPerkGrenadeTrajectorySplineSegmentLength", 1.0f);
}   // namespace f4m_142b99370

// @f4 0x142b993b0
namespace f4m_142b993b0 {
// src: PC_PDB_2019 0x142a21310: fPerkGrenadeTrajectorySplineSegmentLengthMult. One definition, two functions: its dynamic initializer 0x142a21310 and its atexit
// destructor 0x142b993b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLengthMult("fPerkGrenadeTrajectorySplineSegmentLengthMult", 1.1f);
}   // namespace f4m_142b993b0

// @f4 0x142b993f0
namespace f4m_142b993f0 {
// src: PC_PDB_2019 0x142a21380: fPerkGrenadeTrajectorySplineThickness. One definition, two functions: its dynamic initializer 0x142a21380 and its atexit
// destructor 0x142b993f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineThickness("fPerkGrenadeTrajectorySplineThickness", 2.0f);
}   // namespace f4m_142b993f0

// @f4 0x142b99430
namespace f4m_142b99430 {
// src: PC_PDB_2019 0x142a213f0: fPerkGrenadeTrajectoryStartHeightOffset. One definition, two functions: its dynamic initializer 0x142a213f0 and its atexit
// destructor 0x142b99430.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartHeightOffset("fPerkGrenadeTrajectoryStartHeightOffset", -65536.0f);
}   // namespace f4m_142b99430

// @f4 0x142b99470
namespace f4m_142b99470 {
// src: PC_PDB_2019 0x142a21460: fPerkGrenadeTrajectoryStartOffsetX. One definition, two functions: its dynamic initializer 0x142a21460 and its atexit
// destructor 0x142b99470.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetX("fPerkGrenadeTrajectoryStartOffsetX", -44.0f);
}   // namespace f4m_142b99470

// @f4 0x142b994b0
namespace f4m_142b994b0 {
// src: PC_PDB_2019 0x142a214d0: fPerkGrenadeTrajectoryStartOffsetY. One definition, two functions: its dynamic initializer 0x142a214d0 and its atexit
// destructor 0x142b994b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetY("fPerkGrenadeTrajectoryStartOffsetY", 12.0f);
}   // namespace f4m_142b994b0

// @f4 0x142b994f0
namespace f4m_142b994f0 {
// src: PC_PDB_2019 0x142a21540: fPerkGrenadeTrajectoryStartOffsetZ. One definition, two functions: its dynamic initializer 0x142a21540 and its atexit
// destructor 0x142b994f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetZ("fPerkGrenadeTrajectoryStartOffsetZ", -16.0f);
}   // namespace f4m_142b994f0

// @f4 0x142b99530
namespace f4m_142b99530 {
// src: PC_PDB_2019 0x142a215b0: fPerkGrenadeTrajectoryStartTangentEndLength. One definition, two functions: its dynamic initializer 0x142a215b0 and its atexit
// destructor 0x142b99530.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentEndLength("fPerkGrenadeTrajectoryStartTangentEndLength", 50.0f);
}   // namespace f4m_142b99530

// @f4 0x142b99570
namespace f4m_142b99570 {
// src: PC_PDB_2019 0x142a21620: fPerkGrenadeTrajectoryStartTangentStartLength. One definition, two functions: its dynamic initializer 0x142a21620 and its atexit
// destructor 0x142b99570.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentStartLength("fPerkGrenadeTrajectoryStartTangentStartLength", 30.0f);
}   // namespace f4m_142b99570

// @f4 0x142b995b0
namespace f4m_142b995b0 {
// src: PC_PDB_2019 0x142a21690: fPerkLightArmorMasterRatingMult. One definition, two functions: its dynamic initializer 0x142a21690 and its atexit
// destructor 0x142b995b0.
SettingT<GameSettingCollection> fPerkLightArmorMasterRatingMult("fPerkLightArmorMasterRatingMult", 1.5f);
}   // namespace f4m_142b995b0

// @f4 0x142b995f0
namespace f4m_142b995f0 {
// src: PC_PDB_2019 0x142a21700: fPhysicalArmorBase. One definition, two functions: its dynamic initializer 0x142a21700 and its atexit
// destructor 0x142b995f0.
SettingT<GameSettingCollection> fPhysicalArmorBase("fPhysicalArmorBase", 0.0f);
}   // namespace f4m_142b995f0

// @f4 0x142b99630
namespace f4m_142b99630 {
// src: PC_PDB_2019 0x142a21770: fPhysicalArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a21770 and its atexit
// destructor 0x142b99630.
SettingT<GameSettingCollection> fPhysicalArmorDmgReductionExp("fPhysicalArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b99630

// @f4 0x142b99670
namespace f4m_142b99670 {
// src: PC_PDB_2019 0x142a217e0: fPhysicalArmorFactor. One definition, two functions: its dynamic initializer 0x142a217e0 and its atexit
// destructor 0x142b99670.
SettingT<GameSettingCollection> fPhysicalArmorFactor("fPhysicalArmorFactor", 1.0f);
}   // namespace f4m_142b99670

// @f4 0x142b996b0
namespace f4m_142b996b0 {
// src: PC_PDB_2019 0x142a21850: fPhysicalDamageBase. One definition, two functions: its dynamic initializer 0x142a21850 and its atexit
// destructor 0x142b996b0.
SettingT<GameSettingCollection> fPhysicalDamageBase("fPhysicalDamageBase", 0.0f);
}   // namespace f4m_142b996b0

// @f4 0x142b996f0
namespace f4m_142b996f0 {
// src: PC_PDB_2019 0x142a218c0: fPhysicalDamageFactor. One definition, two functions: its dynamic initializer 0x142a218c0 and its atexit
// destructor 0x142b996f0.
SettingT<GameSettingCollection> fPhysicalDamageFactor("fPhysicalDamageFactor", 1.0f);
}   // namespace f4m_142b996f0

// @f4 0x142b99730
namespace f4m_142b99730 {
// src: PC_PDB_2019 0x142a21930: fPhysicalMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a21930 and its atexit
// destructor 0x142b99730.
SettingT<GameSettingCollection> fPhysicalMaxDamageReduction("fPhysicalMaxDamageReduction", 0.85f);
}   // namespace f4m_142b99730

// @f4 0x142b99770
namespace f4m_142b99770 {
// src: PC_PDB_2019 0x142a219a0: fPhysicalMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a219a0 and its atexit
// destructor 0x142b99770.
SettingT<GameSettingCollection> fPhysicalMinDamageReduction("fPhysicalMinDamageReduction", 0.01f);
}   // namespace f4m_142b99770

// @f4 0x142b997b0
namespace f4m_142b997b0 {
// src: PC_PDB_2019 0x142a21a10: fPhysicsDamage1Damage. One definition, two functions: its dynamic initializer 0x142a21a10 and its atexit
// destructor 0x142b997b0.
SettingT<GameSettingCollection> fPhysicsDamage1Damage("fPhysicsDamage1Damage", 1.0f);
}   // namespace f4m_142b997b0

// @f4 0x142b997f0
namespace f4m_142b997f0 {
// src: PC_PDB_2019 0x142a21a80: fPhysicsDamage1Mass. One definition, two functions: its dynamic initializer 0x142a21a80 and its atexit
// destructor 0x142b997f0.
SettingT<GameSettingCollection> fPhysicsDamage1Mass("fPhysicsDamage1Mass", 10.0f);
}   // namespace f4m_142b997f0

// @f4 0x142b99830
namespace f4m_142b99830 {
// src: PC_PDB_2019 0x142a21af0: fPhysicsDamage2Damage. One definition, two functions: its dynamic initializer 0x142a21af0 and its atexit
// destructor 0x142b99830.
SettingT<GameSettingCollection> fPhysicsDamage2Damage("fPhysicsDamage2Damage", 5.0f);
}   // namespace f4m_142b99830

// @f4 0x142b99870
namespace f4m_142b99870 {
// src: PC_PDB_2019 0x142a21b60: fPhysicsDamage2Mass. One definition, two functions: its dynamic initializer 0x142a21b60 and its atexit
// destructor 0x142b99870.
SettingT<GameSettingCollection> fPhysicsDamage2Mass("fPhysicsDamage2Mass", 50.0f);
}   // namespace f4m_142b99870

// @f4 0x142b998b0
namespace f4m_142b998b0 {
// src: PC_PDB_2019 0x142a21bd0: fPhysicsDamage3Damage. One definition, two functions: its dynamic initializer 0x142a21bd0 and its atexit
// destructor 0x142b998b0.
SettingT<GameSettingCollection> fPhysicsDamage3Damage("fPhysicsDamage3Damage", 10.0f);
}   // namespace f4m_142b998b0

// @f4 0x142b998f0
namespace f4m_142b998f0 {
// src: PC_PDB_2019 0x142a21c40: fPhysicsDamage3Mass. One definition, two functions: its dynamic initializer 0x142a21c40 and its atexit
// destructor 0x142b998f0.
SettingT<GameSettingCollection> fPhysicsDamage3Mass("fPhysicsDamage3Mass", 100.0f);
}   // namespace f4m_142b998f0

// @f4 0x142b99930
namespace f4m_142b99930 {
// src: PC_PDB_2019 0x142a21cb0: fPhysicsDamageSpeedBase. One definition, two functions: its dynamic initializer 0x142a21cb0 and its atexit
// destructor 0x142b99930.
SettingT<GameSettingCollection> fPhysicsDamageSpeedBase("fPhysicsDamageSpeedBase", 1.0f);
}   // namespace f4m_142b99930

// @f4 0x142b99970
namespace f4m_142b99970 {
// src: PC_PDB_2019 0x142a21d20: fPhysicsDamageSpeedMin. One definition, two functions: its dynamic initializer 0x142a21d20 and its atexit
// destructor 0x142b99970.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMin("fPhysicsDamageSpeedMin", 500.0f);
}   // namespace f4m_142b99970

// @f4 0x142b999b0
namespace f4m_142b999b0 {
// src: PC_PDB_2019 0x142a21d90: fPhysicsDamageSpeedMult. One definition, two functions: its dynamic initializer 0x142a21d90 and its atexit
// destructor 0x142b999b0.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMult("fPhysicsDamageSpeedMult", 0.0001f);
}   // namespace f4m_142b999b0

// @f4 0x142b999f0
namespace f4m_142b999f0 {
// src: PC_PDB_2019 0x142a21e00: fPickupItemDistanceFudge. One definition, two functions: its dynamic initializer 0x142a21e00 and its atexit
// destructor 0x142b999f0.
SettingT<GameSettingCollection> fPickupItemDistanceFudge("fPickupItemDistanceFudge", 32.0f);
}   // namespace f4m_142b999f0

// @f4 0x142b99a30
namespace f4m_142b99a30 {
// src: PC_PDB_2019 0x142a21e70: fPickupWeaponDisarmedDistanceMult. One definition, two functions: its dynamic initializer 0x142a21e70 and its atexit
// destructor 0x142b99a30.
SettingT<GameSettingCollection> fPickupWeaponDisarmedDistanceMult("fDisarmedPickupWeaponDistanceMult", 2.0f);
}   // namespace f4m_142b99a30

// @f4 0x142b99a70
namespace f4m_142b99a70 {
// src: PC_PDB_2019 0x142a21ee0: fPickupWeaponDistanceMinMaxDPSMult. One definition, two functions: its dynamic initializer 0x142a21ee0 and its atexit
// destructor 0x142b99a70.
SettingT<GameSettingCollection> fPickupWeaponDistanceMinMaxDPSMult("fPickupWeaponDistanceMinMaxDPSMult", 5.0f);
}   // namespace f4m_142b99a70

// @f4 0x142b99ab0
namespace f4m_142b99ab0 {
// src: PC_PDB_2019 0x142a21f50: fPickupWeaponMeleeDistanceMax. One definition, two functions: its dynamic initializer 0x142a21f50 and its atexit
// destructor 0x142b99ab0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMax("fPickupWeaponMeleeDistanceMax", 1024.0f);
}   // namespace f4m_142b99ab0

// @f4 0x142b99af0
namespace f4m_142b99af0 {
// src: PC_PDB_2019 0x142a21fc0: fPickupWeaponMeleeDistanceMin. One definition, two functions: its dynamic initializer 0x142a21fc0 and its atexit
// destructor 0x142b99af0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMin("fPickupWeaponMeleeDistanceMin", 256.0f);
}   // namespace f4m_142b99af0

// @f4 0x142b99b30
namespace f4m_142b99b30 {
// src: PC_PDB_2019 0x142a22030: fPickupWeaponMeleeWeaponDPSMult. One definition, two functions: its dynamic initializer 0x142a22030 and its atexit
// destructor 0x142b99b30.
SettingT<GameSettingCollection> fPickupWeaponMeleeWeaponDPSMult("fPickupWeaponMeleeWeaponDPSMult", 0.5f);
}   // namespace f4m_142b99b30

// @f4 0x142b99b70
namespace f4m_142b99b70 {
// src: PC_PDB_2019 0x142a220a0: fPickupWeaponMinDPSImprovementPercent. One definition, two functions: its dynamic initializer 0x142a220a0 and its atexit
// destructor 0x142b99b70.
SettingT<GameSettingCollection> fPickupWeaponMinDPSImprovementPercent("fPickupWeaponMinDPSImprovementPercent", 0.5f);
}   // namespace f4m_142b99b70

// @f4 0x142b99bb0
namespace f4m_142b99bb0 {
// src: PC_PDB_2019 0x142a22110: fPickupWeaponRangedDistanceMax. One definition, two functions: its dynamic initializer 0x142a22110 and its atexit
// destructor 0x142b99bb0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMax("fPickupWeaponRangedDistanceMax", 2048.0f);
}   // namespace f4m_142b99bb0

// @f4 0x142b99bf0
namespace f4m_142b99bf0 {
// src: PC_PDB_2019 0x142a22180: fPickupWeaponRangedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22180 and its atexit
// destructor 0x142b99bf0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMin("fPickupWeaponRangedDistanceMin", 512.0f);
}   // namespace f4m_142b99bf0

// @f4 0x142b99c30
namespace f4m_142b99c30 {
// src: PC_PDB_2019 0x142a221f0: fPickupWeaponRangedMeleeDPSRatioThreshold. One definition, two functions: its dynamic initializer 0x142a221f0 and its atexit
// destructor 0x142b99c30.
SettingT<GameSettingCollection> fPickupWeaponRangedMeleeDPSRatioThreshold("fPickupWeaponRangedMeleeDPSRatioThreshold", 0.5f);
}   // namespace f4m_142b99c30

// @f4 0x142b99c70
namespace f4m_142b99c70 {
// src: PC_PDB_2019 0x142a22260: fPickupWeaponTargetUnreachableDistanceMult. One definition, two functions: its dynamic initializer 0x142a22260 and its atexit
// destructor 0x142b99c70.
SettingT<GameSettingCollection> fPickupWeaponTargetUnreachableDistanceMult("fPickupWeaponTargetUnreachableDistanceMult", 4.0f);
}   // namespace f4m_142b99c70

// @f4 0x142b99cb0
namespace f4m_142b99cb0 {
// src: PC_PDB_2019 0x142a222d0: fPickupWeaponUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x142a222d0 and its atexit
// destructor 0x142b99cb0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMax("fPickupWeaponUnarmedDistanceMax", 2048.0f);
}   // namespace f4m_142b99cb0

// @f4 0x142b99cf0
namespace f4m_142b99cf0 {
// src: PC_PDB_2019 0x142a22340: fPickupWeaponUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22340 and its atexit
// destructor 0x142b99cf0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMin("fPickupWeaponUnarmedDistanceMin", 256.0f);
}   // namespace f4m_142b99cf0

// @f4 0x142b99d30
namespace f4m_142b99d30 {
// src: PC_PDB_2019 0x142a223b0: fPlayerCoverGunBlockedDistance. One definition, two functions: its dynamic initializer 0x142a223b0 and its atexit
// destructor 0x142b99d30.
SettingT<GameSettingCollection> fPlayerCoverGunBlockedDistance("fPlayerCoverGunBlockedDistance", 96.0f);
}   // namespace f4m_142b99d30

// @f4 0x142b99d70
namespace f4m_142b99d70 {
// src: PC_PDB_2019 0x142a22420: fPlayerCoverGunDownDelayTime. One definition, two functions: its dynamic initializer 0x142a22420 and its atexit
// destructor 0x142b99d70.
SettingT<GameSettingCollection> fPlayerCoverGunDownDelayTime("fPlayerCoverGunDownDelayTime", 0.25f);
}   // namespace f4m_142b99d70

// @f4 0x142b99db0
namespace f4m_142b99db0 {
// src: PC_PDB_2019 0x142a22490: fPlayerCoverGunUpDelayTime. One definition, two functions: its dynamic initializer 0x142a22490 and its atexit
// destructor 0x142b99db0.
SettingT<GameSettingCollection> fPlayerCoverGunUpDelayTime("fPlayerCoverGunUpDelayTime", 0.1f);
}   // namespace f4m_142b99db0

// @f4 0x142b99df0
namespace f4m_142b99df0 {
// src: PC_PDB_2019 0x142a22500: fPlayerCoverMoveHeightCheck. One definition, two functions: its dynamic initializer 0x142a22500 and its atexit
// destructor 0x142b99df0.
SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck("fPlayerCoverMoveHeightCheck", 32.0f);
}   // namespace f4m_142b99df0

// @f4 0x142b99e30
namespace f4m_142b99e30 {
// src: PC_PDB_2019 0x142a22570: fPlayerCoverPeekBufferDistance. One definition, two functions: its dynamic initializer 0x142a22570 and its atexit
// destructor 0x142b99e30.
SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance("fPlayerCoverPeekBufferDistance", 4.0f);
}   // namespace f4m_142b99e30

// @f4 0x142b99e70
namespace f4m_142b99e70 {
// src: PC_PDB_2019 0x142a225e0: fPlayerCoverPeekIntervalDistance. One definition, two functions: its dynamic initializer 0x142a225e0 and its atexit
// destructor 0x142b99e70.
SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance("fPlayerCoverPeekIntervalDistance", 8.0f);
}   // namespace f4m_142b99e70

// @f4 0x142b99eb0
namespace f4m_142b99eb0 {
// src: PC_PDB_2019 0x142a22650: fPlayerCoverPeekLOFDistance. One definition, two functions: its dynamic initializer 0x142a22650 and its atexit
// destructor 0x142b99eb0.
SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance("fPlayerCoverPeekLOFDistance", 256.0f);
}   // namespace f4m_142b99eb0

// @f4 0x142b99ef0
namespace f4m_142b99ef0 {
// src: PC_PDB_2019 0x142a226c0: fPlayerCoverPeekMaxMovementDistance. One definition, two functions: its dynamic initializer 0x142a226c0 and its atexit
// destructor 0x142b99ef0.
SettingT<GameSettingCollection> fPlayerCoverPeekMaxMovementDistance("fPlayerCoverPeekMaxMovementDistance", 16.0f);
}   // namespace f4m_142b99ef0

// @f4 0x142b99f30
namespace f4m_142b99f30 {
// src: PC_PDB_2019 0x142a22730: fPlayerCoverPeekTime. One definition, two functions: its dynamic initializer 0x142a22730 and its atexit
// destructor 0x142b99f30.
SettingT<GameSettingCollection> fPlayerCoverPeekTime("fPlayerCoverPeekTime", 0.25f);
}   // namespace f4m_142b99f30

// @f4 0x142b99f70
namespace f4m_142b99f70 {
// src: PC_PDB_2019 0x142a227a0: fPlayerCoverUpdateGunBlockedTime. One definition, two functions: its dynamic initializer 0x142a227a0 and its atexit
// destructor 0x142b99f70.
SettingT<GameSettingCollection> fPlayerCoverUpdateGunBlockedTime("fPlayerCoverUpdateGunBlockedTime", 0.1f);
}   // namespace f4m_142b99f70

// @f4 0x142b99fb0
namespace f4m_142b99fb0 {
// src: PC_PDB_2019 0x142a22810: fPlayerDialogueGunDownAimConeAngle. One definition, two functions: its dynamic initializer 0x142a22810 and its atexit
// destructor 0x142b99fb0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownAimConeAngle("fPlayerDialogueGunDownAimConeAngle", 90.0f);
}   // namespace f4m_142b99fb0

// @f4 0x142b99ff0
namespace f4m_142b99ff0 {
// src: PC_PDB_2019 0x142a22880: fPlayerDialogueGunDownDistance. One definition, two functions: its dynamic initializer 0x142a22880 and its atexit
// destructor 0x142b99ff0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownDistance("fPlayerDialogueGunDownDistance", 192.0f);
}   // namespace f4m_142b99ff0
