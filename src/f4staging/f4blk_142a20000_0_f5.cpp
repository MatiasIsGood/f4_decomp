// src/f4staging/f4blk_142a20000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a20000
namespace f4m_142a20000 {
// src: PC_PDB_2019 0x142a20000: fKnockbackAgilBase. One definition, two functions: its dynamic initializer 0x142a20000 and its atexit
// destructor 0x142b988f0.
SettingT<GameSettingCollection> fKnockbackAgilBase("fKnockbackAgilBase", 1.0f);
}   // namespace f4m_142a20000

// @f4 0x142a20070
namespace f4m_142a20070 {
// src: PC_PDB_2019 0x142a20070: fKnockbackAgilMult. One definition, two functions: its dynamic initializer 0x142a20070 and its atexit
// destructor 0x142b98930.
SettingT<GameSettingCollection> fKnockbackAgilMult("fKnockbackAgilMult", -0.008f);
}   // namespace f4m_142a20070

// @f4 0x142a200e0
namespace f4m_142a200e0 {
// src: PC_PDB_2019 0x142a200e0: fKnockbackDamageBase. One definition, two functions: its dynamic initializer 0x142a200e0 and its atexit
// destructor 0x142b98970.
SettingT<GameSettingCollection> fKnockbackDamageBase("fKnockbackDamageBase", 50.0f);
}   // namespace f4m_142a200e0

// @f4 0x142a20150
namespace f4m_142a20150 {
// src: PC_PDB_2019 0x142a20150: fKnockbackDamageMult. One definition, two functions: its dynamic initializer 0x142a20150 and its atexit
// destructor 0x142b989b0.
SettingT<GameSettingCollection> fKnockbackDamageMult("fKnockbackDamageMult", 10.0f);
}   // namespace f4m_142a20150

// @f4 0x142a201c0
namespace f4m_142a201c0 {
// src: PC_PDB_2019 0x142a201c0: fKnockbackForceMax. One definition, two functions: its dynamic initializer 0x142a201c0 and its atexit
// destructor 0x142b989f0.
SettingT<GameSettingCollection> fKnockbackForceMax("fKnockbackForceMax", 512.0f);
}   // namespace f4m_142a201c0

// @f4 0x142a202a0
namespace f4m_142a202a0 {
// src: PC_PDB_2019 0x142a202a0: fKnockdownAgilBase. One definition, two functions: its dynamic initializer 0x142a202a0 and its atexit
// destructor 0x142b98a70.
SettingT<GameSettingCollection> fKnockdownAgilBase("fKnockdownAgilBase", 0.0f);
}   // namespace f4m_142a202a0

// @f4 0x142a20310
namespace f4m_142a20310 {
// src: PC_PDB_2019 0x142a20310: fKnockdownAgilMult. One definition, two functions: its dynamic initializer 0x142a20310 and its atexit
// destructor 0x142b98ab0.
SettingT<GameSettingCollection> fKnockdownAgilMult("fKnockdownAgilMult", 1.0f);
}   // namespace f4m_142a20310

// @f4 0x142a20380
namespace f4m_142a20380 {
// src: PC_PDB_2019 0x142a20380: fKnockdownBaseHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20380 and its atexit
// destructor 0x142b98af0.
SettingT<GameSettingCollection> fKnockdownBaseHealthThreshold("fKnockdownBaseHealthThreshold", 75.0f);
}   // namespace f4m_142a20380

// @f4 0x142a203f0
namespace f4m_142a203f0 {
// src: PC_PDB_2019 0x142a203f0: fKnockdownChance. One definition, two functions: its dynamic initializer 0x142a203f0 and its atexit
// destructor 0x142b98b30.
SettingT<GameSettingCollection> fKnockdownChance("fKnockdownChance", 0.25f);
}   // namespace f4m_142a203f0

// @f4 0x142a20460
namespace f4m_142a20460 {
// src: PC_PDB_2019 0x142a20460: fKnockdownCurrentHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20460 and its atexit
// destructor 0x142b98b70.
SettingT<GameSettingCollection> fKnockdownCurrentHealthThreshold("fKnockdownCurrentHealthThreshold", 25.0f);
}   // namespace f4m_142a20460

// @f4 0x142a204d0
namespace f4m_142a204d0 {
// src: PC_PDB_2019 0x142a204d0: fKnockdownDamageBase. One definition, two functions: its dynamic initializer 0x142a204d0 and its atexit
// destructor 0x142b98bb0.
SettingT<GameSettingCollection> fKnockdownDamageBase("fKnockdownDamageBase", 0.0f);
}   // namespace f4m_142a204d0

// @f4 0x142a20540
namespace f4m_142a20540 {
// src: PC_PDB_2019 0x142a20540: fKnockdownDamageMult. One definition, two functions: its dynamic initializer 0x142a20540 and its atexit
// destructor 0x142b98bf0.
SettingT<GameSettingCollection> fKnockdownDamageMult("fKnockdownDamageMult", 0.3f);
}   // namespace f4m_142a20540

// @f4 0x142a205b0
namespace f4m_142a205b0 {
// src: PC_PDB_2019 0x142a205b0: fLargeProjectilePickBufferSize. One definition, two functions: its dynamic initializer 0x142a205b0 and its atexit
// destructor 0x142b98c30.
SettingT<GameSettingCollection> fLargeProjectilePickBufferSize("fLargeProjectilePickBufferSize", 4.0f);
}   // namespace f4m_142a205b0

// @f4 0x142a20620
namespace f4m_142a20620 {
// src: PC_PDB_2019 0x142a20620: fLargeProjectileSize. One definition, two functions: its dynamic initializer 0x142a20620 and its atexit
// destructor 0x142b98c70.
SettingT<GameSettingCollection> fLargeProjectileSize("fLargeProjectileSize", 5.0f);
}   // namespace f4m_142a20620

// @f4 0x142a20690
namespace f4m_142a20690 {
// src: PC_PDB_2019 0x142a20690: fLimbArmorBase. One definition, two functions: its dynamic initializer 0x142a20690 and its atexit
// destructor 0x142b98cb0.
SettingT<GameSettingCollection> fLimbArmorBase("fLimbArmorBase", 0.0f);
}   // namespace f4m_142a20690

// @f4 0x142a20700
namespace f4m_142a20700 {
// src: PC_PDB_2019 0x142a20700: fLimbArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a20700 and its atexit
// destructor 0x142b98cf0.
SettingT<GameSettingCollection> fLimbArmorDmgReductionExp("fLimbArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a20700

// @f4 0x142a20770
namespace f4m_142a20770 {
// src: PC_PDB_2019 0x142a20770: fLimbArmorFactor. One definition, two functions: its dynamic initializer 0x142a20770 and its atexit
// destructor 0x142b98d30.
SettingT<GameSettingCollection> fLimbArmorFactor("fLimbArmorFactor", 1.0f);
}   // namespace f4m_142a20770

// @f4 0x142a207e0
namespace f4m_142a207e0 {
// src: PC_PDB_2019 0x142a207e0: fLimbDamageBase. One definition, two functions: its dynamic initializer 0x142a207e0 and its atexit
// destructor 0x142b98d70.
SettingT<GameSettingCollection> fLimbDamageBase("fLimbDamageBase", 0.0f);
}   // namespace f4m_142a207e0

// @f4 0x142a20850
namespace f4m_142a20850 {
// src: PC_PDB_2019 0x142a20850: fLimbDamageFactor. One definition, two functions: its dynamic initializer 0x142a20850 and its atexit
// destructor 0x142b98db0.
SettingT<GameSettingCollection> fLimbDamageFactor("fLimbDamageFactor", 0.25f);
}   // namespace f4m_142a20850

// @f4 0x142a208c0
namespace f4m_142a208c0 {
// src: PC_PDB_2019 0x142a208c0: fLimbMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a208c0 and its atexit
// destructor 0x142b98df0.
SettingT<GameSettingCollection> fLimbMaxDamageReduction("fLimbMaxDamageReduction", 0.85f);
}   // namespace f4m_142a208c0

// @f4 0x142a20930
namespace f4m_142a20930 {
// src: PC_PDB_2019 0x142a20930: fLimbMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a20930 and its atexit
// destructor 0x142b98e30.
SettingT<GameSettingCollection> fLimbMinDamageReduction("fLimbMinDamageReduction", 0.01f);
}   // namespace f4m_142a20930

// @f4 0x142a209e0
namespace f4m_142a209e0 {
// src: PC_PDB_2019 0x142a209e0: fMeleeMovementRestrictionsUpdateTime. One definition, two functions: its dynamic initializer 0x142a209e0 and its atexit
// destructor 0x142b98e70.
SettingT<GameSettingCollection> fMeleeMovementRestrictionsUpdateTime("fMeleeMovementRestrictionsUpdateTime", 1.0f);
}   // namespace f4m_142a209e0

// @f4 0x142a20a50
namespace f4m_142a20a50 {
// src: PC_PDB_2019 0x142a20a50: fMeleeSweepViewAngleMult. One definition, two functions: its dynamic initializer 0x142a20a50 and its atexit
// destructor 0x142b98eb0.
SettingT<GameSettingCollection> fMeleeSweepViewAngleMult("fMeleeSweepViewAngleMult", 2.0f);
}   // namespace f4m_142a20a50

// @f4 0x142a20ac0
namespace f4m_142a20ac0 {
// src: PC_PDB_2019 0x142a20ac0: fMineAgeMax. One definition, two functions: its dynamic initializer 0x142a20ac0 and its atexit
// destructor 0x142b98ef0.
SettingT<GameSettingCollection> fMineAgeMax("fMineAgeMax", 0.0f);
}   // namespace f4m_142a20ac0

// @f4 0x142a20b30
namespace f4m_142a20b30 {
// src: PC_PDB_2019 0x142a20b30: fMineAngularDamping. One definition, two functions: its dynamic initializer 0x142a20b30 and its atexit
// destructor 0x142b98f30.
SettingT<GameSettingCollection> fMineAngularDamping("fMineAngularDamping", 10.0f);
}   // namespace f4m_142a20b30

// @f4 0x142a20ba0
namespace f4m_142a20ba0 {
// src: PC_PDB_2019 0x142a20ba0: fMineExteriorRadiusMult. One definition, two functions: its dynamic initializer 0x142a20ba0 and its atexit
// destructor 0x142b98f70.
SettingT<GameSettingCollection> fMineExteriorRadiusMult("fMineExteriorRadiusMult", 1.0f);
}   // namespace f4m_142a20ba0

// @f4 0x142a20c10
namespace f4m_142a20c10 {
// src: PC_PDB_2019 0x142a20c10: fMineLinearDamping. One definition, two functions: its dynamic initializer 0x142a20c10 and its atexit
// destructor 0x142b98fb0.
SettingT<GameSettingCollection> fMineLinearDamping("fMineLinearDamping", 0.75f);
}   // namespace f4m_142a20c10

// @f4 0x142a20c80
namespace f4m_142a20c80 {
// src: PC_PDB_2019 0x142a20c80: fMinesBlinkFast. One definition, two functions: its dynamic initializer 0x142a20c80 and its atexit
// destructor 0x142b98ff0.
SettingT<GameSettingCollection> fMinesBlinkFast("fMinesBlinkFast", 0.1f);
}   // namespace f4m_142a20c80

// @f4 0x142a20cf0
namespace f4m_142a20cf0 {
// src: PC_PDB_2019 0x142a20cf0: fMinesBlinkMax. One definition, two functions: its dynamic initializer 0x142a20cf0 and its atexit
// destructor 0x142b99030.
SettingT<GameSettingCollection> fMinesBlinkMax("fMinesBlinkMax", 2.0f);
}   // namespace f4m_142a20cf0

// @f4 0x142a20d60
namespace f4m_142a20d60 {
// src: PC_PDB_2019 0x142a20d60: fMinesBlinkSlow. One definition, two functions: its dynamic initializer 0x142a20d60 and its atexit
// destructor 0x142b99070.
SettingT<GameSettingCollection> fMinesBlinkSlow("fMinesBlinkSlow", 0.25f);
}   // namespace f4m_142a20d60

// @f4 0x142a20e40
namespace f4m_142a20e40 {
// src: PC_PDB_2019 0x142a20e40: fMissileIgnoreNearCollisionDist. One definition, two functions: its dynamic initializer 0x142a20e40 and its atexit
// destructor 0x142b990f0.
SettingT<GameSettingCollection> fMissileIgnoreNearCollisionDist("fMissileIgnoreNearCollisionDist", 300.0f);
}   // namespace f4m_142a20e40

// @f4 0x142a20eb0
namespace f4m_142a20eb0 {
// src: PC_PDB_2019 0x142a20eb0: fMissileSeekStrength. One definition, two functions: its dynamic initializer 0x142a20eb0 and its atexit
// destructor 0x142b99130.
SettingT<GameSettingCollection> fMissileSeekStrength("fMissileSeekStrength", 0.00084f);
}   // namespace f4m_142a20eb0

// @f4 0x142a20f20
namespace f4m_142a20f20 {
// src: PC_PDB_2019 0x142a20f20: fMotionBlur. One definition, two functions: its dynamic initializer 0x142a20f20 and its atexit
// destructor 0x142b99170.
SettingT<GameSettingCollection> fMotionBlur("fMotionBlur", 0.0f);
}   // namespace f4m_142a20f20

// @f4 0x142a20f90
namespace f4m_142a20f90 {
// src: PC_PDB_2019 0x142a20f90: fMovementNearTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a20f90 and its atexit
// destructor 0x142b991b0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidCost("fMovementNearTargetAvoidCost", 25.0f);
}   // namespace f4m_142a20f90
