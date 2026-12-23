// src/f4staging/f4blk_142a00000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a02030
namespace f4m_142a02030 {
// src: PC_PDB_2019 0x142a02030: fCombatHoverStrafeDistanceMin. One definition, two functions: its dynamic initializer 0x142a02030 and its atexit
// destructor 0x142b87810.
SettingT<GameSettingCollection> fCombatHoverStrafeDistanceMin("fCombatHoverStrafeDistanceMin", 768.0f);
}   // namespace f4m_142a02030

// @f4 0x142a02110
namespace f4m_142a02110 {
// src: PC_PDB_2019 0x142a02110: fCombatHoverStrafeTimeMax. One definition, two functions: its dynamic initializer 0x142a02110 and its atexit
// destructor 0x142b87890.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMax("fCombatHoverStrafeTimeMax", 0.0f);
}   // namespace f4m_142a02110

// @f4 0x142a02180
namespace f4m_142a02180 {
// src: PC_PDB_2019 0x142a02180: fCombatHoverStrafeTimeMin. One definition, two functions: its dynamic initializer 0x142a02180 and its atexit
// destructor 0x142b878d0.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMin("fCombatHoverStrafeTimeMin", 0.0f);
}   // namespace f4m_142a02180

// @f4 0x142a021f0
namespace f4m_142a021f0 {
// src: PC_PDB_2019 0x142a021f0: fCombatHoverTimeMax. One definition, two functions: its dynamic initializer 0x142a021f0 and its atexit
// destructor 0x142b87910.
SettingT<GameSettingCollection> fCombatHoverTimeMax("fCombatHoverTimeMax", 120.0f);
}   // namespace f4m_142a021f0

// @f4 0x142a02260
namespace f4m_142a02260 {
// src: PC_PDB_2019 0x142a02260: fCombatHoverTimeMin. One definition, two functions: its dynamic initializer 0x142a02260 and its atexit
// destructor 0x142b87950.
SettingT<GameSettingCollection> fCombatHoverTimeMin("fCombatHoverTimeMin", 10.0f);
}   // namespace f4m_142a02260

// @f4 0x142a022d0
namespace f4m_142a022d0 {
// src: PC_PDB_2019 0x142a022d0: fCombatInitialMovementDelayTime. One definition, two functions: its dynamic initializer 0x142a022d0 and its atexit
// destructor 0x142b87990.
SettingT<GameSettingCollection> fCombatInitialMovementDelayTime("fCombatInitialMovementDelayTime", 0.25f);
}   // namespace f4m_142a022d0

// @f4 0x142a02340
namespace f4m_142a02340 {
// src: PC_PDB_2019 0x142a02340: fCombatInventoryAttackRangeModifier. One definition, two functions: its dynamic initializer 0x142a02340 and its atexit
// destructor 0x142b879d0.
SettingT<GameSettingCollection> fCombatInventoryAttackRangeModifier("fmodifiedTargetAttackRange", 512.0f);
}   // namespace f4m_142a02340

// @f4 0x142a023b0
namespace f4m_142a023b0 {
// src: PC_PDB_2019 0x142a023b0: fCombatInventoryDesiredRangeScoreMultMax. One definition, two functions: its dynamic initializer 0x142a023b0 and its atexit
// destructor 0x142b87a10.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMax("fCombatInventoryDesiredRangeScoreMultMax", 10.0f);
}   // namespace f4m_142a023b0

// @f4 0x142a02420
namespace f4m_142a02420 {
// src: PC_PDB_2019 0x142a02420: fCombatInventoryDesiredRangeScoreMultMid. One definition, two functions: its dynamic initializer 0x142a02420 and its atexit
// destructor 0x142b87a50.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMid("fCombatInventoryDesiredRangeScoreMultMid", 2.0f);
}   // namespace f4m_142a02420

// @f4 0x142a02490
namespace f4m_142a02490 {
// src: PC_PDB_2019 0x142a02490: fCombatInventoryDesiredRangeScoreMultMin. One definition, two functions: its dynamic initializer 0x142a02490 and its atexit
// destructor 0x142b87a90.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMin("fCombatInventoryDesiredRangeScoreMultMin", 1.5f);
}   // namespace f4m_142a02490

// @f4 0x142a02500
namespace f4m_142a02500 {
// src: PC_PDB_2019 0x142a02500: fCombatInventoryDualWieldScorePenalty. One definition, two functions: its dynamic initializer 0x142a02500 and its atexit
// destructor 0x142b87ad0.
SettingT<GameSettingCollection> fCombatInventoryDualWieldScorePenalty("fCombatInventoryDualWieldScorePenalty", 0.01f);
}   // namespace f4m_142a02500

// @f4 0x142a02570
namespace f4m_142a02570 {
// src: PC_PDB_2019 0x142a02570: fCombatInventoryEquipmentMinScoreMult. One definition, two functions: its dynamic initializer 0x142a02570 and its atexit
// destructor 0x142b87b10.
SettingT<GameSettingCollection> fCombatInventoryEquipmentMinScoreMult("fCombatInventoryEquipmentMinScoreMult", 0.1f);
}   // namespace f4m_142a02570

// @f4 0x142a025e0
namespace f4m_142a025e0 {
// src: PC_PDB_2019 0x142a025e0: fCombatInventoryEquippedScoreBonus. One definition, two functions: its dynamic initializer 0x142a025e0 and its atexit
// destructor 0x142b87b50.
SettingT<GameSettingCollection> fCombatInventoryEquippedScoreBonus("fCombatInventoryEquippedScoreBonus", 0.1f);
}   // namespace f4m_142a025e0

// @f4 0x142a02650
namespace f4m_142a02650 {
// src: PC_PDB_2019 0x142a02650: fCombatInventoryGrenadeEquipRange. One definition, two functions: its dynamic initializer 0x142a02650 and its atexit
// destructor 0x142b87b90.
SettingT<GameSettingCollection> fCombatInventoryGrenadeEquipRange("fCombatInventoryGrenadeEquipRange", 512.0f);
}   // namespace f4m_142a02650

// @f4 0x142a026c0
namespace f4m_142a026c0 {
// src: PC_PDB_2019 0x142a026c0: fCombatInventoryMaxRangeEquippedBonus. One definition, two functions: its dynamic initializer 0x142a026c0 and its atexit
// destructor 0x142b87bd0.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeEquippedBonus("fCombatInventoryMaxRangeEquippedBonus", 384.0f);
}   // namespace f4m_142a026c0

// @f4 0x142a02730
namespace f4m_142a02730 {
// src: PC_PDB_2019 0x142a02730: fCombatInventoryMaxRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02730 and its atexit
// destructor 0x142b87c10.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeScoreMult("fCombatInventoryMaxRangeScoreMult", 0.1f);
}   // namespace f4m_142a02730

// @f4 0x142a027a0
namespace f4m_142a027a0 {
// src: PC_PDB_2019 0x142a027a0: fCombatInventoryMeleeEquipRange. One definition, two functions: its dynamic initializer 0x142a027a0 and its atexit
// destructor 0x142b87c50.
SettingT<GameSettingCollection> fCombatInventoryMeleeEquipRange("fCombatInventoryMeleeEquipRange", 256.0f);
}   // namespace f4m_142a027a0

// @f4 0x142a02810
namespace f4m_142a02810 {
// src: PC_PDB_2019 0x142a02810: fCombatInventoryMinEquipTimeBlock. One definition, two functions: its dynamic initializer 0x142a02810 and its atexit
// destructor 0x142b87c90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeBlock("fCombatInventoryMinEquipTimeBlock", 5.0f);
}   // namespace f4m_142a02810

// @f4 0x142a02880
namespace f4m_142a02880 {
// src: PC_PDB_2019 0x142a02880: fCombatInventoryMinEquipTimeDefault. One definition, two functions: its dynamic initializer 0x142a02880 and its atexit
// destructor 0x142b87cd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeDefault("fCombatInventoryMinEquipTimeDefault", 0.0f);
}   // namespace f4m_142a02880

// @f4 0x142a028f0
namespace f4m_142a028f0 {
// src: PC_PDB_2019 0x142a028f0: fCombatInventoryMinEquipTimeMagic. One definition, two functions: its dynamic initializer 0x142a028f0 and its atexit
// destructor 0x142b87d10.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeMagic("fCombatInventoryMinEquipTimeMagic", 3.0f);
}   // namespace f4m_142a028f0

// @f4 0x142a029d0
namespace f4m_142a029d0 {
// src: PC_PDB_2019 0x142a029d0: fCombatInventoryMinEquipTimeTorch. One definition, two functions: its dynamic initializer 0x142a029d0 and its atexit
// destructor 0x142b87d90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeTorch("fCombatInventoryMinEquipTimeTorch", 5.0f);
}   // namespace f4m_142a029d0

// @f4 0x142a02a40
namespace f4m_142a02a40 {
// src: PC_PDB_2019 0x142a02a40: fCombatInventoryMinEquipTimeWeapon. One definition, two functions: its dynamic initializer 0x142a02a40 and its atexit
// destructor 0x142b87dd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeWeapon("fCombatInventoryMinEquipTimeWeapon", 5.0f);
}   // namespace f4m_142a02a40

// @f4 0x142a02ab0
namespace f4m_142a02ab0 {
// src: PC_PDB_2019 0x142a02ab0: fCombatInventoryMinRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02ab0 and its atexit
// destructor 0x142b87e10.
SettingT<GameSettingCollection> fCombatInventoryMinRangeScoreMult("fCombatInventoryMinRangeScoreMult", 0.1f);
}   // namespace f4m_142a02ab0

// @f4 0x142a02b20
namespace f4m_142a02b20 {
// src: PC_PDB_2019 0x142a02b20: fCombatInventoryMinRangeUnequippedBonus. One definition, two functions: its dynamic initializer 0x142a02b20 and its atexit
// destructor 0x142b87e50.
SettingT<GameSettingCollection> fCombatInventoryMinRangeUnequippedBonus("fCombatInventoryMinRangeUnequippedBonus", 256.0f);
}   // namespace f4m_142a02b20

// @f4 0x142a02b90
namespace f4m_142a02b90 {
// src: PC_PDB_2019 0x142a02b90: fCombatInventoryOptimalRangeCollisionOffset. One definition, two functions: its dynamic initializer 0x142a02b90 and its atexit
// destructor 0x142b87e90.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeCollisionOffset("fCombatInventoryOptimalRangeCollisionOffset", 1.0f);
}   // namespace f4m_142a02b90

// @f4 0x142a02c00
namespace f4m_142a02c00 {
// src: PC_PDB_2019 0x142a02c00: fCombatInventoryOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a02c00 and its atexit
// destructor 0x142b87ed0.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeMultMin("fCombatInventoryOptimalRangeMultMin", 128.0f);
}   // namespace f4m_142a02c00

// @f4 0x142a02c70
namespace f4m_142a02c70 {
// src: PC_PDB_2019 0x142a02c70: fCombatInventoryOptimalRangePercent. One definition, two functions: its dynamic initializer 0x142a02c70 and its atexit
// destructor 0x142b87f10.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangePercent("fCombatInventoryOptimalRangePercent", 0.5f);
}   // namespace f4m_142a02c70

// @f4 0x142a02ce0
namespace f4m_142a02ce0 {
// src: PC_PDB_2019 0x142a02ce0: fCombatInventoryOptimalWeaponRangeDamagePercent. One definition, two functions: its dynamic initializer 0x142a02ce0 and its atexit
// destructor 0x142b87f50.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeDamagePercent("fCombatInventoryOptimalWeaponRangeDamagePercent", 0.75f);
}   // namespace f4m_142a02ce0

// @f4 0x142a02d50
namespace f4m_142a02d50 {
// src: PC_PDB_2019 0x142a02d50: fCombatInventoryOptimalWeaponRangeMax. One definition, two functions: its dynamic initializer 0x142a02d50 and its atexit
// destructor 0x142b87f90.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeMax("fCombatInventoryOptimalWeaponRangeMax", 3072.0f);
}   // namespace f4m_142a02d50

// @f4 0x142a02dc0
namespace f4m_142a02dc0 {
// src: PC_PDB_2019 0x142a02dc0: fCombatInventoryOptimalWeaponRangeScopeMax. One definition, two functions: its dynamic initializer 0x142a02dc0 and its atexit
// destructor 0x142b87fd0.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeScopeMax("fCombatInventoryOptimalWeaponRangeScopeMax", 4096.0f);
}   // namespace f4m_142a02dc0

// @f4 0x142a02e30
namespace f4m_142a02e30 {
// src: PC_PDB_2019 0x142a02e30: fCombatInventoryRangedScoreMult. One definition, two functions: its dynamic initializer 0x142a02e30 and its atexit
// destructor 0x142b88010.
SettingT<GameSettingCollection> fCombatInventoryRangedScoreMult("fCombatInventoryRangedScoreMult", 2.0f);
}   // namespace f4m_142a02e30

// @f4 0x142a02ea0
namespace f4m_142a02ea0 {
// src: PC_PDB_2019 0x142a02ea0: fCombatInventoryResourceCurrentRequiredMult. One definition, two functions: its dynamic initializer 0x142a02ea0 and its atexit
// destructor 0x142b88050.
SettingT<GameSettingCollection> fCombatInventoryResourceCurrentRequiredMult("fCombatInventoryResourceCurrentRequiredMult", 1.0f);
}   // namespace f4m_142a02ea0

// @f4 0x142a02f10
namespace f4m_142a02f10 {
// src: PC_PDB_2019 0x142a02f10: fCombatInventoryResourceDesiredRequiredMult. One definition, two functions: its dynamic initializer 0x142a02f10 and its atexit
// destructor 0x142b88090.
SettingT<GameSettingCollection> fCombatInventoryResourceDesiredRequiredMult("fCombatInventoryResourceDesiredRequiredMult", 2.0f);
}   // namespace f4m_142a02f10

// @f4 0x142a02f80
namespace f4m_142a02f80 {
// src: PC_PDB_2019 0x142a02f80: fCombatInventoryResourceRegenTime. One definition, two functions: its dynamic initializer 0x142a02f80 and its atexit
// destructor 0x142b880d0.
SettingT<GameSettingCollection> fCombatInventoryResourceRegenTime("fCombatInventoryResourceRegenTime", 3.0f);
}   // namespace f4m_142a02f80
