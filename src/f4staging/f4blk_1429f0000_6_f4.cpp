// src/f4staging/f4blk_1429f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f6020
namespace f4m_1429f6020 {
// src: PC_PDB_2019 0x1429f6020: fCombatCoverAttackMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6020 and its atexit
// destructor 0x142b80a50.
SettingT<GameSettingCollection> fCombatCoverAttackMaxWaitTime("fCombatCoverAttackMaxWaitTime", 4.0f);
}   // namespace f4m_1429f6020

// @f4 0x1429f6090
namespace f4m_1429f6090 {
// src: PC_PDB_2019 0x1429f6090: fCombatCoverAttackOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f6090 and its atexit
// destructor 0x142b80a90.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetDistance("fCombatCoverAttackOffsetDistance", 16.0f);
}   // namespace f4m_1429f6090

// @f4 0x1429f6100
namespace f4m_1429f6100 {
// src: PC_PDB_2019 0x1429f6100: fCombatCoverAttackOffsetInnerAngle. One definition, two functions: its dynamic initializer 0x1429f6100 and its atexit
// destructor 0x142b80ad0.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetInnerAngle("fCombatCoverAttackOffsetInnerAngle", 30.0f);
}   // namespace f4m_1429f6100

// @f4 0x1429f6170
namespace f4m_1429f6170 {
// src: PC_PDB_2019 0x1429f6170: fCombatCoverAttackOffsetOuterAngle. One definition, two functions: its dynamic initializer 0x1429f6170 and its atexit
// destructor 0x142b80b10.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetOuterAngle("fCombatCoverAttackOffsetOuterAngle", 45.0f);
}   // namespace f4m_1429f6170

// @f4 0x1429f6250
namespace f4m_1429f6250 {
// src: PC_PDB_2019 0x1429f6250: fCombatCoverAttackStopBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6250 and its atexit
// destructor 0x142b80b90.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMax("fCombatCoverAttackStopBlindFireChanceMax", 0.75f);
}   // namespace f4m_1429f6250

// @f4 0x1429f62c0
namespace f4m_1429f62c0 {
// src: PC_PDB_2019 0x1429f62c0: fCombatCoverAttackStopBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f62c0 and its atexit
// destructor 0x142b80bd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMin("fCombatCoverAttackStopBlindFireChanceMin", 0.25f);
}   // namespace f4m_1429f62c0

// @f4 0x1429f6330
namespace f4m_1429f6330 {
// src: PC_PDB_2019 0x1429f6330: fCombatCoverAttackStopBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6330 and its atexit
// destructor 0x142b80c10.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMax("fCombatCoverAttackStopBlindFireTimeMax", 5.0f);
}   // namespace f4m_1429f6330

// @f4 0x1429f63a0
namespace f4m_1429f63a0 {
// src: PC_PDB_2019 0x1429f63a0: fCombatCoverAttackStopBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f63a0 and its atexit
// destructor 0x142b80c50.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMin("fCombatCoverAttackStopBlindFireTimeMin", 2.5f);
}   // namespace f4m_1429f63a0

// @f4 0x1429f6410
namespace f4m_1429f6410 {
// src: PC_PDB_2019 0x1429f6410: fCombatCoverAttackStopChanceMax. One definition, two functions: its dynamic initializer 0x1429f6410 and its atexit
// destructor 0x142b80c90.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMax("fCombatCoverAttackStopChanceMax", 0.75f);
}   // namespace f4m_1429f6410

// @f4 0x1429f6480
namespace f4m_1429f6480 {
// src: PC_PDB_2019 0x1429f6480: fCombatCoverAttackStopChanceMin. One definition, two functions: its dynamic initializer 0x1429f6480 and its atexit
// destructor 0x142b80cd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMin("fCombatCoverAttackStopChanceMin", 0.25f);
}   // namespace f4m_1429f6480

// @f4 0x1429f64f0
namespace f4m_1429f64f0 {
// src: PC_PDB_2019 0x1429f64f0: fCombatCoverAttackStopHealthPercentageMax. One definition, two functions: its dynamic initializer 0x1429f64f0 and its atexit
// destructor 0x142b80d10.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMax("fCombatCoverAttackStopHealthPercentageMax", 0.25f);
}   // namespace f4m_1429f64f0

// @f4 0x1429f6560
namespace f4m_1429f6560 {
// src: PC_PDB_2019 0x1429f6560: fCombatCoverAttackStopHealthPercentageMin. One definition, two functions: its dynamic initializer 0x1429f6560 and its atexit
// destructor 0x142b80d50.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMin("fCombatCoverAttackStopHealthPercentageMin", 0.05f);
}   // namespace f4m_1429f6560

// @f4 0x1429f65d0
namespace f4m_1429f65d0 {
// src: PC_PDB_2019 0x1429f65d0: fCombatCoverAttackStopTargetMinDistance. One definition, two functions: its dynamic initializer 0x1429f65d0 and its atexit
// destructor 0x142b80d90.
SettingT<GameSettingCollection> fCombatCoverAttackStopTargetMinDistance("fCombatCoverAttackStopTargetMinDistance", 384.0f);
}   // namespace f4m_1429f65d0

// @f4 0x1429f6640
namespace f4m_1429f6640 {
// src: PC_PDB_2019 0x1429f6640: fCombatCoverAttackStopWaitTimePercent. One definition, two functions: its dynamic initializer 0x1429f6640 and its atexit
// destructor 0x142b80dd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopWaitTimePercent("fCombatCoverAttackStopWaitTimePercent", 0.5f);
}   // namespace f4m_1429f6640

// @f4 0x1429f66b0
namespace f4m_1429f66b0 {
// src: PC_PDB_2019 0x1429f66b0: fCombatCoverAttackTimeMax. One definition, two functions: its dynamic initializer 0x1429f66b0 and its atexit
// destructor 0x142b80e10.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMax("fCombatCoverAttackTimeMax", 8.0f);
}   // namespace f4m_1429f66b0

// @f4 0x1429f6720
namespace f4m_1429f6720 {
// src: PC_PDB_2019 0x1429f6720: fCombatCoverAttackTimeMid. One definition, two functions: its dynamic initializer 0x1429f6720 and its atexit
// destructor 0x142b80e50.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMid("fCombatCoverAttackTimeMid", 4.0f);
}   // namespace f4m_1429f6720

// @f4 0x1429f6790
namespace f4m_1429f6790 {
// src: PC_PDB_2019 0x1429f6790: fCombatCoverAttackTimeMin. One definition, two functions: its dynamic initializer 0x1429f6790 and its atexit
// destructor 0x142b80e90.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMin("fCombatCoverAttackTimeMin", 2.0f);
}   // namespace f4m_1429f6790

// @f4 0x1429f6800
namespace f4m_1429f6800 {
// src: PC_PDB_2019 0x1429f6800: fCombatCoverAttackTimeVariance. One definition, two functions: its dynamic initializer 0x1429f6800 and its atexit
// destructor 0x142b80ed0.
SettingT<GameSettingCollection> fCombatCoverAttackTimeVariance("fCombatCoverAttackTimeVariance", 0.33f);
}   // namespace f4m_1429f6800

// @f4 0x1429f6870
namespace f4m_1429f6870 {
// src: PC_PDB_2019 0x1429f6870: fCombatCoverAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6870 and its atexit
// destructor 0x142b80f10.
SettingT<GameSettingCollection> fCombatCoverAttackUpdateTime("fCombatCoverAttackUpdateTime", 0.25f);
}   // namespace f4m_1429f6870

// @f4 0x1429f68e0
namespace f4m_1429f68e0 {
// src: PC_PDB_2019 0x1429f68e0: fCombatCoverAttackedFromCoverRecently. One definition, two functions: its dynamic initializer 0x1429f68e0 and its atexit
// destructor 0x142b80f50.
SettingT<GameSettingCollection> fCombatCoverAttackedFromCoverRecently("fCombatCoverAttackedFromCoverRecently", 0.5f);
}   // namespace f4m_1429f68e0

// @f4 0x1429f6950
namespace f4m_1429f6950 {
// src: PC_PDB_2019 0x1429f6950: fCombatCoverAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429f6950 and its atexit
// destructor 0x142b80f90.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetRadius("fCombatCoverAvoidTargetRadius", 512.0f);
}   // namespace f4m_1429f6950

// @f4 0x1429f69c0
namespace f4m_1429f69c0 {
// src: PC_PDB_2019 0x1429f69c0: fCombatCoverAvoidTargetUnknownRadius. One definition, two functions: its dynamic initializer 0x1429f69c0 and its atexit
// destructor 0x142b80fd0.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetUnknownRadius("fCombatCoverAvoidTargetUnknownRadius", 128.0f);
}   // namespace f4m_1429f69c0

// @f4 0x1429f6a30
namespace f4m_1429f6a30 {
// src: PC_PDB_2019 0x1429f6a30: fCombatCoverBlindFireChanceBonusLastAttackedTime. One definition, two functions: its dynamic initializer 0x1429f6a30 and its atexit
// destructor 0x142b81010.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusLastAttackedTime("fCombatCoverBlindFireChanceBonusLastAttackedTime", 5.0f);
}   // namespace f4m_1429f6a30

// @f4 0x1429f6aa0
namespace f4m_1429f6aa0 {
// src: PC_PDB_2019 0x1429f6aa0: fCombatCoverBlindFireChanceBonusMult. One definition, two functions: its dynamic initializer 0x1429f6aa0 and its atexit
// destructor 0x142b81050.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusMult("fCombatCoverBlindFireChanceBonus", 3.0f);
}   // namespace f4m_1429f6aa0

// @f4 0x1429f6b10
namespace f4m_1429f6b10 {
// src: PC_PDB_2019 0x1429f6b10: fCombatCoverBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6b10 and its atexit
// destructor 0x142b81090.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMax("fCombatCoverBlindFireChanceMax", 0.33f);
}   // namespace f4m_1429f6b10

// @f4 0x1429f6b80
namespace f4m_1429f6b80 {
// src: PC_PDB_2019 0x1429f6b80: fCombatCoverBlindFireChanceMid. One definition, two functions: its dynamic initializer 0x1429f6b80 and its atexit
// destructor 0x142b810d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMid("fCombatCoverBlindFireChanceMid", 0.2f);
}   // namespace f4m_1429f6b80

// @f4 0x1429f6c60
namespace f4m_1429f6c60 {
// src: PC_PDB_2019 0x1429f6c60: fCombatCoverBlindFireMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6c60 and its atexit
// destructor 0x142b81150.
SettingT<GameSettingCollection> fCombatCoverBlindFireMaxWaitTime("fCombatCoverBlindFireMaxWaitTime", 2.0f);
}   // namespace f4m_1429f6c60

// @f4 0x1429f6d40
namespace f4m_1429f6d40 {
// src: PC_PDB_2019 0x1429f6d40: fCombatCoverBlindFireSuppressUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6d40 and its atexit
// destructor 0x142b811d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireSuppressUpdateTime("fCombatCoverBlindFireSuppressUpdateTime", 0.25f);
}   // namespace f4m_1429f6d40

// @f4 0x1429f6e20
namespace f4m_1429f6e20 {
// src: PC_PDB_2019 0x1429f6e20: fCombatCoverBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6e20 and its atexit
// destructor 0x142b81250.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMax("fCombatCoverBlindFireTimeMax", 4.0f);
}   // namespace f4m_1429f6e20

// @f4 0x1429f6f00
namespace f4m_1429f6f00 {
// src: PC_PDB_2019 0x1429f6f00: fCombatCoverChangeCoverChance. One definition, two functions: its dynamic initializer 0x1429f6f00 and its atexit
// destructor 0x142b812d0.
SettingT<GameSettingCollection> fCombatCoverChangeCoverChance("fCombatCoverChangeCoverChance", 0.01f);
}   // namespace f4m_1429f6f00

// @f4 0x1429f6f70
namespace f4m_1429f6f70 {
// src: PC_PDB_2019 0x1429f6f70: fCombatCoverChangeCoverDistance. One definition, two functions: its dynamic initializer 0x1429f6f70 and its atexit
// destructor 0x142b81310.
SettingT<GameSettingCollection> fCombatCoverChangeCoverDistance("fCombatCoverChangeCoverDistance", 1024.0f);
}   // namespace f4m_1429f6f70

// @f4 0x1429f6fe0
namespace f4m_1429f6fe0 {
// src: PC_PDB_2019 0x1429f6fe0: fCombatCoverChangeCoverInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f6fe0 and its atexit
// destructor 0x142b81350.
SettingT<GameSettingCollection> fCombatCoverChangeCoverInvalidAttackFailedBonus("fCombatCoverChangeCoverInvalidAttackFailedBonus", 1.0f);
}   // namespace f4m_1429f6fe0
