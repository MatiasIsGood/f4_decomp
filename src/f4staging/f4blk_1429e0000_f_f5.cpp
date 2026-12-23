// src/f4staging/f4blk_1429e0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ef020
namespace f4m_1429ef020 {
// src: PC_PDB_2019 0x1429ef020: fCombatAimProjectileVarianceTorsoMult. One definition, two functions: its dynamic initializer 0x1429ef020 and its atexit
// destructor 0x142b7ca50.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceTorsoMult("fCombatAimProjectileVarianceTorsoMult", 0.75f);
}   // namespace f4m_1429ef020

// @f4 0x1429ef090
namespace f4m_1429ef090 {
// src: PC_PDB_2019 0x1429ef090: fCombatAimTrackTargetLastKnownThreshold. One definition, two functions: its dynamic initializer 0x1429ef090 and its atexit
// destructor 0x142b7ca90.
SettingT<GameSettingCollection> fCombatAimTrackTargetLastKnownThreshold("fCombatAimTrackTargetLastKnownThreshold", 1.0f);
}   // namespace f4m_1429ef090

// @f4 0x1429ef100
namespace f4m_1429ef100 {
// src: PC_PDB_2019 0x1429ef100: fCombatAimTrackTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef100 and its atexit
// destructor 0x142b7cad0.
SettingT<GameSettingCollection> fCombatAimTrackTargetUpdateTime("fCombatAimTrackTargetUpdateTime", 0.33f);
}   // namespace f4m_1429ef100

// @f4 0x1429ef170
namespace f4m_1429ef170 {
// src: PC_PDB_2019 0x1429ef170: fCombatAlternateTargetAttackTime. One definition, two functions: its dynamic initializer 0x1429ef170 and its atexit
// destructor 0x142b7cb10.
SettingT<GameSettingCollection> fCombatAlternateTargetAttackTime("fCombatAlternateTargetAttackTime", 3.0f);
}   // namespace f4m_1429ef170

// @f4 0x1429ef1e0
namespace f4m_1429ef1e0 {
// src: PC_PDB_2019 0x1429ef1e0: fCombatAlternateTargetAttractionMaximumRange. One definition, two functions: its dynamic initializer 0x1429ef1e0 and its atexit
// destructor 0x142b7cb50.
SettingT<GameSettingCollection> fCombatAlternateTargetAttractionMaximumRange("fCombatAlternateTargetAttractionMaximumRange", 2048.0f);
}   // namespace f4m_1429ef1e0

// @f4 0x1429ef250
namespace f4m_1429ef250 {
// src: PC_PDB_2019 0x1429ef250: fCombatAlternateTargetCheckBlockedTime. One definition, two functions: its dynamic initializer 0x1429ef250 and its atexit
// destructor 0x142b7cb90.
SettingT<GameSettingCollection> fCombatAlternateTargetCheckBlockedTime("fCombatAlternateTargetCheckBlockedTime", 0.5f);
}   // namespace f4m_1429ef250

// @f4 0x1429ef2c0
namespace f4m_1429ef2c0 {
// src: PC_PDB_2019 0x1429ef2c0: fCombatAlternateTargetDPSMult. One definition, two functions: its dynamic initializer 0x1429ef2c0 and its atexit
// destructor 0x142b7cbd0.
SettingT<GameSettingCollection> fCombatAlternateTargetDPSMult("fCombatAlternateTargetDPSMult", 1.0f);
}   // namespace f4m_1429ef2c0

// @f4 0x1429ef330
namespace f4m_1429ef330 {
// src: PC_PDB_2019 0x1429ef330: fCombatAlternateTargetMinimumRange. One definition, two functions: its dynamic initializer 0x1429ef330 and its atexit
// destructor 0x142b7cc10.
SettingT<GameSettingCollection> fCombatAlternateTargetMinimumRange("fCombatAlternateTargetMinimumRange", 512.0f);
}   // namespace f4m_1429ef330

// @f4 0x1429ef3a0
namespace f4m_1429ef3a0 {
// src: PC_PDB_2019 0x1429ef3a0: fCombatAlternateTargetSearchBoundDistance. One definition, two functions: its dynamic initializer 0x1429ef3a0 and its atexit
// destructor 0x142b7cc50.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchBoundDistance("fCombatAlternateTargetSearchBoundDistance", 256.0f);
}   // namespace f4m_1429ef3a0

// @f4 0x1429ef410
namespace f4m_1429ef410 {
// src: PC_PDB_2019 0x1429ef410: fCombatAlternateTargetSearchDistance. One definition, two functions: its dynamic initializer 0x1429ef410 and its atexit
// destructor 0x142b7cc90.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchDistance("fCombatAlternateTargetSearchDistance", 512.0f);
}   // namespace f4m_1429ef410

// @f4 0x1429ef480
namespace f4m_1429ef480 {
// src: PC_PDB_2019 0x1429ef480: fCombatAlternateTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef480 and its atexit
// destructor 0x142b7ccd0.
SettingT<GameSettingCollection> fCombatAlternateTargetUpdateTime("fCombatAlternateTargetUpdateTime", 1.0f);
}   // namespace f4m_1429ef480

// @f4 0x1429ef4f0
namespace f4m_1429ef4f0 {
// src: PC_PDB_2019 0x1429ef4f0: fCombatAnimationDirectionTweenSpeed. One definition, two functions: its dynamic initializer 0x1429ef4f0 and its atexit
// destructor 0x142b7cd10.
SettingT<GameSettingCollection> fCombatAnimationDirectionTweenSpeed("fCombatAnimationDirectionTweenSpeed", 180.0f);
}   // namespace f4m_1429ef4f0

// @f4 0x1429ef560
namespace f4m_1429ef560 {
// src: PC_PDB_2019 0x1429ef560: fCombatAnticipateAttackReachMult. One definition, two functions: its dynamic initializer 0x1429ef560 and its atexit
// destructor 0x142b7cd50.
SettingT<GameSettingCollection> fCombatAnticipateAttackReachMult("fCombatAnticipateAttackReachMult", 1.5f);
}   // namespace f4m_1429ef560

// @f4 0x1429ef5d0
namespace f4m_1429ef5d0 {
// src: PC_PDB_2019 0x1429ef5d0: fCombatAnticipateAttackStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429ef5d0 and its atexit
// destructor 0x142b7cd90.
SettingT<GameSettingCollection> fCombatAnticipateAttackStrikeAngleMult("fCombatAnticipateAttackStrikeAngleMult", 1.25f);
}   // namespace f4m_1429ef5d0

// @f4 0x1429ef640
namespace f4m_1429ef640 {
// src: PC_PDB_2019 0x1429ef640: fCombatAnticipateTime. One definition, two functions: its dynamic initializer 0x1429ef640 and its atexit
// destructor 0x142b7cdd0.
SettingT<GameSettingCollection> fCombatAnticipateTime("fCombatAnticipateTime", 0.5f);
}   // namespace f4m_1429ef640

// @f4 0x1429ef6b0
namespace f4m_1429ef6b0 {
// src: PC_PDB_2019 0x1429ef6b0: fCombatAnticipatedLocationCheckDistance. One definition, two functions: its dynamic initializer 0x1429ef6b0 and its atexit
// destructor 0x142b7ce10.
SettingT<GameSettingCollection> fCombatAnticipatedLocationCheckDistance("fCombatAnticipatedLocationCheckDistance", 32.0f);
}   // namespace f4m_1429ef6b0

// @f4 0x1429ef720
namespace f4m_1429ef720 {
// src: PC_PDB_2019 0x1429ef720: fCombatAnticipatedLocationMinTime. One definition, two functions: its dynamic initializer 0x1429ef720 and its atexit
// destructor 0x142b7ce50.
SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime("fCombatAnticipatedLocationMinTime", 0.0167f);
}   // namespace f4m_1429ef720

// @f4 0x1429ef790
namespace f4m_1429ef790 {
// src: PC_PDB_2019 0x1429ef790: fCombatApproachTargetSlowdownDecelerationMult. One definition, two functions: its dynamic initializer 0x1429ef790 and its atexit
// destructor 0x142b7ce90.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDecelerationMult("fCombatApproachTargetSlowdownDecelerationMult", 10.0f);
}   // namespace f4m_1429ef790

// @f4 0x1429ef800
namespace f4m_1429ef800 {
// src: PC_PDB_2019 0x1429ef800: fCombatApproachTargetSlowdownDistance. One definition, two functions: its dynamic initializer 0x1429ef800 and its atexit
// destructor 0x142b7ced0.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDistance("fCombatApproachTargetSlowdownDistance", 96.0f);
}   // namespace f4m_1429ef800

// @f4 0x1429ef870
namespace f4m_1429ef870 {
// src: PC_PDB_2019 0x1429ef870: fCombatApproachTargetSlowdownUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef870 and its atexit
// destructor 0x142b7cf10.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownUpdateTime("fCombatApproachTargetSlowdownUpdateTime", 0.05f);
}   // namespace f4m_1429ef870

// @f4 0x1429ef8e0
namespace f4m_1429ef8e0 {
// src: PC_PDB_2019 0x1429ef8e0: fCombatApproachTargetSlowdownVelocityAngle. One definition, two functions: its dynamic initializer 0x1429ef8e0 and its atexit
// destructor 0x142b7cf50.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownVelocityAngle("fCombatApproachTargetSlowdownVelocityAngle", 45.0f);
}   // namespace f4m_1429ef8e0

// @f4 0x1429ef950
namespace f4m_1429ef950 {
// src: PC_PDB_2019 0x1429ef950: fCombatApproachTargetSprintBufferDistance. One definition, two functions: its dynamic initializer 0x1429ef950 and its atexit
// destructor 0x142b7cf90.
SettingT<GameSettingCollection> fCombatApproachTargetSprintBufferDistance("fCombatApproachTargetSprintBufferDistance", 128.0f);
}   // namespace f4m_1429ef950

// @f4 0x1429ef9c0
namespace f4m_1429ef9c0 {
// src: PC_PDB_2019 0x1429ef9c0: fCombatApproachTargetSprintStopMovingRange. One definition, two functions: its dynamic initializer 0x1429ef9c0 and its atexit
// destructor 0x142b7cfd0.
SettingT<GameSettingCollection> fCombatApproachTargetSprintStopMovingRange("fCombatApproachTargetSprintStopMovingRange", 0.0f);
}   // namespace f4m_1429ef9c0

// @f4 0x1429efa30
namespace f4m_1429efa30 {
// src: PC_PDB_2019 0x1429efa30: fCombatApproachTargetSprintStopRange. One definition, two functions: its dynamic initializer 0x1429efa30 and its atexit
// destructor 0x142b7d010.
SettingT<GameSettingCollection> fCombatApproachTargetSprintStopRange("fCombatApproachTargetSprintStopRange", 768.0f);
}   // namespace f4m_1429efa30

// @f4 0x1429efaa0
namespace f4m_1429efaa0 {
// src: PC_PDB_2019 0x1429efaa0: fCombatApproachTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429efaa0 and its atexit
// destructor 0x142b7d050.
SettingT<GameSettingCollection> fCombatApproachTargetUpdateTime("fCombatApproachTargetUpdateTime", 0.25f);
}   // namespace f4m_1429efaa0

// @f4 0x1429efb10
namespace f4m_1429efb10 {
// src: PC_PDB_2019 0x1429efb10: fCombatAreaHoldPositionAttackRangeBufferDistance. One definition, two functions: its dynamic initializer 0x1429efb10 and its atexit
// destructor 0x142b7d090.
SettingT<GameSettingCollection> fCombatAreaHoldPositionAttackRangeBufferDistance("fCombatAreaHoldPositionAttackRangeBufferDistance", 128.0f);
}   // namespace f4m_1429efb10

// @f4 0x1429efb80
namespace f4m_1429efb80 {
// src: PC_PDB_2019 0x1429efb80: fCombatAreaHoldPositionMinimumHeight. One definition, two functions: its dynamic initializer 0x1429efb80 and its atexit
// destructor 0x142b7d0d0.
SettingT<GameSettingCollection> fCombatAreaHoldPositionMinimumHeight("fCombatAreaHoldPositionMinimumHeight", 128.0f);
}   // namespace f4m_1429efb80

// @f4 0x1429efbf0
namespace f4m_1429efbf0 {
// src: PC_PDB_2019 0x1429efbf0: fCombatAreaHoldPositionMinimumRadius. One definition, two functions: its dynamic initializer 0x1429efbf0 and its atexit
// destructor 0x142b7d110.
SettingT<GameSettingCollection> fCombatAreaHoldPositionMinimumRadius("fCombatAreaHoldPositionMinimumRadius", 256.0f);
}   // namespace f4m_1429efbf0

// @f4 0x1429efc60
namespace f4m_1429efc60 {
// src: PC_PDB_2019 0x1429efc60: fCombatAreaHoldPositionUpdateTime. One definition, two functions: its dynamic initializer 0x1429efc60 and its atexit
// destructor 0x142b7d150.
SettingT<GameSettingCollection> fCombatAreaHoldPositionUpdateTime("fCombatAreaHoldPositionUpdateTime", 0.5f);
}   // namespace f4m_1429efc60

// @f4 0x1429efcd0
namespace f4m_1429efcd0 {
// src: PC_PDB_2019 0x1429efcd0: fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax. One definition, two functions: its dynamic initializer 0x1429efcd0 and its atexit
// destructor 0x142b7d190.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax("fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax", 30.0f);
}   // namespace f4m_1429efcd0

// @f4 0x1429efd40
namespace f4m_1429efd40 {
// src: PC_PDB_2019 0x1429efd40: fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin. One definition, two functions: its dynamic initializer 0x1429efd40 and its atexit
// destructor 0x142b7d1d0.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin("fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin", 5.0f);
}   // namespace f4m_1429efd40

// @f4 0x1429efdb0
namespace f4m_1429efdb0 {
// src: PC_PDB_2019 0x1429efdb0: fCombatAreaHoldPreferredPositionInvalidateBufferTime. One definition, two functions: its dynamic initializer 0x1429efdb0 and its atexit
// destructor 0x142b7d210.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateBufferTime("fCombatAreaHoldPreferredPositionInvalidateBufferTime", 3.0f);
}   // namespace f4m_1429efdb0

// @f4 0x1429efe20
namespace f4m_1429efe20 {
// src: PC_PDB_2019 0x1429efe20: fCombatAreaHoldPreferredPositionInvalidateHealthPercent. One definition, two functions: its dynamic initializer 0x1429efe20 and its atexit
// destructor 0x142b7d250.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateHealthPercent("fCombatAreaHoldPreferredPositionInvalidateHealthPercent", 0.75f);
}   // namespace f4m_1429efe20

// @f4 0x1429efe90
namespace f4m_1429efe90 {
// src: PC_PDB_2019 0x1429efe90: fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime. One definition, two functions: its dynamic initializer 0x1429efe90 and its atexit
// destructor 0x142b7d290.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime("fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime", 5.0f);
}   // namespace f4m_1429efe90

// @f4 0x1429eff00
namespace f4m_1429eff00 {
// src: PC_PDB_2019 0x1429eff00: fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold. One definition, two functions: its dynamic initializer 0x1429eff00 and its atexit
// destructor 0x142b7d2d0.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold("fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold", 15.0f);
}   // namespace f4m_1429eff00

// @f4 0x1429eff70
namespace f4m_1429eff70 {
// src: PC_PDB_2019 0x1429eff70: fCombatAreaHoldPreferredPositionInvalidateSuspectedTime. One definition, two functions: its dynamic initializer 0x1429eff70 and its atexit
// destructor 0x142b7d310.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateSuspectedTime("fCombatAreaHoldPreferredPositionInvalidateSuspectedTime", 60.0f);
}   // namespace f4m_1429eff70

// @f4 0x1429effe0
namespace f4m_1429effe0 {
// src: PC_PDB_2019 0x1429effe0: fCombatAreaHoldPreferredPositionInvalidateTime. One definition, two functions: its dynamic initializer 0x1429effe0 and its atexit
// destructor 0x142b7d350.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateTime("fCombatAreaHoldPreferredPositionInvalidateTime", 120.0f);
}   // namespace f4m_1429effe0
