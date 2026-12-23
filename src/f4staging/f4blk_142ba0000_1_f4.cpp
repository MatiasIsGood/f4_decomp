// src/f4staging/f4blk_142ba0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ba1030
namespace f4m_142ba1030 {
// src: PC_PDB_2019 0x142a2e950: fJumpFallHeightExponentNPC. One definition, two functions: its dynamic initializer 0x142a2e950 and its atexit
// destructor 0x142ba1030.
SettingT<GameSettingCollection> fJumpFallHeightExponentNPC("fJumpFallHeightExponentNPC", 1.65f);
}   // namespace f4m_142ba1030

// @f4 0x142ba1070
namespace f4m_142ba1070 {
// src: PC_PDB_2019 0x142a2e9c0: fJumpFallHeightMin. One definition, two functions: its dynamic initializer 0x142a2e9c0 and its atexit
// destructor 0x142ba1070.
SettingT<GameSettingCollection> fJumpFallHeightMin("fJumpFallHeightMin", 600.0f);
}   // namespace f4m_142ba1070

// @f4 0x142ba10b0
namespace f4m_142ba10b0 {
// src: PC_PDB_2019 0x142a2ea30: fJumpFallHeightMinNPC. One definition, two functions: its dynamic initializer 0x142a2ea30 and its atexit
// destructor 0x142ba10b0.
SettingT<GameSettingCollection> fJumpFallHeightMinNPC("fJumpFallHeightMinNPC", 300.0f);
}   // namespace f4m_142ba10b0

// @f4 0x142ba10f0
namespace f4m_142ba10f0 {
// src: PC_PDB_2019 0x142a2eaa0: fJumpFallHeightMult. One definition, two functions: its dynamic initializer 0x142a2eaa0 and its atexit
// destructor 0x142ba10f0.
SettingT<GameSettingCollection> fJumpFallHeightMult("fJumpFallHeightMult", 0.1f);
}   // namespace f4m_142ba10f0

// @f4 0x142ba1130
namespace f4m_142ba1130 {
// src: PC_PDB_2019 0x142a2eb10: fJumpFallHeightMultNPC. One definition, two functions: its dynamic initializer 0x142a2eb10 and its atexit
// destructor 0x142ba1130.
SettingT<GameSettingCollection> fJumpFallHeightMultNPC("fJumpFallHeightMultNPC", 0.1f);
}   // namespace f4m_142ba1130

// @f4 0x142ba1170
namespace f4m_142ba1170 {
// src: PC_PDB_2019 0x142a2eb80: fJumpFallRiderMult. One definition, two functions: its dynamic initializer 0x142a2eb80 and its atexit
// destructor 0x142ba1170.
SettingT<GameSettingCollection> fJumpFallRiderMult("fJumpFallRiderMult", 0.0f);
}   // namespace f4m_142ba1170

// @f4 0x142ba11b0
namespace f4m_142ba11b0 {
// src: PC_PDB_2019 0x142a2ebf0: fJumpFallSkillBase. One definition, two functions: its dynamic initializer 0x142a2ebf0 and its atexit
// destructor 0x142ba11b0.
SettingT<GameSettingCollection> fJumpFallSkillBase("fJumpFallSkillBase", 1.25f);
}   // namespace f4m_142ba11b0

// @f4 0x142ba11f0
namespace f4m_142ba11f0 {
// src: PC_PDB_2019 0x142a2ec60: fJumpFallSkillMult. One definition, two functions: its dynamic initializer 0x142a2ec60 and its atexit
// destructor 0x142ba11f0.
SettingT<GameSettingCollection> fJumpFallSkillMult("fJumpFallSkillMult", -0.01f);
}   // namespace f4m_142ba11f0

// @f4 0x142ba1230
namespace f4m_142ba1230 {
// src: PC_PDB_2019 0x142a2ecd0: fJumpFallVelocityMin. One definition, two functions: its dynamic initializer 0x142a2ecd0 and its atexit
// destructor 0x142ba1230.
SettingT<GameSettingCollection> fJumpFallVelocityMin("fJumpFallVelocityMin", 600.0f);
}   // namespace f4m_142ba1230

// @f4 0x142ba1270
namespace f4m_142ba1270 {
// src: PC_PDB_2019 0x142a2ed40: fJumpHeightMin. One definition, two functions: its dynamic initializer 0x142a2ed40 and its atexit
// destructor 0x142ba1270.
SettingT<GameSettingCollection> fJumpHeightMin("fJumpHeightMin", 64.0f);
}   // namespace f4m_142ba1270

// @f4 0x142ba12b0
namespace f4m_142ba12b0 {
// src: PC_PDB_2019 0x142a2edb0: fJumpMoveBase. One definition, two functions: its dynamic initializer 0x142a2edb0 and its atexit
// destructor 0x142ba12b0.
SettingT<GameSettingCollection> fJumpMoveBase("fJumpMoveBase", 0.0f);
}   // namespace f4m_142ba12b0

// @f4 0x142ba12f0
namespace f4m_142ba12f0 {
// src: PC_PDB_2019 0x142a2ee20: fJumpMoveMult. One definition, two functions: its dynamic initializer 0x142a2ee20 and its atexit
// destructor 0x142ba12f0.
SettingT<GameSettingCollection> fJumpMoveMult("fJumpMoveMult", 0.3f);
}   // namespace f4m_142ba12f0

// @f4 0x142ba1330
namespace f4m_142ba1330 {
// src: PC_PDB_2019 0x142a2ee90: fJumpSwimmingMult. One definition, two functions: its dynamic initializer 0x142a2ee90 and its atexit
// destructor 0x142ba1330.
SettingT<GameSettingCollection> fJumpSwimmingMult("fJumpSwimmingMult", 2.0f);
}   // namespace f4m_142ba1330

// @f4 0x142ba1370
namespace f4m_142ba1370 {
// src: PC_PDB_2019 0x142a2ef00: fLethalFatigue. One definition, two functions: its dynamic initializer 0x142a2ef00 and its atexit
// destructor 0x142ba1370.
SettingT<GameSettingCollection> fLethalFatigue("fLethalFatigue", 1000.0f);
}   // namespace f4m_142ba1370

// @f4 0x142ba13b0
namespace f4m_142ba13b0 {
// src: PC_PDB_2019 0x142a2ef70: fLethalRads. One definition, two functions: its dynamic initializer 0x142a2ef70 and its atexit
// destructor 0x142ba13b0.
SettingT<GameSettingCollection> fLethalRads("fLethalRads", 1000.0f);
}   // namespace f4m_142ba13b0

// @f4 0x142ba13f0
namespace f4m_142ba13f0 {
// src: PC_PDB_2019 0x142a2efe0: fLockMaxChance. One definition, two functions: its dynamic initializer 0x142a2efe0 and its atexit
// destructor 0x142ba13f0.
SettingT<GameSettingCollection> fLockMaxChance("fLockMaxChance", 1.0f);
}   // namespace f4m_142ba13f0

// @f4 0x142ba1430
namespace f4m_142ba1430 {
// src: PC_PDB_2019 0x142a2f050: fLockMinChance. One definition, two functions: its dynamic initializer 0x142a2f050 and its atexit
// destructor 0x142ba1430.
SettingT<GameSettingCollection> fLockMinChance("fLockMinChance", 0.0f);
}   // namespace f4m_142ba1430

// @f4 0x142ba1470
namespace f4m_142ba1470 {
// src: PC_PDB_2019 0x142a2f0c0: fLockSkillBase. One definition, two functions: its dynamic initializer 0x142a2f0c0 and its atexit
// destructor 0x142ba1470.
SettingT<GameSettingCollection> fLockSkillBase("fLockSkillBase", 0.0f);
}   // namespace f4m_142ba1470

// @f4 0x142ba14b0
namespace f4m_142ba14b0 {
// src: PC_PDB_2019 0x142a2f130: fLockSkillMult. One definition, two functions: its dynamic initializer 0x142a2f130 and its atexit
// destructor 0x142ba14b0.
SettingT<GameSettingCollection> fLockSkillMult("fLockSkillMult", 12.0f);
}   // namespace f4m_142ba14b0

// @f4 0x142ba14f0
namespace f4m_142ba14f0 {
// src: PC_PDB_2019 0x142a2f1a0: fLockpickBreakAdept. One definition, two functions: its dynamic initializer 0x142a2f1a0 and its atexit
// destructor 0x142ba14f0.
SettingT<GameSettingCollection> fLockpickBreakAdept("fLockpickBreakAdept", 0.75f);
}   // namespace f4m_142ba14f0

// @f4 0x142ba1530
namespace f4m_142ba1530 {
// src: PC_PDB_2019 0x142a2f210: fLockpickBreakApprentice. One definition, two functions: its dynamic initializer 0x142a2f210 and its atexit
// destructor 0x142ba1530.
SettingT<GameSettingCollection> fLockpickBreakApprentice("fLockpickBreakApprentice", 1.0f);
}   // namespace f4m_142ba1530

// @f4 0x142ba1570
namespace f4m_142ba1570 {
// src: PC_PDB_2019 0x142a2f280: fLockpickBreakExpert. One definition, two functions: its dynamic initializer 0x142a2f280 and its atexit
// destructor 0x142ba1570.
SettingT<GameSettingCollection> fLockpickBreakExpert("fLockpickBreakExpert", 0.5f);
}   // namespace f4m_142ba1570

// @f4 0x142ba15b0
namespace f4m_142ba15b0 {
// src: PC_PDB_2019 0x142a2f2f0: fLockpickBreakMaster. One definition, two functions: its dynamic initializer 0x142a2f2f0 and its atexit
// destructor 0x142ba15b0.
SettingT<GameSettingCollection> fLockpickBreakMaster("fLockpickBreakMaster", 0.25f);
}   // namespace f4m_142ba15b0

// @f4 0x142ba15f0
namespace f4m_142ba15f0 {
// src: PC_PDB_2019 0x142a2f360: fLockpickBreakSkillBase. One definition, two functions: its dynamic initializer 0x142a2f360 and its atexit
// destructor 0x142ba15f0.
SettingT<GameSettingCollection> fLockpickBreakSkillBase("fLockpickBreakSkillBase", 1.0f);
}   // namespace f4m_142ba15f0

// @f4 0x142ba1630
namespace f4m_142ba1630 {
// src: PC_PDB_2019 0x142a2f3d0: fLockpickBreakSkillMult. One definition, two functions: its dynamic initializer 0x142a2f3d0 and its atexit
// destructor 0x142ba1630.
SettingT<GameSettingCollection> fLockpickBreakSkillMult("fLockpickBreakSkillMult", 0.005f);
}   // namespace f4m_142ba1630

// @f4 0x142ba1670
namespace f4m_142ba1670 {
// src: PC_PDB_2019 0x142a2f440: fLockpickBrokenPicksMult. One definition, two functions: its dynamic initializer 0x142a2f440 and its atexit
// destructor 0x142ba1670.
SettingT<GameSettingCollection> fLockpickBrokenPicksMult("fLockpickBrokenPicksMult", 5.0f);
}   // namespace f4m_142ba1670

// @f4 0x142ba16b0
namespace f4m_142ba16b0 {
// src: PC_PDB_2019 0x142a2f4b0: fLockpickSkillPartialPickBase. One definition, two functions: its dynamic initializer 0x142a2f4b0 and its atexit
// destructor 0x142ba16b0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickBase("fLockpickSkillPartialPickBase", 1.0f);
}   // namespace f4m_142ba16b0

// @f4 0x142ba16f0
namespace f4m_142ba16f0 {
// src: PC_PDB_2019 0x142a2f520: fLockpickSkillPartialPickMult. One definition, two functions: its dynamic initializer 0x142a2f520 and its atexit
// destructor 0x142ba16f0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickMult("fLockpickSkillPartialPickMult", 0.0f);
}   // namespace f4m_142ba16f0

// @f4 0x142ba1730
namespace f4m_142ba1730 {
// src: PC_PDB_2019 0x142a2f590: fLockpickSkillSweetSpotBase. One definition, two functions: its dynamic initializer 0x142a2f590 and its atexit
// destructor 0x142ba1730.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotBase("fLockpickSkillSweetSpotBase", 0.82f);
}   // namespace f4m_142ba1730

// @f4 0x142ba1770
namespace f4m_142ba1770 {
// src: PC_PDB_2019 0x142a2f600: fLockpickSkillSweetSpotMult. One definition, two functions: its dynamic initializer 0x142a2f600 and its atexit
// destructor 0x142ba1770.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotMult("fLockpickSkillSweetSpotMult", 0.012f);
}   // namespace f4m_142ba1770

// @f4 0x142ba17b0
namespace f4m_142ba17b0 {
// src: PC_PDB_2019 0x142a2f670: fLockpickXPRewardAverage. One definition, two functions: its dynamic initializer 0x142a2f670 and its atexit
// destructor 0x142ba17b0.
SettingT<GameSettingCollection> fLockpickXPRewardAverage("fLockpickXPRewardAverage", 40.0f);
}   // namespace f4m_142ba17b0

// @f4 0x142ba17f0
namespace f4m_142ba17f0 {
// src: PC_PDB_2019 0x142a2f6e0: fLockpickXPRewardEasy. One definition, two functions: its dynamic initializer 0x142a2f6e0 and its atexit
// destructor 0x142ba17f0.
SettingT<GameSettingCollection> fLockpickXPRewardEasy("fLockpickXPRewardEasy", 30.0f);
}   // namespace f4m_142ba17f0

// @f4 0x142ba1830
namespace f4m_142ba1830 {
// src: PC_PDB_2019 0x142a2f750: fLockpickXPRewardHard. One definition, two functions: its dynamic initializer 0x142a2f750 and its atexit
// destructor 0x142ba1830.
SettingT<GameSettingCollection> fLockpickXPRewardHard("fLockpickXPRewardHard", 50.0f);
}   // namespace f4m_142ba1830

// @f4 0x142ba1870
namespace f4m_142ba1870 {
// src: PC_PDB_2019 0x142a2f7c0: fLockpickXPRewardVeryHard. One definition, two functions: its dynamic initializer 0x142a2f7c0 and its atexit
// destructor 0x142ba1870.
SettingT<GameSettingCollection> fLockpickXPRewardVeryHard("fLockpickXPRewardVeryHard", 60.0f);
}   // namespace f4m_142ba1870

// @f4 0x142ba18b0
namespace f4m_142ba18b0 {
// src: PC_PDB_2019 0x142a2f830: fLowHealthTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f830 and its atexit
// destructor 0x142ba18b0.
SettingT<GameSettingCollection> fLowHealthTutorialPercentage("fLowHealthTutorialPercentage", 0.25f);
}   // namespace f4m_142ba18b0

// @f4 0x142ba18f0
namespace f4m_142ba18f0 {
// src: PC_PDB_2019 0x142a2f8a0: fLowLevelNPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a2f8a0 and its atexit
// destructor 0x142ba18f0.
SettingT<GameSettingCollection> fLowLevelNPCBaseHealthMult("fLowLevelNPCBaseHealthMult", 0.25f);
}   // namespace f4m_142ba18f0

// @f4 0x142ba1930
namespace f4m_142ba1930 {
// src: PC_PDB_2019 0x142a2f910: fLowMagickaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f910 and its atexit
// destructor 0x142ba1930.
SettingT<GameSettingCollection> fLowMagickaTutorialPercentage("fLowMagickaTutorialPercentage", 0.25f);
}   // namespace f4m_142ba1930

// @f4 0x142ba1970
namespace f4m_142ba1970 {
// src: PC_PDB_2019 0x142a2f980: fLowStaminaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f980 and its atexit
// destructor 0x142ba1970.
SettingT<GameSettingCollection> fLowStaminaTutorialPercentage("fLowStaminaTutorialPercentage", 0.25f);
}   // namespace f4m_142ba1970

// @f4 0x142ba19b0
namespace f4m_142ba19b0 {
// src: PC_PDB_2019 0x142a2fa10: fMinDistanceUseHorse. One definition, two functions: its dynamic initializer 0x142a2fa10 and its atexit
// destructor 0x142ba19b0.
SettingT<GameSettingCollection> fMinDistanceUseHorse("fMinDistanceUseHorse", 10000.0f);
}   // namespace f4m_142ba19b0

// @f4 0x142ba19f0
namespace f4m_142ba19f0 {
// src: PC_PDB_2019 0x142a2fa80: fMoveCharRunBase. One definition, two functions: its dynamic initializer 0x142a2fa80 and its atexit
// destructor 0x142ba19f0.
SettingT<GameSettingCollection> fMoveCharRunBase("fMoveCharRunBase", 370.0f);
}   // namespace f4m_142ba19f0

// @f4 0x142ba1a30
namespace f4m_142ba1a30 {
// src: PC_PDB_2019 0x142a2faf0: fMoveCharWalkBase. One definition, two functions: its dynamic initializer 0x142a2faf0 and its atexit
// destructor 0x142ba1a30.
SettingT<GameSettingCollection> fMoveCharWalkBase("fMoveCharWalkBase", 85.0f);
}   // namespace f4m_142ba1a30

// @f4 0x142ba1a70
namespace f4m_142ba1a70 {
// src: PC_PDB_2019 0x142a2fb60: fMoveEncumEffect. One definition, two functions: its dynamic initializer 0x142a2fb60 and its atexit
// destructor 0x142ba1a70.
SettingT<GameSettingCollection> fMoveEncumEffect("fMoveEncumEffect", 0.4f);
}   // namespace f4m_142ba1a70

// @f4 0x142ba1ab0
namespace f4m_142ba1ab0 {
// src: PC_PDB_2019 0x142a2fbd0: fMoveEncumEffectNoWeapon. One definition, two functions: its dynamic initializer 0x142a2fbd0 and its atexit
// destructor 0x142ba1ab0.
SettingT<GameSettingCollection> fMoveEncumEffectNoWeapon("fMoveEncumEffectNoWeapon", 0.3f);
}   // namespace f4m_142ba1ab0

// @f4 0x142ba1af0
namespace f4m_142ba1af0 {
// src: PC_PDB_2019 0x142a2fc40: fMoveFlyRunMult. One definition, two functions: its dynamic initializer 0x142a2fc40 and its atexit
// destructor 0x142ba1af0.
SettingT<GameSettingCollection> fMoveFlyRunMult("fMoveFlyRunMult", 20.0f);
}   // namespace f4m_142ba1af0

// @f4 0x142ba1b30
namespace f4m_142ba1b30 {
// src: PC_PDB_2019 0x142a2fcb0: fMoveFlyWalkMult. One definition, two functions: its dynamic initializer 0x142a2fcb0 and its atexit
// destructor 0x142ba1b30.
SettingT<GameSettingCollection> fMoveFlyWalkMult("fMoveFlyWalkMult", 50.0f);
}   // namespace f4m_142ba1b30

// @f4 0x142ba1b70
namespace f4m_142ba1b70 {
// src: PC_PDB_2019 0x142a2fd20: fMoveSprintMult. One definition, two functions: its dynamic initializer 0x142a2fd20 and its atexit
// destructor 0x142ba1b70.
SettingT<GameSettingCollection> fMoveSprintMult("fMoveSprintMult", 1.3f);
}   // namespace f4m_142ba1b70

// @f4 0x142ba1bb0
namespace f4m_142ba1bb0 {
// src: PC_PDB_2019 0x142a2fd90: fMoveWeightFactorSpeedPercentageMin. One definition, two functions: its dynamic initializer 0x142a2fd90 and its atexit
// destructor 0x142ba1bb0.
SettingT<GameSettingCollection> fMoveWeightFactorSpeedPercentageMin("fMoveWeightFactorSpeedPercentageMin", 0.5f);
}   // namespace f4m_142ba1bb0

// @f4 0x142ba1bf0
namespace f4m_142ba1bf0 {
// src: PC_PDB_2019 0x142a2fe00: fMoveWeightMax. One definition, two functions: its dynamic initializer 0x142a2fe00 and its atexit
// destructor 0x142ba1bf0.
SettingT<GameSettingCollection> fMoveWeightMax("fMoveWeightMax", 150.0f);
}   // namespace f4m_142ba1bf0

// @f4 0x142ba1c30
namespace f4m_142ba1c30 {
// src: PC_PDB_2019 0x142a2fe70: fMoveWeightMin. One definition, two functions: its dynamic initializer 0x142a2fe70 and its atexit
// destructor 0x142ba1c30.
SettingT<GameSettingCollection> fMoveWeightMin("fMoveWeightMin", 0.0f);
}   // namespace f4m_142ba1c30

// @f4 0x142ba1c70
namespace f4m_142ba1c70 {
// src: PC_PDB_2019 0x142a2fee0: fNPCAttributeHealthMult. One definition, two functions: its dynamic initializer 0x142a2fee0 and its atexit
// destructor 0x142ba1c70.
SettingT<GameSettingCollection> fNPCAttributeHealthMult("fNPCAttributeHealthMult", 0.5f);
}   // namespace f4m_142ba1c70

// @f4 0x142ba1cb0
namespace f4m_142ba1cb0 {
// src: PC_PDB_2019 0x142a2ff50: fNPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a2ff50 and its atexit
// destructor 0x142ba1cb0.
SettingT<GameSettingCollection> fNPCBaseMagickaMult("fNPCBaseMagickaMult", 0.2f);
}   // namespace f4m_142ba1cb0

// @f4 0x142ba1cf0
namespace f4m_142ba1cf0 {
// src: PC_PDB_2019 0x142a2ffc0: fNPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a2ffc0 and its atexit
// destructor 0x142ba1cf0.
SettingT<GameSettingCollection> fNPCHealthLevelBonus("fNPCHealthLevelBonus", 5.0f);
}   // namespace f4m_142ba1cf0

// @f4 0x142ba1d30
namespace f4m_142ba1d30 {
// src: PC_PDB_2019 0x142a30030: fNecksUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a30030 and its atexit
// destructor 0x142ba1d30.
SettingT<GameSettingCollection> fNecksUnderwaterThreshold("fNeckUnderwaterThreshold", 0.875f);
}   // namespace f4m_142ba1d30

// @f4 0x142ba1db0
namespace f4m_142ba1db0 {
// src: PC_PDB_2019 0x142a30110: fObjectHitH2HReach. One definition, two functions: its dynamic initializer 0x142a30110 and its atexit
// destructor 0x142ba1db0.
SettingT<GameSettingCollection> fObjectHitH2HReach("fObjectHitH2HReach", 64.0f);
}   // namespace f4m_142ba1db0

// @f4 0x142ba1df0
namespace f4m_142ba1df0 {
// src: PC_PDB_2019 0x142a30180: fObjectHitTwoHandReach. One definition, two functions: its dynamic initializer 0x142a30180 and its atexit
// destructor 0x142ba1df0.
SettingT<GameSettingCollection> fObjectHitTwoHandReach("fObjectHitTwoHandReach", 112.0f);
}   // namespace f4m_142ba1df0

// @f4 0x142ba1e30
namespace f4m_142ba1e30 {
// src: PC_PDB_2019 0x142a301f0: fObjectHitWeaponReach. One definition, two functions: its dynamic initializer 0x142a301f0 and its atexit
// destructor 0x142ba1e30.
SettingT<GameSettingCollection> fObjectHitWeaponReach("fObjectHitWeaponReach", 150.0f);
}   // namespace f4m_142ba1e30

// @f4 0x142ba1e70
namespace f4m_142ba1e70 {
// src: PC_PDB_2019 0x142a30260: fOutOfBreathActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a30260 and its atexit
// destructor 0x142ba1e70.
SettingT<GameSettingCollection> fOutOfBreathActionPointsRegenDelay("fOutOfBreathActionPointsRegenDelay", 2.0f);
}   // namespace f4m_142ba1e70

// @f4 0x142ba1eb0
namespace f4m_142ba1eb0 {
// src: PC_PDB_2019 0x142a302d0: fPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a302d0 and its atexit
// destructor 0x142ba1eb0.
SettingT<GameSettingCollection> fPCBaseHealthMult("fPCBaseHealthMult", 2.0f);
}   // namespace f4m_142ba1eb0

// @f4 0x142ba1ef0
namespace f4m_142ba1ef0 {
// src: PC_PDB_2019 0x142a30340: fPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a30340 and its atexit
// destructor 0x142ba1ef0.
SettingT<GameSettingCollection> fPCBaseMagickaMult("fPCBaseMagickaMult", 0.5f);
}   // namespace f4m_142ba1ef0

// @f4 0x142ba1f30
namespace f4m_142ba1f30 {
// src: PC_PDB_2019 0x142a303b0: fPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a303b0 and its atexit
// destructor 0x142ba1f30.
SettingT<GameSettingCollection> fPCHealthLevelBonus("fPCHealthLevelBonus", 5.0f);
}   // namespace f4m_142ba1f30

// @f4 0x142ba1f70
namespace f4m_142ba1f70 {
// src: PC_PDB_2019 0x142a30420: fPainDelay. One definition, two functions: its dynamic initializer 0x142a30420 and its atexit
// destructor 0x142ba1f70.
SettingT<GameSettingCollection> fPainDelay("fPainDelay", 1.5f);
}   // namespace f4m_142ba1f70

// @f4 0x142ba1fb0
namespace f4m_142ba1fb0 {
// src: PC_PDB_2019 0x142a30490: fPartialPickAverage. One definition, two functions: its dynamic initializer 0x142a30490 and its atexit
// destructor 0x142ba1fb0.
SettingT<GameSettingCollection> fPartialPickAverage("fPartialPickAverage", 26.0f);
}   // namespace f4m_142ba1fb0

// @f4 0x142ba1ff0
namespace f4m_142ba1ff0 {
// src: PC_PDB_2019 0x142a30500: fPartialPickEasy. One definition, two functions: its dynamic initializer 0x142a30500 and its atexit
// destructor 0x142ba1ff0.
SettingT<GameSettingCollection> fPartialPickEasy("fPartialPickEasy", 26.0f);
}   // namespace f4m_142ba1ff0
