// src/f4staging/f4blk_142a10000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a1b5a0
namespace f4m_142a1b5a0 {
// src: PC_PDB_2019 0x142a1b5a0: fCombatMusicGroupThreatRatioMin. One definition, two functions: its dynamic initializer 0x142a1b5a0 and its atexit
// destructor 0x142b95e70.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin("fCombatMusicGroupThreatRatioMin", 0.5f);
}   // namespace f4m_142a1b5a0

// @f4 0x142a1b610
namespace f4m_142a1b610 {
// src: PC_PDB_2019 0x142a1b610: fCombatMusicGroupThreatRatioTimer. One definition, two functions: its dynamic initializer 0x142a1b610 and its atexit
// destructor 0x142b95eb0.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer("fCombatMusicGroupThreatRatioTimer", 1.0f);
}   // namespace f4m_142a1b610

// @f4 0x142a1b680
namespace f4m_142a1b680 {
// src: PC_PDB_2019 0x142a1b680: fCombatMusicNearCombatInnerRadius. One definition, two functions: its dynamic initializer 0x142a1b680 and its atexit
// destructor 0x142b95ef0.
SettingT<GameSettingCollection> fCombatMusicNearCombatInnerRadius("fCombatMusicNearCombatInnerRadius", 2500.0f);
}   // namespace f4m_142a1b680

// @f4 0x142a1b6f0
namespace f4m_142a1b6f0 {
// src: PC_PDB_2019 0x142a1b6f0: fCombatMusicNearCombatOuterRadius. One definition, two functions: its dynamic initializer 0x142a1b6f0 and its atexit
// destructor 0x142b95f30.
SettingT<GameSettingCollection> fCombatMusicNearCombatOuterRadius("fCombatMusicNearCombatOuterRadius", 3500.0f);
}   // namespace f4m_142a1b6f0

// @f4 0x142a1b760
namespace f4m_142a1b760 {
// src: PC_PDB_2019 0x142a1b760: fCombatMusicPlayerCombatStrengthCap. One definition, two functions: its dynamic initializer 0x142a1b760 and its atexit
// destructor 0x142b95f70.
SettingT<GameSettingCollection> fCombatMusicPlayerCombatStrengthCap("fCombatMusicPlayerCombatStrengthCap", 35000.0f);
}   // namespace f4m_142a1b760

// @f4 0x142a1b7d0
namespace f4m_142a1b7d0 {
// src: PC_PDB_2019 0x142a1b7d0: fCombatMusicPlayerNearStrengthMult. One definition, two functions: its dynamic initializer 0x142a1b7d0 and its atexit
// destructor 0x142b95fb0.
SettingT<GameSettingCollection> fCombatMusicPlayerNearStrengthMult("fCombatMusicPlayerNearStrengthMult", 1.0f);
}   // namespace f4m_142a1b7d0

// @f4 0x142a1b8b0
namespace f4m_142a1b8b0 {
// src: PC_PDB_2019 0x142a1b8b0: fCombatMusicStopTime. One definition, two functions: its dynamic initializer 0x142a1b8b0 and its atexit
// destructor 0x142b96030.
SettingT<GameSettingCollection> fCombatMusicStopTime("fCombatMusicStopTime", 5.0f);
}   // namespace f4m_142a1b8b0

// @f4 0x142a1b920
namespace f4m_142a1b920 {
// src: PC_PDB_2019 0x142a1b920: fCombatMusicUpdateTime. One definition, two functions: its dynamic initializer 0x142a1b920 and its atexit
// destructor 0x142b96070.
SettingT<GameSettingCollection> fCombatMusicUpdateTime("fCombatMusicUpdateTime", 1.0f);
}   // namespace f4m_142a1b920

// @f4 0x142a1b990
namespace f4m_142a1b990 {
// src: PC_PDB_2019 0x142a1b990: fCombatPathingLookAheadDelta. One definition, two functions: its dynamic initializer 0x142a1b990 and its atexit
// destructor 0x142b960b0.
SettingT<GameSettingCollection> fCombatPathingLookAheadDelta("fCombatPathingLookAheadDelta", 0.5f);
}   // namespace f4m_142a1b990

// @f4 0x142a1ba00
namespace f4m_142a1ba00 {
// src: PC_PDB_2019 0x142a1ba00: fCombatPlayerBleedoutHealthDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba00 and its atexit
// destructor 0x142b960f0.
SettingT<GameSettingCollection> fCombatPlayerBleedoutHealthDamageMult("fCombatPlayerBleedoutHealthDamageMult", 1.0f);
}   // namespace f4m_142a1ba00

// @f4 0x142a1bb50
namespace f4m_142a1bb50 {
// src: PC_PDB_2019 0x142a1bb50: fCombatPredictDamageExplosionAltDistance. One definition, two functions: its dynamic initializer 0x142a1bb50 and its atexit
// destructor 0x142b961b0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionAltDistance("fCombatPredictDamageExplosionAltDistance", 192.0f);
}   // namespace f4m_142a1bb50

// @f4 0x142a1bbc0
namespace f4m_142a1bbc0 {
// src: PC_PDB_2019 0x142a1bbc0: fCombatPredictDamageExplosionDistance. One definition, two functions: its dynamic initializer 0x142a1bbc0 and its atexit
// destructor 0x142b961f0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionDistance("fCombatPredictDamageExplosionDistance", 64.0f);
}   // namespace f4m_142a1bbc0

// @f4 0x142a1bc30
namespace f4m_142a1bc30 {
// src: PC_PDB_2019 0x142a1bc30: fCombatProjectileMaxRangeOptimalMult. One definition, two functions: its dynamic initializer 0x142a1bc30 and its atexit
// destructor 0x142b96230.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeOptimalMult("fCombatProjectileMaxRangeOptimalMult", 0.85f);
}   // namespace f4m_142a1bc30

// @f4 0x142a1bca0
namespace f4m_142a1bca0 {
// src: PC_PDB_2019 0x142a1bca0: fCombatRadiusMinMult. One definition, two functions: its dynamic initializer 0x142a1bca0 and its atexit
// destructor 0x142b96270.
SettingT<GameSettingCollection> fCombatRadiusMinMult("fCombatRadiusMinMult", 0.9f);
}   // namespace f4m_142a1bca0

// @f4 0x142a1bd10
namespace f4m_142a1bd10 {
// src: PC_PDB_2019 0x142a1bd10: fCombatRangedStandoffTimer. One definition, two functions: its dynamic initializer 0x142a1bd10 and its atexit
// destructor 0x142b962b0.
SettingT<GameSettingCollection> fCombatRangedStandoffTimer("fCombatRangedStandoffTimer", 6.0f);
}   // namespace f4m_142a1bd10

// @f4 0x142a1bd80
namespace f4m_142a1bd80 {
// src: PC_PDB_2019 0x142a1bd80: fCombatRelativeDamageMod. One definition, two functions: its dynamic initializer 0x142a1bd80 and its atexit
// destructor 0x142b962f0.
SettingT<GameSettingCollection> fCombatRelativeDamageMod("fCombatRelativeDamageMod", 100.0f);
}   // namespace f4m_142a1bd80

// @f4 0x142a1bdf0
namespace f4m_142a1bdf0 {
// src: PC_PDB_2019 0x142a1bdf0: fCombatSneakAttackBonusMult. One definition, two functions: its dynamic initializer 0x142a1bdf0 and its atexit
// destructor 0x142b96330.
SettingT<GameSettingCollection> fCombatSneakAttackBonusMult("fCombatSneakAttackBonusMult", 3.0f);
}   // namespace f4m_142a1bdf0

// @f4 0x142a1bed0
namespace f4m_142a1bed0 {
// src: PC_PDB_2019 0x142a1bed0: fCombatSpeakAttackChance. One definition, two functions: its dynamic initializer 0x142a1bed0 and its atexit
// destructor 0x142b963b0.
SettingT<GameSettingCollection> fCombatSpeakAttackChance("fCombatSpeakAttackChance", 0.1f);
}   // namespace f4m_142a1bed0

// @f4 0x142a1bf40
namespace f4m_142a1bf40 {
// src: PC_PDB_2019 0x142a1bf40: fCombatSpeakHitChance. One definition, two functions: its dynamic initializer 0x142a1bf40 and its atexit
// destructor 0x142b963f0.
SettingT<GameSettingCollection> fCombatSpeakHitChance("fCombatSpeakHitChance", 0.35f);
}   // namespace f4m_142a1bf40

// @f4 0x142a1bfb0
namespace f4m_142a1bfb0 {
// src: PC_PDB_2019 0x142a1bfb0: fCombatSpeakHitThreshold. One definition, two functions: its dynamic initializer 0x142a1bfb0 and its atexit
// destructor 0x142b96430.
SettingT<GameSettingCollection> fCombatSpeakHitThreshold("fCombatSpeakHitThreshold", 0.1f);
}   // namespace f4m_142a1bfb0
