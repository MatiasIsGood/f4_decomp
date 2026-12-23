// src/f4staging/f4blk_142a10000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a17060
namespace f4m_142a17060 {
// src: PC_PDB_2019 0x142a17060: fArrowGravityBase. One definition, two functions: its dynamic initializer 0x142a17060 and its atexit
// destructor 0x142b936f0.
SettingT<GameSettingCollection> fArrowGravityBase("fArrowGravityBase", 0.3f);
}   // namespace f4m_142a17060

// @f4 0x142a170d0
namespace f4m_142a170d0 {
// src: PC_PDB_2019 0x142a170d0: fArrowGravityMin. One definition, two functions: its dynamic initializer 0x142a170d0 and its atexit
// destructor 0x142b93730.
SettingT<GameSettingCollection> fArrowGravityMin("fArrowGravityMin", 0.05f);
}   // namespace f4m_142a170d0

// @f4 0x142a17140
namespace f4m_142a17140 {
// src: PC_PDB_2019 0x142a17140: fArrowGravityMult. One definition, two functions: its dynamic initializer 0x142a17140 and its atexit
// destructor 0x142b93770.
SettingT<GameSettingCollection> fArrowGravityMult("fArrowGravityMult", 0.002f);
}   // namespace f4m_142a17140

// @f4 0x142a171b0
namespace f4m_142a171b0 {
// src: PC_PDB_2019 0x142a171b0: fArrowMaxDistance. One definition, two functions: its dynamic initializer 0x142a171b0 and its atexit
// destructor 0x142b937b0.
SettingT<GameSettingCollection> fArrowMaxDistance("fArrowMaxDistance", 2000.0f);
}   // namespace f4m_142a171b0

// @f4 0x142a17220
namespace f4m_142a17220 {
// src: PC_PDB_2019 0x142a17220: fArrowMinBowVelocity. One definition, two functions: its dynamic initializer 0x142a17220 and its atexit
// destructor 0x142b937f0.
SettingT<GameSettingCollection> fArrowMinBowVelocity("fArrowMinBowVelocity", 0.7f);
}   // namespace f4m_142a17220

// @f4 0x142a17290
namespace f4m_142a17290 {
// src: PC_PDB_2019 0x142a17290: fArrowMinDistanceForTrails. One definition, two functions: its dynamic initializer 0x142a17290 and its atexit
// destructor 0x142b93830.
SettingT<GameSettingCollection> fArrowMinDistanceForTrails("fArrowMinDistanceForTrails", 300.0f);
}   // namespace f4m_142a17290

// @f4 0x142a17300
namespace f4m_142a17300 {
// src: PC_PDB_2019 0x142a17300: fArrowMinPower. One definition, two functions: its dynamic initializer 0x142a17300 and its atexit
// destructor 0x142b93870.
SettingT<GameSettingCollection> fArrowMinPower("fArrowMinPower", 0.35f);
}   // namespace f4m_142a17300

// @f4 0x142a17370
namespace f4m_142a17370 {
// src: PC_PDB_2019 0x142a17370: fArrowMinSpeedForTrails. One definition, two functions: its dynamic initializer 0x142a17370 and its atexit
// destructor 0x142b938b0.
SettingT<GameSettingCollection> fArrowMinSpeedForTrails("fArrowMinSpeedForTrails", 1500.0f);
}   // namespace f4m_142a17370

// @f4 0x142a173e0
namespace f4m_142a173e0 {
// src: PC_PDB_2019 0x142a173e0: fArrowMinVelocity. One definition, two functions: its dynamic initializer 0x142a173e0 and its atexit
// destructor 0x142b938f0.
SettingT<GameSettingCollection> fArrowMinVelocity("fArrowMinVelocity", 0.2f);
}   // namespace f4m_142a173e0

// @f4 0x142a17450
namespace f4m_142a17450 {
// src: PC_PDB_2019 0x142a17450: fArrowOptimalDistance. One definition, two functions: its dynamic initializer 0x142a17450 and its atexit
// destructor 0x142b93930.
SettingT<GameSettingCollection> fArrowOptimalDistance("fArrowOptimalDistance", 1000.0f);
}   // namespace f4m_142a17450

// @f4 0x142a174c0
namespace f4m_142a174c0 {
// src: PC_PDB_2019 0x142a174c0: fArrowSpeedMult. One definition, two functions: its dynamic initializer 0x142a174c0 and its atexit
// destructor 0x142b93970.
SettingT<GameSettingCollection> fArrowSpeedMult("fArrowSpeedMult", 1500.0f);
}   // namespace f4m_142a174c0

// @f4 0x142a17530
namespace f4m_142a17530 {
// src: PC_PDB_2019 0x142a17530: fArrowWeakGravity. One definition, two functions: its dynamic initializer 0x142a17530 and its atexit
// destructor 0x142b939b0.
SettingT<GameSettingCollection> fArrowWeakGravity("fArrowWeakGravity", 1.75f);
}   // namespace f4m_142a17530

// @f4 0x142a175a0
namespace f4m_142a175a0 {
// src: PC_PDB_2019 0x142a175a0: fAutoAimMaxDegrees3rdPerson. One definition, two functions: its dynamic initializer 0x142a175a0 and its atexit
// destructor 0x142b939f0.
SettingT<GameSettingCollection> fAutoAimMaxDegrees3rdPerson("fAutoAimMaxDegrees3rdPerson", 1.5f);
}   // namespace f4m_142a175a0

// @f4 0x142a17610
namespace f4m_142a17610 {
// src: PC_PDB_2019 0x142a17610: fAutoAimMaxDegrees. One definition, two functions: its dynamic initializer 0x142a17610 and its atexit
// destructor 0x142b93a30.
SettingT<GameSettingCollection> fAutoAimMaxDegrees("fAutoAimMaxDegrees", 1.2f);
}   // namespace f4m_142a17610

// @f4 0x142a17680
namespace f4m_142a17680 {
// src: PC_PDB_2019 0x142a17680: fAutoAimMaxDegreesMelee. One definition, two functions: its dynamic initializer 0x142a17680 and its atexit
// destructor 0x142b93a70.
SettingT<GameSettingCollection> fAutoAimMaxDegreesMelee("fAutoAimMaxDegreesMelee", 90.0f);
}   // namespace f4m_142a17680

// @f4 0x142a176f0
namespace f4m_142a176f0 {
// src: PC_PDB_2019 0x142a176f0: fAutoAimMaxDegreesVATS. One definition, two functions: its dynamic initializer 0x142a176f0 and its atexit
// destructor 0x142b93ab0.
SettingT<GameSettingCollection> fAutoAimMaxDegreesVATS("fAutoAimMaxDegreesVATS", 15.0f);
}   // namespace f4m_142a176f0

// @f4 0x142a17760
namespace f4m_142a17760 {
// src: PC_PDB_2019 0x142a17760: fAutoAimMaxDistance. One definition, two functions: its dynamic initializer 0x142a17760 and its atexit
// destructor 0x142b93af0.
SettingT<GameSettingCollection> fAutoAimMaxDistance("fAutoAimMaxDistance", 2500.0f);
}   // namespace f4m_142a17760

// @f4 0x142a177d0
namespace f4m_142a177d0 {
// src: PC_PDB_2019 0x142a177d0: fAutoAimScreenPercentage. One definition, two functions: its dynamic initializer 0x142a177d0 and its atexit
// destructor 0x142b93b30.
SettingT<GameSettingCollection> fAutoAimScreenPercentage("fAutoAimScreenPercentage", 7.0f);
}   // namespace f4m_142a177d0

// @f4 0x142a17840
namespace f4m_142a17840 {
// src: PC_PDB_2019 0x142a17840: fAutoAimScreenPercentageOverride. One definition, two functions: its dynamic initializer 0x142a17840 and its atexit
// destructor 0x142b93b70.
SettingT<GameSettingCollection> fAutoAimScreenPercentageOverride("fAutoAimScreenPercentageOverride", 50.0f);
}   // namespace f4m_142a17840

// @f4 0x142a178b0
namespace f4m_142a178b0 {
// src: PC_PDB_2019 0x142a178b0: fAutoAimSightedMaxDistance. One definition, two functions: its dynamic initializer 0x142a178b0 and its atexit
// destructor 0x142b93bb0.
SettingT<GameSettingCollection> fAutoAimSightedMaxDistance("fAutoAimSightedMaxDistance", 6000.0f);
}   // namespace f4m_142a178b0

// @f4 0x142a17920
namespace f4m_142a17920 {
// src: PC_PDB_2019 0x142a17920: fAutomaticWeaponBurstCooldownTime. One definition, two functions: its dynamic initializer 0x142a17920 and its atexit
// destructor 0x142b93bf0.
SettingT<GameSettingCollection> fAutomaticWeaponBurstCooldownTime("fAutomaticWeaponBurstCooldownTime", 1.0f);
}   // namespace f4m_142a17920

// @f4 0x142a17990
namespace f4m_142a17990 {
// src: PC_PDB_2019 0x142a17990: fAutomaticWeaponBurstFireTime. One definition, two functions: its dynamic initializer 0x142a17990 and its atexit
// destructor 0x142b93c30.
SettingT<GameSettingCollection> fAutomaticWeaponBurstFireTime("fAutomaticWeaponBurstFireTime", 1.0f);
}   // namespace f4m_142a17990

// @f4 0x142a17a20
namespace f4m_142a17a20 {
// src: PC_PDB_2019 0x142a17a20: fBeamWidthDefault. One definition, two functions: its dynamic initializer 0x142a17a20 and its atexit
// destructor 0x142b93c70.
SettingT<GameSettingCollection> fBeamWidthDefault("fBeamWidthDefault", 5.0f);
}   // namespace f4m_142a17a20

// @f4 0x142a17a90
namespace f4m_142a17a90 {
// src: PC_PDB_2019 0x142a17a90: fBlockAmountHandToHandMult. One definition, two functions: its dynamic initializer 0x142a17a90 and its atexit
// destructor 0x142b93cb0.
SettingT<GameSettingCollection> fBlockAmountHandToHandMult("fBlockAmountHandToHandMult", 0.25f);
}   // namespace f4m_142a17a90

// @f4 0x142a17b00
namespace f4m_142a17b00 {
// src: PC_PDB_2019 0x142a17b00: fBlockAmountWeaponMult. One definition, two functions: its dynamic initializer 0x142a17b00 and its atexit
// destructor 0x142b93cf0.
SettingT<GameSettingCollection> fBlockAmountWeaponMult("fBlockAmountWeaponMult", 0.5f);
}   // namespace f4m_142a17b00

// @f4 0x142a17b70
namespace f4m_142a17b70 {
// src: PC_PDB_2019 0x142a17b70: fBlockMax. One definition, two functions: its dynamic initializer 0x142a17b70 and its atexit
// destructor 0x142b93d30.
SettingT<GameSettingCollection> fBlockMax("fBlockMax", 0.75f);
}   // namespace f4m_142a17b70

// @f4 0x142a17be0
namespace f4m_142a17be0 {
// src: PC_PDB_2019 0x142a17be0: fBlockPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a17be0 and its atexit
// destructor 0x142b93d70.
SettingT<GameSettingCollection> fBlockPowerAttackMult("fBlockPowerAttackMult", 0.75f);
}   // namespace f4m_142a17be0

// @f4 0x142a17c50
namespace f4m_142a17c50 {
// src: PC_PDB_2019 0x142a17c50: fBlockScoreNoShieldMult. One definition, two functions: its dynamic initializer 0x142a17c50 and its atexit
// destructor 0x142b93db0.
SettingT<GameSettingCollection> fBlockScoreNoShieldMult("fBlockScoreNoShieldMult", 0.5f);
}   // namespace f4m_142a17c50

// @f4 0x142a17cc0
namespace f4m_142a17cc0 {
// src: PC_PDB_2019 0x142a17cc0: fBlockSkillBase. One definition, two functions: its dynamic initializer 0x142a17cc0 and its atexit
// destructor 0x142b93df0.
SettingT<GameSettingCollection> fBlockSkillBase("fBlockSkillBase", 0.0f);
}   // namespace f4m_142a17cc0

// @f4 0x142a17d30
namespace f4m_142a17d30 {
// src: PC_PDB_2019 0x142a17d30: fBlockSkillMult. One definition, two functions: its dynamic initializer 0x142a17d30 and its atexit
// destructor 0x142b93e30.
SettingT<GameSettingCollection> fBlockSkillMult("fBlockSkillMult", 1.0f);
}   // namespace f4m_142a17d30

// @f4 0x142a17e10
namespace f4m_142a17e10 {
// src: PC_PDB_2019 0x142a17e10: fBlockWeaponScaling. One definition, two functions: its dynamic initializer 0x142a17e10 and its atexit
// destructor 0x142b93eb0.
SettingT<GameSettingCollection> fBlockWeaponScaling("fBlockWeaponScaling", 0.05f);
}   // namespace f4m_142a17e10

// @f4 0x142a17e80
namespace f4m_142a17e80 {
// src: PC_PDB_2019 0x142a17e80: fBloodSplatterCountBase. One definition, two functions: its dynamic initializer 0x142a17e80 and its atexit
// destructor 0x142b93ef0.
SettingT<GameSettingCollection> fBloodSplatterCountBase("fBloodSplatterCountBase", 2.0f);
}   // namespace f4m_142a17e80

// @f4 0x142a17ef0
namespace f4m_142a17ef0 {
// src: PC_PDB_2019 0x142a17ef0: fBloodSplatterCountDamageBase. One definition, two functions: its dynamic initializer 0x142a17ef0 and its atexit
// destructor 0x142b93f30.
SettingT<GameSettingCollection> fBloodSplatterCountDamageBase("fBloodSplatterCountDamageBase", 0.0f);
}   // namespace f4m_142a17ef0

// @f4 0x142a17f60
namespace f4m_142a17f60 {
// src: PC_PDB_2019 0x142a17f60: fBloodSplatterCountDamageMult. One definition, two functions: its dynamic initializer 0x142a17f60 and its atexit
// destructor 0x142b93f70.
SettingT<GameSettingCollection> fBloodSplatterCountDamageMult("fBloodSplatterCountDamageMult", 0.1f);
}   // namespace f4m_142a17f60

// @f4 0x142a17fd0
namespace f4m_142a17fd0 {
// src: PC_PDB_2019 0x142a17fd0: fBloodSplatterCountRandomMargin. One definition, two functions: its dynamic initializer 0x142a17fd0 and its atexit
// destructor 0x142b93fb0.
SettingT<GameSettingCollection> fBloodSplatterCountRandomMargin("fBloodSplatterCountRandomMargin", 1.0f);
}   // namespace f4m_142a17fd0
