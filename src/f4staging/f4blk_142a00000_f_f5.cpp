// src/f4staging/f4blk_142a00000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0f000
namespace f4m_142a0f000 {
// src: PC_PDB_2019 0x142a0f000: fCombatSpecialAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a0f000 and its atexit
// destructor 0x142b8eed0.
SettingT<GameSettingCollection> fCombatSpecialAttackChanceMin("fCombatSpecialAttackChanceMin", 0.0f);
}   // namespace f4m_142a0f000

// @f4 0x142a0f070
namespace f4m_142a0f070 {
// src: PC_PDB_2019 0x142a0f070: fCombatSpecialAttackDelayTime. One definition, two functions: its dynamic initializer 0x142a0f070 and its atexit
// destructor 0x142b8ef10.
SettingT<GameSettingCollection> fCombatSpecialAttackDelayTime("fCombatSpecialAttackDelayTime", 5.0f);
}   // namespace f4m_142a0f070

// @f4 0x142a0f0e0
namespace f4m_142a0f0e0 {
// src: PC_PDB_2019 0x142a0f0e0: fCombatStealthPointAttackedMaxValue. One definition, two functions: its dynamic initializer 0x142a0f0e0 and its atexit
// destructor 0x142b8ef50.
SettingT<GameSettingCollection> fCombatStealthPointAttackedMaxValue("fCombatStealthPointAttackedMaxValue", 65.0f);
}   // namespace f4m_142a0f0e0

// @f4 0x142a0f150
namespace f4m_142a0f150 {
// src: PC_PDB_2019 0x142a0f150: fCombatStealthPointDetectedEventMaxValue. One definition, two functions: its dynamic initializer 0x142a0f150 and its atexit
// destructor 0x142b8ef90.
SettingT<GameSettingCollection> fCombatStealthPointDetectedEventMaxValue("fCombatStealthPointDetectedEventMaxValue", 80.0f);
}   // namespace f4m_142a0f150

// @f4 0x142a0f1c0
namespace f4m_142a0f1c0 {
// src: PC_PDB_2019 0x142a0f1c0: fCombatStealthPointDetectionSoundThresholdRadius. One definition, two functions: its dynamic initializer 0x142a0f1c0 and its atexit
// destructor 0x142b8efd0.
SettingT<GameSettingCollection> fCombatStealthPointDetectionSoundThresholdRadius("fCombatStealthPointDetectionSoundThresholdRadius", 512.0f);
}   // namespace f4m_142a0f1c0

// @f4 0x142a0f230
namespace f4m_142a0f230 {
// src: PC_PDB_2019 0x142a0f230: fCombatStealthPointDrainSoundMult. One definition, two functions: its dynamic initializer 0x142a0f230 and its atexit
// destructor 0x142b8f010.
SettingT<GameSettingCollection> fCombatStealthPointDrainSoundMult("fCombatStealthPointDrainSoundMult", 1.5f);
}   // namespace f4m_142a0f230

// @f4 0x142a0f2a0
namespace f4m_142a0f2a0 {
// src: PC_PDB_2019 0x142a0f2a0: fCombatStealthPointDrainVisualMult. One definition, two functions: its dynamic initializer 0x142a0f2a0 and its atexit
// destructor 0x142b8f050.
SettingT<GameSettingCollection> fCombatStealthPointDrainVisualMult("fCombatStealthPointDrainVisualMult", 3.0f);
}   // namespace f4m_142a0f2a0

// @f4 0x142a0f310
namespace f4m_142a0f310 {
// src: PC_PDB_2019 0x142a0f310: fCombatStealthPointKilledMaxValue. One definition, two functions: its dynamic initializer 0x142a0f310 and its atexit
// destructor 0x142b8f090.
SettingT<GameSettingCollection> fCombatStealthPointKilledMaxValue("fCombatStealthPointKilledMaxValue", 50.0f);
}   // namespace f4m_142a0f310

// @f4 0x142a0f380
namespace f4m_142a0f380 {
// src: PC_PDB_2019 0x142a0f380: fCombatStealthPointLOSSoundValueThreshold. One definition, two functions: its dynamic initializer 0x142a0f380 and its atexit
// destructor 0x142b8f0d0.
SettingT<GameSettingCollection> fCombatStealthPointLOSSoundValueThreshold("fCombatStealthPointLOSSoundValueThreshold", 50.0f);
}   // namespace f4m_142a0f380

// @f4 0x142a0f460
namespace f4m_142a0f460 {
// src: PC_PDB_2019 0x142a0f460: fCombatStealthPointRegenAlertDelayTime. One definition, two functions: its dynamic initializer 0x142a0f460 and its atexit
// destructor 0x142b8f150.
SettingT<GameSettingCollection> fCombatStealthPointRegenAlertDelayTime("fCombatStealthPointRegenAlertDelayTime", 10.0f);
}   // namespace f4m_142a0f460

// @f4 0x142a0f4d0
namespace f4m_142a0f4d0 {
// src: PC_PDB_2019 0x142a0f4d0: fCombatStealthPointRegenAlertMult. One definition, two functions: its dynamic initializer 0x142a0f4d0 and its atexit
// destructor 0x142b8f190.
SettingT<GameSettingCollection> fCombatStealthPointRegenAlertMult("fCombatStealthPointRegenAlertMult", 20.0f);
}   // namespace f4m_142a0f4d0

// @f4 0x142a0f540
namespace f4m_142a0f540 {
// src: PC_PDB_2019 0x142a0f540: fCombatStealthPointRegenAttackedDelayTime. One definition, two functions: its dynamic initializer 0x142a0f540 and its atexit
// destructor 0x142b8f1d0.
SettingT<GameSettingCollection> fCombatStealthPointRegenAttackedDelayTime("fCombatStealthPointRegenAttackedDelayTime", 20.0f);
}   // namespace f4m_142a0f540

// @f4 0x142a0f5b0
namespace f4m_142a0f5b0 {
// src: PC_PDB_2019 0x142a0f5b0: fCombatStealthPointRegenDetectedEventDelayTime. One definition, two functions: its dynamic initializer 0x142a0f5b0 and its atexit
// destructor 0x142b8f210.
SettingT<GameSettingCollection> fCombatStealthPointRegenDetectedEventDelayTime("fCombatStealthPointRegenDetectedEventDelayTime", 12.5f);
}   // namespace f4m_142a0f5b0

// @f4 0x142a0f620
namespace f4m_142a0f620 {
// src: PC_PDB_2019 0x142a0f620: fCombatStealthPointRegenHostileMult. One definition, two functions: its dynamic initializer 0x142a0f620 and its atexit
// destructor 0x142b8f250.
SettingT<GameSettingCollection> fCombatStealthPointRegenHostileMult("fCombatStealthPointRegenHostileMult", 10.0f);
}   // namespace f4m_142a0f620

// @f4 0x142a0f690
namespace f4m_142a0f690 {
// src: PC_PDB_2019 0x142a0f690: fCombatStealthPointRegenLostDelayTime. One definition, two functions: its dynamic initializer 0x142a0f690 and its atexit
// destructor 0x142b8f290.
SettingT<GameSettingCollection> fCombatStealthPointRegenLostDelayTime("fCombatStealthPointRegenLostDelayTime", 1.0f);
}   // namespace f4m_142a0f690

// @f4 0x142a0f700
namespace f4m_142a0f700 {
// src: PC_PDB_2019 0x142a0f700: fCombatStealthPointRegenLostMult. One definition, two functions: its dynamic initializer 0x142a0f700 and its atexit
// destructor 0x142b8f2d0.
SettingT<GameSettingCollection> fCombatStealthPointRegenLostMult("fCombatStealthPointRegenLostMult", 10.0f);
}   // namespace f4m_142a0f700

// @f4 0x142a0f7e0
namespace f4m_142a0f7e0 {
// src: PC_PDB_2019 0x142a0f7e0: fCombatStealthPointRegenSearchLocationDelayTime. One definition, two functions: its dynamic initializer 0x142a0f7e0 and its atexit
// destructor 0x142b8f350.
SettingT<GameSettingCollection> fCombatStealthPointRegenSearchLocationDelayTime("fCombatStealthPointRegenSearchLocationDelayTime", 30.0f);
}   // namespace f4m_142a0f7e0

// @f4 0x142a0f850
namespace f4m_142a0f850 {
// src: PC_PDB_2019 0x142a0f850: fCombatStealthPointSoundThreshold. One definition, two functions: its dynamic initializer 0x142a0f850 and its atexit
// destructor 0x142b8f390.
SettingT<GameSettingCollection> fCombatStealthPointSoundThreshold("fCombatStealthPointSoundThreshold", 20.0f);
}   // namespace f4m_142a0f850

// @f4 0x142a0f8c0
namespace f4m_142a0f8c0 {
// src: PC_PDB_2019 0x142a0f8c0: fCombatStrafeChanceMax. One definition, two functions: its dynamic initializer 0x142a0f8c0 and its atexit
// destructor 0x142b8f3d0.
SettingT<GameSettingCollection> fCombatStrafeChanceMax("fCombatStrafeChanceMax", 1.0f);
}   // namespace f4m_142a0f8c0

// @f4 0x142a0f930
namespace f4m_142a0f930 {
// src: PC_PDB_2019 0x142a0f930: fCombatStrafeChanceMin. One definition, two functions: its dynamic initializer 0x142a0f930 and its atexit
// destructor 0x142b8f410.
SettingT<GameSettingCollection> fCombatStrafeChanceMin("fCombatStrafeChanceMin", 0.0f);
}   // namespace f4m_142a0f930

// @f4 0x142a0f9a0
namespace f4m_142a0f9a0 {
// src: PC_PDB_2019 0x142a0f9a0: fCombatStrafeChanceTargetAimBonus. One definition, two functions: its dynamic initializer 0x142a0f9a0 and its atexit
// destructor 0x142b8f450.
SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimBonus("fCombatStrafeChanceTargetAimBonus", 0.25f);
}   // namespace f4m_142a0f9a0

// @f4 0x142a0fa10
namespace f4m_142a0fa10 {
// src: PC_PDB_2019 0x142a0fa10: fCombatStrafeChanceTargetAimCone. One definition, two functions: its dynamic initializer 0x142a0fa10 and its atexit
// destructor 0x142b8f490.
SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimCone("fCombatStrafeChanceTargetAimCone", 2.5f);
}   // namespace f4m_142a0fa10

// @f4 0x142a0faf0
namespace f4m_142a0faf0 {
// src: PC_PDB_2019 0x142a0faf0: fCombatStrafeCrouchDistanceMax. One definition, two functions: its dynamic initializer 0x142a0faf0 and its atexit
// destructor 0x142b8f510.
SettingT<GameSettingCollection> fCombatStrafeCrouchDistanceMax("fCombatStrafeCrouchDistanceMax", 192.0f);
}   // namespace f4m_142a0faf0

// @f4 0x142a0fbd0
namespace f4m_142a0fbd0 {
// src: PC_PDB_2019 0x142a0fbd0: fCombatStrafeDelayTimeMin. One definition, two functions: its dynamic initializer 0x142a0fbd0 and its atexit
// destructor 0x142b8f590.
SettingT<GameSettingCollection> fCombatStrafeDelayTimeMin("fCombatStrafeDelayTimeMin", 0.5f);
}   // namespace f4m_142a0fbd0

// @f4 0x142a0fc40
namespace f4m_142a0fc40 {
// src: PC_PDB_2019 0x142a0fc40: fCombatStrafeDistanceMax. One definition, two functions: its dynamic initializer 0x142a0fc40 and its atexit
// destructor 0x142b8f5d0.
SettingT<GameSettingCollection> fCombatStrafeDistanceMax("fCombatStrafeDistanceMax", 384.0f);
}   // namespace f4m_142a0fc40

// @f4 0x142a0fcb0
namespace f4m_142a0fcb0 {
// src: PC_PDB_2019 0x142a0fcb0: fCombatStrafeDistanceMin. One definition, two functions: its dynamic initializer 0x142a0fcb0 and its atexit
// destructor 0x142b8f610.
SettingT<GameSettingCollection> fCombatStrafeDistanceMin("fCombatStrafeDistanceMin", 64.0f);
}   // namespace f4m_142a0fcb0

// @f4 0x142a0fd90
namespace f4m_142a0fd90 {
// src: PC_PDB_2019 0x142a0fd90: fCombatStrafeMinDistanceRadiusMult. One definition, two functions: its dynamic initializer 0x142a0fd90 and its atexit
// destructor 0x142b8f690.
SettingT<GameSettingCollection> fCombatStrafeMinDistanceRadiusMult("fCombatStrafeMinDistanceRadiusMult", 3.0f);
}   // namespace f4m_142a0fd90
