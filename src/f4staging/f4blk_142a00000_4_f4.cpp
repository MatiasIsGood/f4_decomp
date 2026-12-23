// src/f4staging/f4blk_142a00000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a04020
namespace f4m_142a04020 {
// src: PC_PDB_2019 0x142a04020: fCombatMagicReanimateMinCastTime. One definition, two functions: its dynamic initializer 0x142a04020 and its atexit
// destructor 0x142b88a50.
SettingT<GameSettingCollection> fCombatMagicReanimateMinCastTime("fCombatMagicReanimateMinCastTime", 15.0f);
}   // namespace f4m_142a04020

// @f4 0x142a04090
namespace f4m_142a04090 {
// src: PC_PDB_2019 0x142a04090: fCombatMagicReanimateRestrictTime. One definition, two functions: its dynamic initializer 0x142a04090 and its atexit
// destructor 0x142b88a90.
SettingT<GameSettingCollection> fCombatMagicReanimateRestrictTime("fCombatMagicReanimateRestrictTime", 30.0f);
}   // namespace f4m_142a04090

// @f4 0x142a04100
namespace f4m_142a04100 {
// src: PC_PDB_2019 0x142a04100: fCombatMagicStaggerDistance. One definition, two functions: its dynamic initializer 0x142a04100 and its atexit
// destructor 0x142b88ad0.
SettingT<GameSettingCollection> fCombatMagicStaggerDistance("fCombatMagicStaggerDistance", 256.0f);
}   // namespace f4m_142a04100

// @f4 0x142a04170
namespace f4m_142a04170 {
// src: PC_PDB_2019 0x142a04170: fCombatMagicStaggerRestrictTimeMax. One definition, two functions: its dynamic initializer 0x142a04170 and its atexit
// destructor 0x142b88b10.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMax("fCombatMagicStaggerRestrictTimeMax", 15.0f);
}   // namespace f4m_142a04170

// @f4 0x142a041e0
namespace f4m_142a041e0 {
// src: PC_PDB_2019 0x142a041e0: fCombatMagicStaggerRestrictTimeMin. One definition, two functions: its dynamic initializer 0x142a041e0 and its atexit
// destructor 0x142b88b50.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMin("fCombatMagicStaggerRestrictTimeMin", 7.5f);
}   // namespace f4m_142a041e0

// @f4 0x142a04250
namespace f4m_142a04250 {
// src: PC_PDB_2019 0x142a04250: fCombatMagicSummonMinCastTime. One definition, two functions: its dynamic initializer 0x142a04250 and its atexit
// destructor 0x142b88b90.
SettingT<GameSettingCollection> fCombatMagicSummonMinCastTime("fCombatMagicSummonMinCastTime", 15.0f);
}   // namespace f4m_142a04250

// @f4 0x142a042c0
namespace f4m_142a042c0 {
// src: PC_PDB_2019 0x142a042c0: fCombatMagicSummonRestrictTime. One definition, two functions: its dynamic initializer 0x142a042c0 and its atexit
// destructor 0x142b88bd0.
SettingT<GameSettingCollection> fCombatMagicSummonRestrictTime("fCombatMagicSummonRestrictTime", 30.0f);
}   // namespace f4m_142a042c0

// @f4 0x142a04330
namespace f4m_142a04330 {
// src: PC_PDB_2019 0x142a04330: fCombatMagicTacticalDuration. One definition, two functions: its dynamic initializer 0x142a04330 and its atexit
// destructor 0x142b88c10.
SettingT<GameSettingCollection> fCombatMagicTacticalDuration("fCombatMagicTacticalDuration", 30.0f);
}   // namespace f4m_142a04330

// @f4 0x142a043a0
namespace f4m_142a043a0 {
// src: PC_PDB_2019 0x142a043a0: fCombatMagicTargetEffectMinCastTime. One definition, two functions: its dynamic initializer 0x142a043a0 and its atexit
// destructor 0x142b88c50.
SettingT<GameSettingCollection> fCombatMagicTargetEffectMinCastTime("fCombatMagicTargetEffectMinCastTime", 10.0f);
}   // namespace f4m_142a043a0

// @f4 0x142a044f0
namespace f4m_142a044f0 {
// src: PC_PDB_2019 0x142a044f0: fCombatMagicWardAttackReachMult. One definition, two functions: its dynamic initializer 0x142a044f0 and its atexit
// destructor 0x142b88d10.
SettingT<GameSettingCollection> fCombatMagicWardAttackReachMult("fCombatMagicWardAttackReachMult", 1.5f);
}   // namespace f4m_142a044f0

// @f4 0x142a04560
namespace f4m_142a04560 {
// src: PC_PDB_2019 0x142a04560: fCombatMagicWardCooldownTime. One definition, two functions: its dynamic initializer 0x142a04560 and its atexit
// destructor 0x142b88d50.
SettingT<GameSettingCollection> fCombatMagicWardCooldownTime("fCombatMagicWardCooldownTime", 1.0f);
}   // namespace f4m_142a04560

// @f4 0x142a045d0
namespace f4m_142a045d0 {
// src: PC_PDB_2019 0x142a045d0: fCombatMagicWardMagickaCastLimit. One definition, two functions: its dynamic initializer 0x142a045d0 and its atexit
// destructor 0x142b88d90.
SettingT<GameSettingCollection> fCombatMagicWardMagickaCastLimit("fCombatMagicWardMagickaCastLimit", 0.25f);
}   // namespace f4m_142a045d0

// @f4 0x142a04640
namespace f4m_142a04640 {
// src: PC_PDB_2019 0x142a04640: fCombatMagicWardMagickaEquipLimit. One definition, two functions: its dynamic initializer 0x142a04640 and its atexit
// destructor 0x142b88dd0.
SettingT<GameSettingCollection> fCombatMagicWardMagickaEquipLimit("fCombatMagicWardMagickaEquipLimit", 0.5f);
}   // namespace f4m_142a04640

// @f4 0x142a046b0
namespace f4m_142a046b0 {
// src: PC_PDB_2019 0x142a046b0: fCombatMagicWardMinCastTime. One definition, two functions: its dynamic initializer 0x142a046b0 and its atexit
// destructor 0x142b88e10.
SettingT<GameSettingCollection> fCombatMagicWardMinCastTime("fCombatMagicWardMinCastTime", 1.5f);
}   // namespace f4m_142a046b0

// @f4 0x142a04720
namespace f4m_142a04720 {
// src: PC_PDB_2019 0x142a04720: fCombatMaintainOptimalRangeCheckPathTime. One definition, two functions: its dynamic initializer 0x142a04720 and its atexit
// destructor 0x142b88e50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeCheckPathTime("fCombatMaintainOptimalRangeCheckPathTime", 0.5f);
}   // namespace f4m_142a04720

// @f4 0x142a04790
namespace f4m_142a04790 {
// src: PC_PDB_2019 0x142a04790: fCombatMaintainOptimalRangeDelayTime. One definition, two functions: its dynamic initializer 0x142a04790 and its atexit
// destructor 0x142b88e90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDelayTime("fCombatMaintainOptimalRangeDelayTime", 3.0f);
}   // namespace f4m_142a04790

// @f4 0x142a04800
namespace f4m_142a04800 {
// src: PC_PDB_2019 0x142a04800: fCombatMaintainOptimalRangeDistanceMin. One definition, two functions: its dynamic initializer 0x142a04800 and its atexit
// destructor 0x142b88ed0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDistanceMin("fCombatMaintainOptimalRangeDistanceMin", 64.0f);
}   // namespace f4m_142a04800

// @f4 0x142a04870
namespace f4m_142a04870 {
// src: PC_PDB_2019 0x142a04870: fCombatMaintainOptimalRangeFullSpeedRadius. One definition, two functions: its dynamic initializer 0x142a04870 and its atexit
// destructor 0x142b88f10.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeFullSpeedRadius("fCombatMaintainOptimalRangeFullSpeedRadius", 1536.0f);
}   // namespace f4m_142a04870

// @f4 0x142a048e0
namespace f4m_142a048e0 {
// src: PC_PDB_2019 0x142a048e0: fCombatMaintainOptimalRangeLateralAimAngleMax. One definition, two functions: its dynamic initializer 0x142a048e0 and its atexit
// destructor 0x142b88f50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMax("fCombatMaintainOptimalRangeLateralAimAngleMax", 12.0f);
}   // namespace f4m_142a048e0

// @f4 0x142a04950
namespace f4m_142a04950 {
// src: PC_PDB_2019 0x142a04950: fCombatMaintainOptimalRangeLateralAimAngleMin. One definition, two functions: its dynamic initializer 0x142a04950 and its atexit
// destructor 0x142b88f90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMin("fCombatMaintainOptimalRangeLateralAimAngleMin", 4.0f);
}   // namespace f4m_142a04950

// @f4 0x142a049c0
namespace f4m_142a049c0 {
// src: PC_PDB_2019 0x142a049c0: fCombatMaintainOptimalRangeLateralHeadingAngle. One definition, two functions: its dynamic initializer 0x142a049c0 and its atexit
// destructor 0x142b88fd0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralHeadingAngle("fCombatMaintainOptimalRangeLateralHeadingAngle", 1.0f);
}   // namespace f4m_142a049c0

// @f4 0x142a04a30
namespace f4m_142a04a30 {
// src: PC_PDB_2019 0x142a04a30: fCombatMaintainOptimalRangeLateralRotateMult. One definition, two functions: its dynamic initializer 0x142a04a30 and its atexit
// destructor 0x142b89010.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralRotateMult("fCombatMaintainOptimalRangeLateralRotateMult", 2.0f);
}   // namespace f4m_142a04a30

// @f4 0x142a04aa0
namespace f4m_142a04aa0 {
// src: PC_PDB_2019 0x142a04aa0: fCombatMaintainOptimalRangeLocationWidthMult. One definition, two functions: its dynamic initializer 0x142a04aa0 and its atexit
// destructor 0x142b89050.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLocationWidthMult("fCombatMaintainOptimalRangeLocationWidthMult", 2.0f);
}   // namespace f4m_142a04aa0

// @f4 0x142a04b10
namespace f4m_142a04b10 {
// src: PC_PDB_2019 0x142a04b10: fCombatMaintainOptimalRangeMaxBackwardAngle. One definition, two functions: its dynamic initializer 0x142a04b10 and its atexit
// destructor 0x142b89090.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxBackwardAngle("fCombatMaintainOptimalRangeMaxBackwardAngle", 60.0f);
}   // namespace f4m_142a04b10

// @f4 0x142a04b80
namespace f4m_142a04b80 {
// src: PC_PDB_2019 0x142a04b80: fCombatMaintainOptimalRangeMaxForwardAngle. One definition, two functions: its dynamic initializer 0x142a04b80 and its atexit
// destructor 0x142b890d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxForwardAngle("fCombatMaintainOptimalRangeMaxForwardAngle", 30.0f);
}   // namespace f4m_142a04b80

// @f4 0x142a04bf0
namespace f4m_142a04bf0 {
// src: PC_PDB_2019 0x142a04bf0: fCombatMaintainOptimalRangeMinBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04bf0 and its atexit
// destructor 0x142b89110.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinBackwardDistance("fCombatMaintainOptimalRangeMinBackwardDistance", 64.0f);
}   // namespace f4m_142a04bf0

// @f4 0x142a04c60
namespace f4m_142a04c60 {
// src: PC_PDB_2019 0x142a04c60: fCombatMaintainOptimalRangeMinForwardDistance. One definition, two functions: its dynamic initializer 0x142a04c60 and its atexit
// destructor 0x142b89150.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinForwardDistance("fCombatMaintainOptimalRangeMinForwardDistance", 512.0f);
}   // namespace f4m_142a04c60

// @f4 0x142a04cd0
namespace f4m_142a04cd0 {
// src: PC_PDB_2019 0x142a04cd0: fCombatMaintainOptimalRangeOffsetAngle. One definition, two functions: its dynamic initializer 0x142a04cd0 and its atexit
// destructor 0x142b89190.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetAngle("fCombatMaintainOptimalRangeOffsetAngle", 8.0f);
}   // namespace f4m_142a04cd0

// @f4 0x142a04d40
namespace f4m_142a04d40 {
// src: PC_PDB_2019 0x142a04d40: fCombatMaintainOptimalRangeOffsetMaxRotateMult. One definition, two functions: its dynamic initializer 0x142a04d40 and its atexit
// destructor 0x142b891d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetMaxRotateMult("fCombatMaintainOptimalRangeOffsetMaxRotateMult", 0.5f);
}   // namespace f4m_142a04d40

// @f4 0x142a04db0
namespace f4m_142a04db0 {
// src: PC_PDB_2019 0x142a04db0: fCombatMaintainOptimalRangeRepathBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04db0 and its atexit
// destructor 0x142b89210.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathBackwardDistance("fCombatMaintainOptimalRangeRepathBackwardDistance", 256.0f);
}   // namespace f4m_142a04db0

// @f4 0x142a04e20
namespace f4m_142a04e20 {
// src: PC_PDB_2019 0x142a04e20: fCombatMaintainOptimalRangeRepathForwardDistance. One definition, two functions: its dynamic initializer 0x142a04e20 and its atexit
// destructor 0x142b89250.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathForwardDistance("fCombatMaintainOptimalRangeRepathForwardDistance", 128.0f);
}   // namespace f4m_142a04e20

// @f4 0x142a04e90
namespace f4m_142a04e90 {
// src: PC_PDB_2019 0x142a04e90: fCombatMaintainOptimalRangeRepathMinDistance. One definition, two functions: its dynamic initializer 0x142a04e90 and its atexit
// destructor 0x142b89290.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathMinDistance("fCombatMaintainOptimalRangeRepathMinDistance", 192.0f);
}   // namespace f4m_142a04e90

// @f4 0x142a04f00
namespace f4m_142a04f00 {
// src: PC_PDB_2019 0x142a04f00: fCombatMaintainOptimalRangeRepathTime. One definition, two functions: its dynamic initializer 0x142a04f00 and its atexit
// destructor 0x142b892d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathTime("fCombatMaintainOptimalRangeRepathTime", 2.5f);
}   // namespace f4m_142a04f00

// @f4 0x142a04f70
namespace f4m_142a04f70 {
// src: PC_PDB_2019 0x142a04f70: fCombatMaintainOptimalRangeStopMultBackward. One definition, two functions: its dynamic initializer 0x142a04f70 and its atexit
// destructor 0x142b89310.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultBackward("fCombatMaintainOptimalRangeStopMultBackward", 0.25f);
}   // namespace f4m_142a04f70

// @f4 0x142a04fe0
namespace f4m_142a04fe0 {
// src: PC_PDB_2019 0x142a04fe0: fCombatMaintainOptimalRangeStopMultForward. One definition, two functions: its dynamic initializer 0x142a04fe0 and its atexit
// destructor 0x142b89350.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultForward("fCombatMaintainOptimalRangeStopMultForward", 0.75f);
}   // namespace f4m_142a04fe0
