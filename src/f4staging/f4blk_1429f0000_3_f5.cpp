// src/f4staging/f4blk_1429f0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f3000
namespace f4m_1429f3000 {
// src: PC_PDB_2019 0x1429f3000: fCombatChargingDistanceMax. One definition, two functions: its dynamic initializer 0x1429f3000 and its atexit
// destructor 0x142b7eed0.
SettingT<GameSettingCollection> fCombatChargingDistanceMax("fCombatChargingDistanceMax", 1024.0f);
}   // namespace f4m_1429f3000

// @f4 0x1429f3070
namespace f4m_1429f3070 {
// src: PC_PDB_2019 0x1429f3070: fCombatChargingDistanceMin. One definition, two functions: its dynamic initializer 0x1429f3070 and its atexit
// destructor 0x142b7ef10.
SettingT<GameSettingCollection> fCombatChargingDistanceMin("fCombatChargingDistanceMin", 256.0f);
}   // namespace f4m_1429f3070

// @f4 0x1429f30e0
namespace f4m_1429f30e0 {
// src: PC_PDB_2019 0x1429f30e0: fCombatChargingFlipThrowCheckRadius. One definition, two functions: its dynamic initializer 0x1429f30e0 and its atexit
// destructor 0x142b7ef50.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckRadius("fCombatChargingFlipThrowCheckRadius", 5000.0f);
}   // namespace f4m_1429f30e0

// @f4 0x1429f3150
namespace f4m_1429f3150 {
// src: PC_PDB_2019 0x1429f3150: fCombatChargingFlipThrowCheckTime. One definition, two functions: its dynamic initializer 0x1429f3150 and its atexit
// destructor 0x142b7ef90.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckTime("fCombatChargingFlipThrowCheckTime", 0.5f);
}   // namespace f4m_1429f3150

// @f4 0x1429f31c0
namespace f4m_1429f31c0 {
// src: PC_PDB_2019 0x1429f31c0: fCombatChargingFlipThrowCheckVeryNearRadius. One definition, two functions: its dynamic initializer 0x1429f31c0 and its atexit
// destructor 0x142b7efd0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckVeryNearRadius("fCombatChargingFlipThrowCheckVeryNearRadius", 700.0f);
}   // namespace f4m_1429f31c0

// @f4 0x1429f3230
namespace f4m_1429f3230 {
// src: PC_PDB_2019 0x1429f3230: fCombatChargingFlipThrowDamageToThrownRef. One definition, two functions: its dynamic initializer 0x1429f3230 and its atexit
// destructor 0x142b7f010.
SettingT<GameSettingCollection> fCombatChargingFlipThrowDamageToThrownRef("fCombatChargingFlipThrowDamageToThrownRef", 1.0f);
}   // namespace f4m_1429f3230

// @f4 0x1429f32a0
namespace f4m_1429f32a0 {
// src: PC_PDB_2019 0x1429f32a0: fCombatChargingFlipThrowMaxDegrees. One definition, two functions: its dynamic initializer 0x1429f32a0 and its atexit
// destructor 0x142b7f050.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMaxDegrees("fCombatChargingFlipThrowMaxAngle", 90.0f);
}   // namespace f4m_1429f32a0

// @f4 0x1429f3310
namespace f4m_1429f3310 {
// src: PC_PDB_2019 0x1429f3310: fCombatChargingFlipThrowMinUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3310 and its atexit
// destructor 0x142b7f090.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMinUpSpeed("fCombatChargingFlipThrowMinUpSpeed", 100.0f);
}   // namespace f4m_1429f3310

// @f4 0x1429f3460
namespace f4m_1429f3460 {
// src: PC_PDB_2019 0x1429f3460: fCombatChargingFlipThrowQuickRechargeTime. One definition, two functions: its dynamic initializer 0x1429f3460 and its atexit
// destructor 0x142b7f150.
SettingT<GameSettingCollection> fCombatChargingFlipThrowQuickRechargeTime("fCombatChargingFlipThrowQuickRechargeTime", 0.5f);
}   // namespace f4m_1429f3460

// @f4 0x1429f34d0
namespace f4m_1429f34d0 {
// src: PC_PDB_2019 0x1429f34d0: fCombatChargingFlipThrowRadiusPadding. One definition, two functions: its dynamic initializer 0x1429f34d0 and its atexit
// destructor 0x142b7f190.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRadiusPadding("fCombatChargingFlipThrowRadiusPadding", 75.0f);
}   // namespace f4m_1429f34d0

// @f4 0x1429f3540
namespace f4m_1429f3540 {
// src: PC_PDB_2019 0x1429f3540: fCombatChargingFlipThrowRechargeMaxTime. One definition, two functions: its dynamic initializer 0x1429f3540 and its atexit
// destructor 0x142b7f1d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMaxTime("fCombatChargingFlipThrowRechargeMaxTime", 60.0f);
}   // namespace f4m_1429f3540

// @f4 0x1429f35b0
namespace f4m_1429f35b0 {
// src: PC_PDB_2019 0x1429f35b0: fCombatChargingFlipThrowRechargeMinTime. One definition, two functions: its dynamic initializer 0x1429f35b0 and its atexit
// destructor 0x142b7f210.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMinTime("fCombatChargingFlipThrowRechargeMinTime", 30.0f);
}   // namespace f4m_1429f35b0

// @f4 0x1429f3690
namespace f4m_1429f3690 {
// src: PC_PDB_2019 0x1429f3690: fCombatChargingFlipThrowSpeed. One definition, two functions: its dynamic initializer 0x1429f3690 and its atexit
// destructor 0x142b7f290.
SettingT<GameSettingCollection> fCombatChargingFlipThrowSpeed("fCombatChargingFlipThrowSpeed", 750.0f);
}   // namespace f4m_1429f3690

// @f4 0x1429f3700
namespace f4m_1429f3700 {
// src: PC_PDB_2019 0x1429f3700: fCombatChargingGoCloseIfNotHittingDistance. One definition, two functions: its dynamic initializer 0x1429f3700 and its atexit
// destructor 0x142b7f2d0.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingDistance("fCombatChargingGoCloseIfNotHittingDistance", 400.0f);
}   // namespace f4m_1429f3700

// @f4 0x1429f3930
namespace f4m_1429f3930 {
// src: PC_PDB_2019 0x1429f3930: fCombatChargingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429f3930 and its atexit
// destructor 0x142b7f410.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMinDistance("fCombatChargingGoalAngleFarMinDistance", 384.0f);
}   // namespace f4m_1429f3930

// @f4 0x1429f39a0
namespace f4m_1429f39a0 {
// src: PC_PDB_2019 0x1429f39a0: fCombatChargingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429f39a0 and its atexit
// destructor 0x142b7f450.
SettingT<GameSettingCollection> fCombatChargingGoalAngleNear("fCombatChargingGoalAngleNear", 180.0f);
}   // namespace f4m_1429f39a0

// @f4 0x1429f3a10
namespace f4m_1429f3a10 {
// src: PC_PDB_2019 0x1429f3a10: fCombatChargingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429f3a10 and its atexit
// destructor 0x142b7f490.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMax("fCombatChargingGoalCheckDistanceMax", 512.0f);
}   // namespace f4m_1429f3a10

// @f4 0x1429f3a80
namespace f4m_1429f3a80 {
// src: PC_PDB_2019 0x1429f3a80: fCombatChargingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429f3a80 and its atexit
// destructor 0x142b7f4d0.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMin("fCombatChargingGoalCheckDistanceMin", 256.0f);
}   // namespace f4m_1429f3a80

// @f4 0x1429f3b60
namespace f4m_1429f3b60 {
// src: PC_PDB_2019 0x1429f3b60: fCombatChargingHealthLow. One definition, two functions: its dynamic initializer 0x1429f3b60 and its atexit
// destructor 0x142b7f550.
SettingT<GameSettingCollection> fCombatChargingHealthLow("fCombatChargingHealthLow", 0.5f);
}   // namespace f4m_1429f3b60

// @f4 0x1429f3c40
namespace f4m_1429f3c40 {
// src: PC_PDB_2019 0x1429f3c40: fCombatChargingMaxTurnAngle. One definition, two functions: its dynamic initializer 0x1429f3c40 and its atexit
// destructor 0x142b7f5d0.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngle("fCombatChargingMaxTurnAngle", 45.0f);
}   // namespace f4m_1429f3c40

// @f4 0x1429f3cb0
namespace f4m_1429f3cb0 {
// src: PC_PDB_2019 0x1429f3cb0: fCombatChargingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429f3cb0 and its atexit
// destructor 0x142b7f610.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngleGoal("fCombatChargingMaxTurnAngleGoal", 75.0f);
}   // namespace f4m_1429f3cb0

// @f4 0x1429f3d20
namespace f4m_1429f3d20 {
// src: PC_PDB_2019 0x1429f3d20: fCombatChargingNearDistance. One definition, two functions: its dynamic initializer 0x1429f3d20 and its atexit
// destructor 0x142b7f650.
SettingT<GameSettingCollection> fCombatChargingNearDistance("fCombatChargingNearDistance", 384.0f);
}   // namespace f4m_1429f3d20

// @f4 0x1429f3e00
namespace f4m_1429f3e00 {
// src: PC_PDB_2019 0x1429f3e00: fCombatChargingRelentDistancePadding. One definition, two functions: its dynamic initializer 0x1429f3e00 and its atexit
// destructor 0x142b7f6d0.
SettingT<GameSettingCollection> fCombatChargingRelentDistancePadding("fCombatChargingRelentDistancePadding", 50.0f);
}   // namespace f4m_1429f3e00

// @f4 0x1429f3e70
namespace f4m_1429f3e70 {
// src: PC_PDB_2019 0x1429f3e70: fCombatChargingRelentTime. One definition, two functions: its dynamic initializer 0x1429f3e70 and its atexit
// destructor 0x142b7f710.
SettingT<GameSettingCollection> fCombatChargingRelentTime("fCombatChargingRelentTime", 5.0f);
}   // namespace f4m_1429f3e70

// @f4 0x1429f3ee0
namespace f4m_1429f3ee0 {
// src: PC_PDB_2019 0x1429f3ee0: fCombatChargingResolveContactMaxXYErrorPerSecond. One definition, two functions: its dynamic initializer 0x1429f3ee0 and its atexit
// destructor 0x142b7f750.
SettingT<GameSettingCollection> fCombatChargingResolveContactMaxXYErrorPerSecond("fCombatChargingResolveContactMaxXYErrorPerSecond", 25.0f);
}   // namespace f4m_1429f3ee0

// @f4 0x1429f3f50
namespace f4m_1429f3f50 {
// src: PC_PDB_2019 0x1429f3f50: fCombatChargingResolveContactMinSampleTime. One definition, two functions: its dynamic initializer 0x1429f3f50 and its atexit
// destructor 0x142b7f790.
SettingT<GameSettingCollection> fCombatChargingResolveContactMinSampleTime("fCombatChargingResolveContactMinSampleTime", 0.25f);
}   // namespace f4m_1429f3f50

// @f4 0x1429f3fc0
namespace f4m_1429f3fc0 {
// src: PC_PDB_2019 0x1429f3fc0: fCombatChargingRotateAngle. One definition, two functions: its dynamic initializer 0x1429f3fc0 and its atexit
// destructor 0x142b7f7d0.
SettingT<GameSettingCollection> fCombatChargingRotateAngle("fCombatChargingRotateAngle", 135.0f);
}   // namespace f4m_1429f3fc0
