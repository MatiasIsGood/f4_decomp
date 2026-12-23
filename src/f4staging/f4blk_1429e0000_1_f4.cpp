// src/f4staging/f4blk_1429e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e1050
namespace f4m_1429e1050 {
// src: PC_PDB_2019 0x1429e1050: fBleedoutRecover. One definition, two functions: its dynamic initializer 0x1429e1050 and its atexit
// destructor 0x142b74810.
SettingT<GameSettingCollection> fBleedoutRecover("fBleedoutRecover", 0.0f);
}   // namespace f4m_1429e1050

// @f4 0x1429e10c0
namespace f4m_1429e10c0 {
// src: PC_PDB_2019 0x1429e10c0: fBowHoldTimer. One definition, two functions: its dynamic initializer 0x1429e10c0 and its atexit
// destructor 0x142b74850.
SettingT<GameSettingCollection> fBowHoldTimer("fBowHoldTimer", 0.8f);
}   // namespace f4m_1429e10c0

// @f4 0x1429e1130
namespace f4m_1429e1130 {
// src: PC_PDB_2019 0x1429e1130: fBribeCostCurve. One definition, two functions: its dynamic initializer 0x1429e1130 and its atexit
// destructor 0x142b74890.
SettingT<GameSettingCollection> fBribeCostCurve("fBribeCostCurve", 1.5f);
}   // namespace f4m_1429e1130

// @f4 0x1429e11a0
namespace f4m_1429e11a0 {
// src: PC_PDB_2019 0x1429e11a0: fBribeMoralityMult. One definition, two functions: its dynamic initializer 0x1429e11a0 and its atexit
// destructor 0x142b748d0.
SettingT<GameSettingCollection> fBribeMoralityMult("fBribeMoralityMult", 1.0f);
}   // namespace f4m_1429e11a0

// @f4 0x1429e1210
namespace f4m_1429e1210 {
// src: PC_PDB_2019 0x1429e1210: fBribeNPCLevelMult. One definition, two functions: its dynamic initializer 0x1429e1210 and its atexit
// destructor 0x142b74910.
SettingT<GameSettingCollection> fBribeNPCLevelMult("fBribeNPCLevelMult", 0.1f);
}   // namespace f4m_1429e1210

// @f4 0x1429e1280
namespace f4m_1429e1280 {
// src: PC_PDB_2019 0x1429e1280: fBribeScale. One definition, two functions: its dynamic initializer 0x1429e1280 and its atexit
// destructor 0x142b74950.
SettingT<GameSettingCollection> fBribeScale("fBribeScale", 1.0f);
}   // namespace f4m_1429e1280

// @f4 0x1429e12f0
namespace f4m_1429e12f0 {
// src: PC_PDB_2019 0x1429e12f0: fBribeSpeechcraftMult. One definition, two functions: its dynamic initializer 0x1429e12f0 and its atexit
// destructor 0x142b74990.
SettingT<GameSettingCollection> fBribeSpeechcraftMult("fBribeSpeechcraftMult", 0.03f);
}   // namespace f4m_1429e12f0

// @f4 0x1429e1360
namespace f4m_1429e1360 {
// src: PC_PDB_2019 0x1429e1360: fBumpReactionIdealMoveDist. One definition, two functions: its dynamic initializer 0x1429e1360 and its atexit
// destructor 0x142b749d0.
SettingT<GameSettingCollection> fBumpReactionIdealMoveDist("fBumpReactionIdealMoveDist", 150.0f);
}   // namespace f4m_1429e1360

// @f4 0x1429e13d0
namespace f4m_1429e13d0 {
// src: PC_PDB_2019 0x1429e13d0: fBumpReactionMaxMoveDist. One definition, two functions: its dynamic initializer 0x1429e13d0 and its atexit
// destructor 0x142b74a10.
SettingT<GameSettingCollection> fBumpReactionMaxMoveDist("fBumpReactionMaxMoveDist", 500.0f);
}   // namespace f4m_1429e13d0

// @f4 0x1429e1440
namespace f4m_1429e1440 {
// src: PC_PDB_2019 0x1429e1440: fBumpReactionMinMoveDist. One definition, two functions: its dynamic initializer 0x1429e1440 and its atexit
// destructor 0x142b74a50.
SettingT<GameSettingCollection> fBumpReactionMinMoveDist("fBumpReactionMinMoveDist", 50.0f);
}   // namespace f4m_1429e1440

// @f4 0x1429e14b0
namespace f4m_1429e14b0 {
// src: PC_PDB_2019 0x1429e14b0: fBumpReactionSmallDelayTime. One definition, two functions: its dynamic initializer 0x1429e14b0 and its atexit
// destructor 0x142b74a90.
SettingT<GameSettingCollection> fBumpReactionSmallDelayTime("fBumpReactionSmallDelayTime", 5.0f);
}   // namespace f4m_1429e14b0

// @f4 0x1429e1520
namespace f4m_1429e1520 {
// src: PC_PDB_2019 0x1429e1520: fBumpReactionSmallWaitTimer. One definition, two functions: its dynamic initializer 0x1429e1520 and its atexit
// destructor 0x142b74ad0.
SettingT<GameSettingCollection> fBumpReactionSmallWaitTimer("fBumpReactionSmallWaitTimer", 5.0f);
}   // namespace f4m_1429e1520

// @f4 0x1429e1590
namespace f4m_1429e1590 {
// src: PC_PDB_2019 0x1429e1590: fCheckDeadBodyTimer. One definition, two functions: its dynamic initializer 0x1429e1590 and its atexit
// destructor 0x142b74b10.
SettingT<GameSettingCollection> fCheckDeadBodyTimer("fCheckDeadBodyTimer", 20.0f);
}   // namespace f4m_1429e1590

// @f4 0x1429e1600
namespace f4m_1429e1600 {
// src: PC_PDB_2019 0x1429e1600: fClosetoPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e1600 and its atexit
// destructor 0x142b74b50.
SettingT<GameSettingCollection> fClosetoPlayerDistance("fClosetoPlayerDistance", 800.0f);
}   // namespace f4m_1429e1600

// @f4 0x1429e1670
namespace f4m_1429e1670 {
// src: PC_PDB_2019 0x1429e1670: fCombatActionPointsRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1670 and its atexit
// destructor 0x142b74b90.
SettingT<GameSettingCollection> fCombatActionPointsRegenRateMult("fCombatActionPointsRegenRateMult", 0.75f);
}   // namespace f4m_1429e1670

// @f4 0x1429e16e0
namespace f4m_1429e16e0 {
// src: PC_PDB_2019 0x1429e16e0: fCombatAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e16e0 and its atexit
// destructor 0x142b74bd0.
SettingT<GameSettingCollection> fCombatAngleTolerance("fCombatAngleTolerance", 1.0f);
}   // namespace f4m_1429e16e0

// @f4 0x1429e1750
namespace f4m_1429e1750 {
// src: PC_PDB_2019 0x1429e1750: fCombatConditionRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1750 and its atexit
// destructor 0x142b74c10.
SettingT<GameSettingCollection> fCombatConditionRegenRateMult("fCombatConditionRegenRateMult", 0.2f);
}   // namespace f4m_1429e1750

// @f4 0x1429e17c0
namespace f4m_1429e17c0 {
// src: PC_PDB_2019 0x1429e17c0: fCombatHealthRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e17c0 and its atexit
// destructor 0x142b74c50.
SettingT<GameSettingCollection> fCombatHealthRegenRateMult("fCombatHealthRegenRateMult", 0.75f);
}   // namespace f4m_1429e17c0

// @f4 0x1429e1830
namespace f4m_1429e1830 {
// src: PC_PDB_2019 0x1429e1830: fCombatRoundAmount. One definition, two functions: its dynamic initializer 0x1429e1830 and its atexit
// destructor 0x142b74c90.
SettingT<GameSettingCollection> fCombatRoundAmount("fCombatRoundAmount", 3.0f);
}   // namespace f4m_1429e1830

// @f4 0x1429e1910
namespace f4m_1429e1910 {
// src: PC_PDB_2019 0x1429e1910: fCommandRunDistance. One definition, two functions: its dynamic initializer 0x1429e1910 and its atexit
// destructor 0x142b74d10.
SettingT<GameSettingCollection> fCommandRunDistance("fCommandRunDistance", 500.0f);
}   // namespace f4m_1429e1910

// @f4 0x1429e1980
namespace f4m_1429e1980 {
// src: PC_PDB_2019 0x1429e1980: fConditionRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e1980 and its atexit
// destructor 0x142b74d50.
SettingT<GameSettingCollection> fConditionRegenDelayMax("fConditionRegenDelayMax", 15.0f);
}   // namespace f4m_1429e1980

// @f4 0x1429e19f0
namespace f4m_1429e19f0 {
// src: PC_PDB_2019 0x1429e19f0: fCrimeAlarmRespMult. One definition, two functions: its dynamic initializer 0x1429e19f0 and its atexit
// destructor 0x142b74d90.
SettingT<GameSettingCollection> fCrimeAlarmRespMult("fCrimeAlarmRespMult", 1.7f);
}   // namespace f4m_1429e19f0

// @f4 0x1429e1a60
namespace f4m_1429e1a60 {
// src: PC_PDB_2019 0x1429e1a60: fCrimeFavorMult. One definition, two functions: its dynamic initializer 0x1429e1a60 and its atexit
// destructor 0x142b74dd0.
SettingT<GameSettingCollection> fCrimeFavorMult("fCrimeFavorMult", 1.0f);
}   // namespace f4m_1429e1a60

// @f4 0x1429e1ad0
namespace f4m_1429e1ad0 {
// src: PC_PDB_2019 0x1429e1ad0: fCrimePersonalRegardMult. One definition, two functions: its dynamic initializer 0x1429e1ad0 and its atexit
// destructor 0x142b74e10.
SettingT<GameSettingCollection> fCrimePersonalRegardMult("fCrimePersonalRegardMult", 1.0f);
}   // namespace f4m_1429e1ad0

// @f4 0x1429e1bb0
namespace f4m_1429e1bb0 {
// src: PC_PDB_2019 0x1429e1bb0: fCrimeSoundBase. One definition, two functions: its dynamic initializer 0x1429e1bb0 and its atexit
// destructor 0x142b74e90.
SettingT<GameSettingCollection> fCrimeSoundBase("fCrimeSoundBase", 1.0f);
}   // namespace f4m_1429e1bb0

// @f4 0x1429e1c20
namespace f4m_1429e1c20 {
// src: PC_PDB_2019 0x1429e1c20: fCrimeSoundMult. One definition, two functions: its dynamic initializer 0x1429e1c20 and its atexit
// destructor 0x142b74ed0.
SettingT<GameSettingCollection> fCrimeSoundMult("fCrimeSoundMult", 1.0f);
}   // namespace f4m_1429e1c20

// @f4 0x1429e1c90
namespace f4m_1429e1c90 {
// src: PC_PDB_2019 0x1429e1c90: fCrimeWitnessRegardMult. One definition, two functions: its dynamic initializer 0x1429e1c90 and its atexit
// destructor 0x142b74f10.
SettingT<GameSettingCollection> fCrimeWitnessRegardMult("fCrimeWitnessRegardMult", 0.25f);
}   // namespace f4m_1429e1c90

// @f4 0x1429e1d00
namespace f4m_1429e1d00 {
// src: PC_PDB_2019 0x1429e1d00: fDeadReactionDistance. One definition, two functions: its dynamic initializer 0x1429e1d00 and its atexit
// destructor 0x142b74f50.
SettingT<GameSettingCollection> fDeadReactionDistance("fDeadReactionDistance", 400.0f);
}   // namespace f4m_1429e1d00

// @f4 0x1429e1d70
namespace f4m_1429e1d70 {
// src: PC_PDB_2019 0x1429e1d70: fDefaultAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e1d70 and its atexit
// destructor 0x142b74f90.
SettingT<GameSettingCollection> fDefaultAngleTolerance("fDefaultAngleTolerance", 5.0f);
}   // namespace f4m_1429e1d70

// @f4 0x1429e1de0
namespace f4m_1429e1de0 {
// src: PC_PDB_2019 0x1429e1de0: fDefaultBowSpeedBonus. One definition, two functions: its dynamic initializer 0x1429e1de0 and its atexit
// destructor 0x142b74fd0.
SettingT<GameSettingCollection> fDefaultBowSpeedBonus("fDefaultBowSpeedBonus", 0.5f);
}   // namespace f4m_1429e1de0

// @f4 0x1429e1e50
namespace f4m_1429e1e50 {
// src: PC_PDB_2019 0x1429e1e50: fDetectEventDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e1e50 and its atexit
// destructor 0x142b75010.
SettingT<GameSettingCollection> fDetectEventDistanceNPC("fDetectEventDistanceNPC", 512.0f);
}   // namespace f4m_1429e1e50

// @f4 0x1429e1ec0
namespace f4m_1429e1ec0 {
// src: PC_PDB_2019 0x1429e1ec0: fDetectEventDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e1ec0 and its atexit
// destructor 0x142b75050.
SettingT<GameSettingCollection> fDetectEventDistancePlayer("fDetectEventDistancePlayer", 2048.0f);
}   // namespace f4m_1429e1ec0

// @f4 0x1429e1f30
namespace f4m_1429e1f30 {
// src: PC_PDB_2019 0x1429e1f30: fDetectEventDistanceVeryLoudMult. One definition, two functions: its dynamic initializer 0x1429e1f30 and its atexit
// destructor 0x142b75090.
SettingT<GameSettingCollection> fDetectEventDistanceVeryLoudMult("fDetectEventDistanceVeryLoudMult", 2.0f);
}   // namespace f4m_1429e1f30

// @f4 0x1429e1fa0
namespace f4m_1429e1fa0 {
// src: PC_PDB_2019 0x1429e1fa0: fDetectEventMaxDistanceMult. One definition, two functions: its dynamic initializer 0x1429e1fa0 and its atexit
// destructor 0x142b750d0.
SettingT<GameSettingCollection> fDetectEventMaxDistanceMult("fDetectEventMaxDistanceMult", 2.0f);
}   // namespace f4m_1429e1fa0
