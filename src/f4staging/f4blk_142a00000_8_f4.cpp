// src/f4staging/f4blk_142a00000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a08000
namespace f4m_142a08000 {
// src: PC_PDB_2019 0x142a08000: fCombatProjectileGrenadeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08000 and its atexit
// destructor 0x142b8aed0.
SettingT<GameSettingCollection> fCombatProjectileGrenadeMaxRangeMult("fCombatProjectileGrenadeMaxRangeMult", 1.0f);
}   // namespace f4m_142a08000

// @f4 0x142a08070
namespace f4m_142a08070 {
// src: PC_PDB_2019 0x142a08070: fCombatProjectileMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08070 and its atexit
// destructor 0x142b8af10.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeMult("fCombatProjectileMaxRangeMult", 0.9f);
}   // namespace f4m_142a08070

// @f4 0x142a080e0
namespace f4m_142a080e0 {
// src: PC_PDB_2019 0x142a080e0: fCombatQuestActorOffNavmeshTimeThreshold. One definition, two functions: its dynamic initializer 0x142a080e0 and its atexit
// destructor 0x142b8af50.
SettingT<GameSettingCollection> fCombatQuestActorOffNavmeshTimeThreshold("fCombatQuestActorOffNavmeshTimeThreshold", 10.0f);
}   // namespace f4m_142a080e0

// @f4 0x142a08150
namespace f4m_142a08150 {
// src: PC_PDB_2019 0x142a08150: fCombatRangeSize. One definition, two functions: its dynamic initializer 0x142a08150 and its atexit
// destructor 0x142b8af90.
SettingT<GameSettingCollection> fCombatRangeSize("fCombatRangeSize", 256.0f);
}   // namespace f4m_142a08150

// @f4 0x142a081c0
namespace f4m_142a081c0 {
// src: PC_PDB_2019 0x142a081c0: fCombatRangedBowAimVariance. One definition, two functions: its dynamic initializer 0x142a081c0 and its atexit
// destructor 0x142b8afd0.
SettingT<GameSettingCollection> fCombatRangedBowAimVariance("fCombatRangedBowAimVariance", 0.9f);
}   // namespace f4m_142a081c0

// @f4 0x142a082a0
namespace f4m_142a082a0 {
// src: PC_PDB_2019 0x142a082a0: fCombatRangedBowAttackChanceLastAttackBonusTime. One definition, two functions: its dynamic initializer 0x142a082a0 and its atexit
// destructor 0x142b8b050.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonusTime("fCombatRangedBowAttackChanceLastAttackBonusTime", 10.0f);
}   // namespace f4m_142a082a0

// @f4 0x142a08310
namespace f4m_142a08310 {
// src: PC_PDB_2019 0x142a08310: fCombatRangedBowAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a08310 and its atexit
// destructor 0x142b8b090.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMax("fCombatRangedBowAttackChanceMax", 1.0f);
}   // namespace f4m_142a08310

// @f4 0x142a08380
namespace f4m_142a08380 {
// src: PC_PDB_2019 0x142a08380: fCombatRangedBowAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a08380 and its atexit
// destructor 0x142b8b0d0.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMin("fCombatRangedBowAttackChanceMin", 0.05f);
}   // namespace f4m_142a08380

// @f4 0x142a083f0
namespace f4m_142a083f0 {
// src: PC_PDB_2019 0x142a083f0: fCombatRangedBowAttackHoldTimeAbsoluteMin. One definition, two functions: its dynamic initializer 0x142a083f0 and its atexit
// destructor 0x142b8b110.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeAbsoluteMin("fCombatRangedBowAttackHoldTimeAbsoluteMin", 0.1f);
}   // namespace f4m_142a083f0

// @f4 0x142a08460
namespace f4m_142a08460 {
// src: PC_PDB_2019 0x142a08460: fCombatRangedBowAttackHoldTimeMax. One definition, two functions: its dynamic initializer 0x142a08460 and its atexit
// destructor 0x142b8b150.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMax("fCombatRangedBowAttackHoldTimeMax", 1.5f);
}   // namespace f4m_142a08460

// @f4 0x142a084d0
namespace f4m_142a084d0 {
// src: PC_PDB_2019 0x142a084d0: fCombatRangedBowAttackHoldTimeMin. One definition, two functions: its dynamic initializer 0x142a084d0 and its atexit
// destructor 0x142b8b190.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMin("fCombatRangedBowAttackHoldTimeMin", 0.25f);
}   // namespace f4m_142a084d0

// @f4 0x142a085b0
namespace f4m_142a085b0 {
// src: PC_PDB_2019 0x142a085b0: fCombatRangedBowAttackMaximumHoldTime. One definition, two functions: its dynamic initializer 0x142a085b0 and its atexit
// destructor 0x142b8b210.
SettingT<GameSettingCollection> fCombatRangedBowAttackMaximumHoldTime("fCombatRangedBowAttackMaximumHoldTime", 10.0f);
}   // namespace f4m_142a085b0

// @f4 0x142a08620
namespace f4m_142a08620 {
// src: PC_PDB_2019 0x142a08620: fCombatRangedBowProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a08620 and its atexit
// destructor 0x142b8b250.
SettingT<GameSettingCollection> fCombatRangedBowProjectileFiringArc("fCombatRangedBowProjectileFiringArc", 30.0f);
}   // namespace f4m_142a08620

// @f4 0x142a08690
namespace f4m_142a08690 {
// src: PC_PDB_2019 0x142a08690: fCombatRangedDistance. One definition, two functions: its dynamic initializer 0x142a08690 and its atexit
// destructor 0x142b8b290.
SettingT<GameSettingCollection> fCombatRangedDistance("fCombatRangedDistance", 1024.0f);
}   // namespace f4m_142a08690

// @f4 0x142a08770
namespace f4m_142a08770 {
// src: PC_PDB_2019 0x142a08770: fCombatRangedGrenadeFlushTargetDelay. One definition, two functions: its dynamic initializer 0x142a08770 and its atexit
// destructor 0x142b8b310.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetDelay("fCombatRangedGrenadeFlushTargetDelay", 15.0f);
}   // namespace f4m_142a08770

// @f4 0x142a087e0
namespace f4m_142a087e0 {
// src: PC_PDB_2019 0x142a087e0: fCombatRangedGrenadeFlushTargetGroupDelay. One definition, two functions: its dynamic initializer 0x142a087e0 and its atexit
// destructor 0x142b8b350.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetGroupDelay("fCombatRangedGrenadeFlushTargetGroupDelay", 5.0f);
}   // namespace f4m_142a087e0

// @f4 0x142a08850
namespace f4m_142a08850 {
// src: PC_PDB_2019 0x142a08850: fCombatRangedGrenadeFlushTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x142a08850 and its atexit
// destructor 0x142b8b390.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetLastSeenTime("fCombatRangedGrenadeFlushTargetLastSeenTime", 5.0f);
}   // namespace f4m_142a08850

// @f4 0x142a088c0
namespace f4m_142a088c0 {
// src: PC_PDB_2019 0x142a088c0: fCombatRangedGrenadeProjectileDelay. One definition, two functions: its dynamic initializer 0x142a088c0 and its atexit
// destructor 0x142b8b3d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileDelay("fCombatRangedGrenadeProjectileDelay", 0.5f);
}   // namespace f4m_142a088c0

// @f4 0x142a08930
namespace f4m_142a08930 {
// src: PC_PDB_2019 0x142a08930: fCombatRangedGrenadeProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a08930 and its atexit
// destructor 0x142b8b410.
SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc("fCombatRangedGrenadeProjectileFiringArc", 30.0f);
}   // namespace f4m_142a08930

// @f4 0x142a089a0
namespace f4m_142a089a0 {
// src: PC_PDB_2019 0x142a089a0: fCombatRangedGrenadeSuppressChance. One definition, two functions: its dynamic initializer 0x142a089a0 and its atexit
// destructor 0x142b8b450.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChance("fCombatRangedGrenadeSuppressChance", 0.75f);
}   // namespace f4m_142a089a0

// @f4 0x142a08a10
namespace f4m_142a08a10 {
// src: PC_PDB_2019 0x142a08a10: fCombatRangedGrenadeSuppressChanceSelf. One definition, two functions: its dynamic initializer 0x142a08a10 and its atexit
// destructor 0x142b8b490.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChanceSelf("fCombatRangedGrenadeSuppressChanceSelf", 0.5f);
}   // namespace f4m_142a08a10

// @f4 0x142a08a80
namespace f4m_142a08a80 {
// src: PC_PDB_2019 0x142a08a80: fCombatRangedGrenadeSuppressScoreMult. One definition, two functions: its dynamic initializer 0x142a08a80 and its atexit
// destructor 0x142b8b4d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressScoreMult("fCombatRangedGrenadeSuppressScoreMult", 0.25f);
}   // namespace f4m_142a08a80

// @f4 0x142a08af0
namespace f4m_142a08af0 {
// src: PC_PDB_2019 0x142a08af0: fCombatRangedGrenadeThrowAtGroupMinExplosionRadius. One definition, two functions: its dynamic initializer 0x142a08af0 and its atexit
// destructor 0x142b8b510.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowAtGroupMinExplosionRadius("fCombatRangedGrenadeThrowAtGroupMinExplosionRadius", 192.0f);
}   // namespace f4m_142a08af0

// @f4 0x142a08b60
namespace f4m_142a08b60 {
// src: PC_PDB_2019 0x142a08b60: fCombatRangedGrenadeThrowChanceMax. One definition, two functions: its dynamic initializer 0x142a08b60 and its atexit
// destructor 0x142b8b550.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMax("fCombatRangedGrenadeThrowChanceMax", 0.05f);
}   // namespace f4m_142a08b60

// @f4 0x142a08bd0
namespace f4m_142a08bd0 {
// src: PC_PDB_2019 0x142a08bd0: fCombatRangedGrenadeThrowChanceMin. One definition, two functions: its dynamic initializer 0x142a08bd0 and its atexit
// destructor 0x142b8b590.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMin("fCombatRangedGrenadeThrowChanceMin", 0.0f);
}   // namespace f4m_142a08bd0

// @f4 0x142a08c40
namespace f4m_142a08c40 {
// src: PC_PDB_2019 0x142a08c40: fCombatRangedGrenadeThrowChanceMultCover. One definition, two functions: its dynamic initializer 0x142a08c40 and its atexit
// destructor 0x142b8b5d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultCover("fCombatRangedGrenadeThrowChanceMultCover", 0.5f);
}   // namespace f4m_142a08c40

// @f4 0x142a08cb0
namespace f4m_142a08cb0 {
// src: PC_PDB_2019 0x142a08cb0: fCombatRangedGrenadeThrowChanceMultInitial. One definition, two functions: its dynamic initializer 0x142a08cb0 and its atexit
// destructor 0x142b8b610.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultInitial("fCombatRangedGrenadeThrowChanceMultInitial", 2.0f);
}   // namespace f4m_142a08cb0

// @f4 0x142a08d20
namespace f4m_142a08d20 {
// src: PC_PDB_2019 0x142a08d20: fCombatRangedGrenadeThrowChanceMultLimited. One definition, two functions: its dynamic initializer 0x142a08d20 and its atexit
// destructor 0x142b8b650.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultLimited("fCombatRangedGrenadeThrowChanceMultLimited", 0.25f);
}   // namespace f4m_142a08d20

// @f4 0x142a08d90
namespace f4m_142a08d90 {
// src: PC_PDB_2019 0x142a08d90: fCombatRangedGrenadeThrowChanceMultMax. One definition, two functions: its dynamic initializer 0x142a08d90 and its atexit
// destructor 0x142b8b690.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMax("fCombatRangedGrenadeThrowChanceMultMax", 10.0f);
}   // namespace f4m_142a08d90

// @f4 0x142a08e00
namespace f4m_142a08e00 {
// src: PC_PDB_2019 0x142a08e00: fCombatRangedGrenadeThrowChanceMultMin. One definition, two functions: its dynamic initializer 0x142a08e00 and its atexit
// destructor 0x142b8b6d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMin("fCombatRangedGrenadeThrowChanceMultMin", 1.0f);
}   // namespace f4m_142a08e00

// @f4 0x142a08e70
namespace f4m_142a08e70 {
// src: PC_PDB_2019 0x142a08e70: fCombatRangedGrenadeThrowChanceMultSuppressing. One definition, two functions: its dynamic initializer 0x142a08e70 and its atexit
// destructor 0x142b8b710.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultSuppressing("fCombatRangedGrenadeThrowChanceMultSuppressing", 10.0f);
}   // namespace f4m_142a08e70

// @f4 0x142a08ee0
namespace f4m_142a08ee0 {
// src: PC_PDB_2019 0x142a08ee0: fCombatRangedGrenadeThrowChanceMultTimeMax. One definition, two functions: its dynamic initializer 0x142a08ee0 and its atexit
// destructor 0x142b8b750.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMax("fCombatRangedGrenadeThrowChanceMultTimeMax", 30.0f);
}   // namespace f4m_142a08ee0

// @f4 0x142a08fc0
namespace f4m_142a08fc0 {
// src: PC_PDB_2019 0x142a08fc0: fCombatRangedGrenadeThrowDelay. One definition, two functions: its dynamic initializer 0x142a08fc0 and its atexit
// destructor 0x142b8b7d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowDelay("fCombatRangedGrenadeThrowDelay", 7.5f);
}   // namespace f4m_142a08fc0
