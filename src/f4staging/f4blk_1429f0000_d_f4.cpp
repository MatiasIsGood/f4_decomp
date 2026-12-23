// src/f4staging/f4blk_1429f0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429fd020
namespace f4m_1429fd020 {
// src: PC_PDB_2019 0x1429fd020: fCombatDodgeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd020 and its atexit
// destructor 0x142b84a50.
SettingT<GameSettingCollection> fCombatDodgeAccelerationMult("fCombatDodgeAccelerationMult", 10.0f);
}   // namespace f4m_1429fd020

// @f4 0x1429fd090
namespace f4m_1429fd090 {
// src: PC_PDB_2019 0x1429fd090: fCombatDodgeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd090 and its atexit
// destructor 0x142b84a90.
SettingT<GameSettingCollection> fCombatDodgeAcceptableThreatScoreMult("fCombatDodgeAcceptableThreatScoreMult", 0.5f);
}   // namespace f4m_1429fd090

// @f4 0x1429fd100
namespace f4m_1429fd100 {
// src: PC_PDB_2019 0x1429fd100: fCombatDodgeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd100 and its atexit
// destructor 0x142b84ad0.
SettingT<GameSettingCollection> fCombatDodgeAnimationDistanceOffset("fCombatDodgeAnimationDistanceOffset", -16.0f);
}   // namespace f4m_1429fd100

// @f4 0x1429fd170
namespace f4m_1429fd170 {
// src: PC_PDB_2019 0x1429fd170: fCombatDodgeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd170 and its atexit
// destructor 0x142b84b10.
SettingT<GameSettingCollection> fCombatDodgeAnticipateThreatTime("fCombatDodgeAnticipateThreatTime", 2.0f);
}   // namespace f4m_1429fd170

// @f4 0x1429fd1e0
namespace f4m_1429fd1e0 {
// src: PC_PDB_2019 0x1429fd1e0: fCombatDodgeBufferDistance. One definition, two functions: its dynamic initializer 0x1429fd1e0 and its atexit
// destructor 0x142b84b50.
SettingT<GameSettingCollection> fCombatDodgeBufferDistance("fCombatDodgeBufferDistance", 64.0f);
}   // namespace f4m_1429fd1e0

// @f4 0x1429fd250
namespace f4m_1429fd250 {
// src: PC_PDB_2019 0x1429fd250: fCombatDodgeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd250 and its atexit
// destructor 0x142b84b90.
SettingT<GameSettingCollection> fCombatDodgeChanceMax("fCombatDodgeChanceMax", 1.0f);
}   // namespace f4m_1429fd250

// @f4 0x1429fd2c0
namespace f4m_1429fd2c0 {
// src: PC_PDB_2019 0x1429fd2c0: fCombatDodgeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd2c0 and its atexit
// destructor 0x142b84bd0.
SettingT<GameSettingCollection> fCombatDodgeChanceMin("fCombatDodgeChanceMin", 0.0f);
}   // namespace f4m_1429fd2c0

// @f4 0x1429fd330
namespace f4m_1429fd330 {
// src: PC_PDB_2019 0x1429fd330: fCombatDodgeCheckThreatTime. One definition, two functions: its dynamic initializer 0x1429fd330 and its atexit
// destructor 0x142b84c10.
SettingT<GameSettingCollection> fCombatDodgeCheckThreatTime("fCombatDodgeCheckThreatTime", 0.1f);
}   // namespace f4m_1429fd330

// @f4 0x1429fd3a0
namespace f4m_1429fd3a0 {
// src: PC_PDB_2019 0x1429fd3a0: fCombatDodgeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd3a0 and its atexit
// destructor 0x142b84c50.
SettingT<GameSettingCollection> fCombatDodgeDecelerationMult("fCombatDodgeDecelerationMult", 10.0f);
}   // namespace f4m_1429fd3a0

// @f4 0x1429fd410
namespace f4m_1429fd410 {
// src: PC_PDB_2019 0x1429fd410: fCombatDodgeGlanceTime. One definition, two functions: its dynamic initializer 0x1429fd410 and its atexit
// destructor 0x142b84c90.
SettingT<GameSettingCollection> fCombatDodgeGlanceTime("fCombatDodgeGlanceTime", 0.5f);
}   // namespace f4m_1429fd410

// @f4 0x1429fd480
namespace f4m_1429fd480 {
// src: PC_PDB_2019 0x1429fd480: fCombatDodgeMovingReactionTime. One definition, two functions: its dynamic initializer 0x1429fd480 and its atexit
// destructor 0x142b84cd0.
SettingT<GameSettingCollection> fCombatDodgeMovingReactionTime("fCombatDodgeMovingReactionTime", 0.25f);
}   // namespace f4m_1429fd480

// @f4 0x1429fd4f0
namespace f4m_1429fd4f0 {
// src: PC_PDB_2019 0x1429fd4f0: fCombatDodgeReactionTime. One definition, two functions: its dynamic initializer 0x1429fd4f0 and its atexit
// destructor 0x142b84d10.
SettingT<GameSettingCollection> fCombatDodgeReactionTime("fCombatDodgeReactionTime", 0.15f);
}   // namespace f4m_1429fd4f0

// @f4 0x1429fd560
namespace f4m_1429fd560 {
// src: PC_PDB_2019 0x1429fd560: fCombatDodgeWaitTime. One definition, two functions: its dynamic initializer 0x1429fd560 and its atexit
// destructor 0x142b84d50.
SettingT<GameSettingCollection> fCombatDodgeWaitTime("fCombatDodgeWaitTime", 1.0f);
}   // namespace f4m_1429fd560

// @f4 0x1429fd5d0
namespace f4m_1429fd5d0 {
// src: PC_PDB_2019 0x1429fd5d0: fCombatEffectiveDistanceAnticipateTime. One definition, two functions: its dynamic initializer 0x1429fd5d0 and its atexit
// destructor 0x142b84d90.
SettingT<GameSettingCollection> fCombatEffectiveDistanceAnticipateTime("fCombatEffectiveDistanceAnticipateTime", 1.0f);
}   // namespace f4m_1429fd5d0

// @f4 0x1429fd640
namespace f4m_1429fd640 {
// src: PC_PDB_2019 0x1429fd640: fCombatEvadeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd640 and its atexit
// destructor 0x142b84dd0.
SettingT<GameSettingCollection> fCombatEvadeAccelerationMult("fCombatEvadeAccelerationMult", 10.0f);
}   // namespace f4m_1429fd640

// @f4 0x1429fd6b0
namespace f4m_1429fd6b0 {
// src: PC_PDB_2019 0x1429fd6b0: fCombatEvadeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd6b0 and its atexit
// destructor 0x142b84e10.
SettingT<GameSettingCollection> fCombatEvadeAcceptableThreatScoreMult("fCombatEvadeAcceptableThreatScoreMult", 0.75f);
}   // namespace f4m_1429fd6b0

// @f4 0x1429fd720
namespace f4m_1429fd720 {
// src: PC_PDB_2019 0x1429fd720: fCombatEvadeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd720 and its atexit
// destructor 0x142b84e50.
SettingT<GameSettingCollection> fCombatEvadeAnimationDistanceOffset("fCombatEvadeAnimationDistanceOffset", -16.0f);
}   // namespace f4m_1429fd720

// @f4 0x1429fd790
namespace f4m_1429fd790 {
// src: PC_PDB_2019 0x1429fd790: fCombatEvadeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd790 and its atexit
// destructor 0x142b84e90.
SettingT<GameSettingCollection> fCombatEvadeAnticipateThreatTime("fCombatEvadeAnticipateThreatTime", 1.0f);
}   // namespace f4m_1429fd790

// @f4 0x1429fd800
namespace f4m_1429fd800 {
// src: PC_PDB_2019 0x1429fd800: fCombatEvadeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd800 and its atexit
// destructor 0x142b84ed0.
SettingT<GameSettingCollection> fCombatEvadeChanceMax("fCombatEvadeChanceMax", 1.0f);
}   // namespace f4m_1429fd800

// @f4 0x1429fd870
namespace f4m_1429fd870 {
// src: PC_PDB_2019 0x1429fd870: fCombatEvadeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd870 and its atexit
// destructor 0x142b84f10.
SettingT<GameSettingCollection> fCombatEvadeChanceMin("fCombatEvadeChanceMin", 0.0f);
}   // namespace f4m_1429fd870

// @f4 0x1429fd8e0
namespace f4m_1429fd8e0 {
// src: PC_PDB_2019 0x1429fd8e0: fCombatEvadeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd8e0 and its atexit
// destructor 0x142b84f50.
SettingT<GameSettingCollection> fCombatEvadeDecelerationMult("fCombatEvadeDecelerationMult", 10.0f);
}   // namespace f4m_1429fd8e0

// @f4 0x1429fd950
namespace f4m_1429fd950 {
// src: PC_PDB_2019 0x1429fd950: fCombatEvadeDistance. One definition, two functions: its dynamic initializer 0x1429fd950 and its atexit
// destructor 0x142b84f90.
SettingT<GameSettingCollection> fCombatEvadeDistance("fCombatEvadeDistance", 256.0f);
}   // namespace f4m_1429fd950

// @f4 0x1429fda30
namespace f4m_1429fda30 {
// src: PC_PDB_2019 0x1429fda30: fCombatEvadeMinPathDistance. One definition, two functions: its dynamic initializer 0x1429fda30 and its atexit
// destructor 0x142b85010.
SettingT<GameSettingCollection> fCombatEvadeMinPathDistance("fCombatEvadeMinPathDistance", 256.0f);
}   // namespace f4m_1429fda30

// @f4 0x1429fdaa0
namespace f4m_1429fdaa0 {
// src: PC_PDB_2019 0x1429fdaa0: fCombatEvadeReactionTime. One definition, two functions: its dynamic initializer 0x1429fdaa0 and its atexit
// destructor 0x142b85050.
SettingT<GameSettingCollection> fCombatEvadeReactionTime("fCombatEvadeReactionTime", 0.25f);
}   // namespace f4m_1429fdaa0

// @f4 0x1429fdb10
namespace f4m_1429fdb10 {
// src: PC_PDB_2019 0x1429fdb10: fCombatEvadeRestartPathDistance. One definition, two functions: its dynamic initializer 0x1429fdb10 and its atexit
// destructor 0x142b85090.
SettingT<GameSettingCollection> fCombatEvadeRestartPathDistance("fCombatEvadeRestartPathDistance", 64.0f);
}   // namespace f4m_1429fdb10

// @f4 0x1429fdb80
namespace f4m_1429fdb80 {
// src: PC_PDB_2019 0x1429fdb80: fCombatEvadeThreatAngle. One definition, two functions: its dynamic initializer 0x1429fdb80 and its atexit
// destructor 0x142b850d0.
SettingT<GameSettingCollection> fCombatEvadeThreatAngle("fCombatEvadeThreatAngle", 20.0f);
}   // namespace f4m_1429fdb80

// @f4 0x1429fdbf0
namespace f4m_1429fdbf0 {
// src: PC_PDB_2019 0x1429fdbf0: fCombatFallbackChanceMax. One definition, two functions: its dynamic initializer 0x1429fdbf0 and its atexit
// destructor 0x142b85110.
SettingT<GameSettingCollection> fCombatFallbackChanceMax("fCombatFallbackChanceMax", 0.5f);
}   // namespace f4m_1429fdbf0

// @f4 0x1429fdcd0
namespace f4m_1429fdcd0 {
// src: PC_PDB_2019 0x1429fdcd0: fCombatFallbackDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdcd0 and its atexit
// destructor 0x142b85190.
SettingT<GameSettingCollection> fCombatFallbackDistanceMax("fCombatFallbackDistanceMax", 256.0f);
}   // namespace f4m_1429fdcd0

// @f4 0x1429fdd40
namespace f4m_1429fdd40 {
// src: PC_PDB_2019 0x1429fdd40: fCombatFallbackDistanceMin. One definition, two functions: its dynamic initializer 0x1429fdd40 and its atexit
// destructor 0x142b851d0.
SettingT<GameSettingCollection> fCombatFallbackDistanceMin("fCombatFallbackDistanceMin", 96.0f);
}   // namespace f4m_1429fdd40

// @f4 0x1429fddb0
namespace f4m_1429fddb0 {
// src: PC_PDB_2019 0x1429fddb0: fCombatFallbackMaxAngle. One definition, two functions: its dynamic initializer 0x1429fddb0 and its atexit
// destructor 0x142b85210.
SettingT<GameSettingCollection> fCombatFallbackMaxAngle("fCombatFallbackMaxAngle", 20.0f);
}   // namespace f4m_1429fddb0

// @f4 0x1429fde20
namespace f4m_1429fde20 {
// src: PC_PDB_2019 0x1429fde20: fCombatFallbackMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429fde20 and its atexit
// destructor 0x142b85250.
SettingT<GameSettingCollection> fCombatFallbackMinMovementDistance("fCombatFallbackMinMovementDistance", 64.0f);
}   // namespace f4m_1429fde20

// @f4 0x1429fde90
namespace f4m_1429fde90 {
// src: PC_PDB_2019 0x1429fde90: fCombatFallbackWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fde90 and its atexit
// destructor 0x142b85290.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMax("fCombatFallbackWaitTimeMax", 1.5f);
}   // namespace f4m_1429fde90

// @f4 0x1429fdf70
namespace f4m_1429fdf70 {
// src: PC_PDB_2019 0x1429fdf70: fCombatFindAllyAttackLocationAllyRadius. One definition, two functions: its dynamic initializer 0x1429fdf70 and its atexit
// destructor 0x142b85310.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationAllyRadius("fCombatFindAllyAttackLocationAllyRadius", 64.0f);
}   // namespace f4m_1429fdf70

// @f4 0x1429fdfe0
namespace f4m_1429fdfe0 {
// src: PC_PDB_2019 0x1429fdfe0: fCombatFindAllyAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdfe0 and its atexit
// destructor 0x142b85350.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMax("fCombatFindAllyAttackLocationDistanceMax", 4096.0f);
}   // namespace f4m_1429fdfe0
