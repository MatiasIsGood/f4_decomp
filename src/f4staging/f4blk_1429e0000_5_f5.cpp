// src/f4staging/f4blk_1429e0000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e5040
namespace f4m_1429e5040 {
// src: PC_PDB_2019 0x1429e5040: fHealthRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e5040 and its atexit
// destructor 0x142b76c90.
SettingT<GameSettingCollection> fHealthRegenDelayMax("fHealthRegenDelayMax", 5.0f);
}   // namespace f4m_1429e5040

// @f4 0x1429e50b0
namespace f4m_1429e50b0 {
// src: PC_PDB_2019 0x1429e50b0: fIdleMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e50b0 and its atexit
// destructor 0x142b76cd0.
SettingT<GameSettingCollection> fIdleMarkerAngleTolerance("fIdleMarkerAngleTolerance", 1.0f);
}   // namespace f4m_1429e50b0

// @f4 0x1429e5120
namespace f4m_1429e5120 {
// src: PC_PDB_2019 0x1429e5120: fIntimidateConfidenceMultAverage. One definition, two functions: its dynamic initializer 0x1429e5120 and its atexit
// destructor 0x142b76d10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultAverage("fIntimidateConfidenceMultAverage", 1.0f);
}   // namespace f4m_1429e5120

// @f4 0x1429e5190
namespace f4m_1429e5190 {
// src: PC_PDB_2019 0x1429e5190: fIntimidateConfidenceMultBrave. One definition, two functions: its dynamic initializer 0x1429e5190 and its atexit
// destructor 0x142b76d50.
SettingT<GameSettingCollection> fIntimidateConfidenceMultBrave("fIntimidateConfidenceMultBrave", 1.5f);
}   // namespace f4m_1429e5190

// @f4 0x1429e5200
namespace f4m_1429e5200 {
// src: PC_PDB_2019 0x1429e5200: fIntimidateConfidenceMultCautious. One definition, two functions: its dynamic initializer 0x1429e5200 and its atexit
// destructor 0x142b76d90.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCautious("fIntimidateConfidenceMultCautious", 0.5f);
}   // namespace f4m_1429e5200

// @f4 0x1429e5270
namespace f4m_1429e5270 {
// src: PC_PDB_2019 0x1429e5270: fIntimidateConfidenceMultCowardly. One definition, two functions: its dynamic initializer 0x1429e5270 and its atexit
// destructor 0x142b76dd0.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCowardly("fIntimidateConfidenceMultCowardly", 0.0f);
}   // namespace f4m_1429e5270

// @f4 0x1429e52e0
namespace f4m_1429e52e0 {
// src: PC_PDB_2019 0x1429e52e0: fIntimidateConfidenceMultFoolhardy. One definition, two functions: its dynamic initializer 0x1429e52e0 and its atexit
// destructor 0x142b76e10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultFoolhardy("fIntimidateConfidenceMultFoolhardy", 100.0f);
}   // namespace f4m_1429e52e0

// @f4 0x1429e5350
namespace f4m_1429e5350 {
// src: PC_PDB_2019 0x1429e5350: fIntimidateSpeechcraftCurve. One definition, two functions: its dynamic initializer 0x1429e5350 and its atexit
// destructor 0x142b76e50.
SettingT<GameSettingCollection> fIntimidateSpeechcraftCurve("fIntimidateSpeechcraftCurve", 1.5f);
}   // namespace f4m_1429e5350

// @f4 0x1429e53c0
namespace f4m_1429e53c0 {
// src: PC_PDB_2019 0x1429e53c0: fJogInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e53c0 and its atexit
// destructor 0x142b76e90.
SettingT<GameSettingCollection> fJogInterpolationBetweenWalkAndRun("fJogInterpolationBetweenWalkAndRun", 0.5f);
}   // namespace f4m_1429e53c0

// @f4 0x1429e5430
namespace f4m_1429e5430 {
// src: PC_PDB_2019 0x1429e5430: fKarmaModKillingEvilActor. One definition, two functions: its dynamic initializer 0x1429e5430 and its atexit
// destructor 0x142b76ed0.
SettingT<GameSettingCollection> fKarmaModKillingEvilActor("fKarmaModKillingEvilActor", 1.0f);
}   // namespace f4m_1429e5430

// @f4 0x1429e54a0
namespace f4m_1429e54a0 {
// src: PC_PDB_2019 0x1429e54a0: fKarmaModMurderingNonEvilCreature. One definition, two functions: its dynamic initializer 0x1429e54a0 and its atexit
// destructor 0x142b76f10.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilCreature("fKarmaModMurderingNonEvilCreature", -25.0f);
}   // namespace f4m_1429e54a0

// @f4 0x1429e5510
namespace f4m_1429e5510 {
// src: PC_PDB_2019 0x1429e5510: fKarmaModMurderingNonEvilNPC. One definition, two functions: its dynamic initializer 0x1429e5510 and its atexit
// destructor 0x142b76f50.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilNPC("fKarmaModMurderingNonEvilNPC", -100.0f);
}   // namespace f4m_1429e5510

// @f4 0x1429e5580
namespace f4m_1429e5580 {
// src: PC_PDB_2019 0x1429e5580: fKarmaModStealing. One definition, two functions: its dynamic initializer 0x1429e5580 and its atexit
// destructor 0x142b76f90.
SettingT<GameSettingCollection> fKarmaModStealing("fKarmaModStealing", -5.0f);
}   // namespace f4m_1429e5580

// @f4 0x1429e55f0
namespace f4m_1429e55f0 {
// src: PC_PDB_2019 0x1429e55f0: fKillWitnessesTimerSetting. One definition, two functions: its dynamic initializer 0x1429e55f0 and its atexit
// destructor 0x142b76fd0.
SettingT<GameSettingCollection> fKillWitnessesTimerSetting("fKillWitnessesTimerSetting", 30.0f);
}   // namespace f4m_1429e55f0

// @f4 0x1429e5660
namespace f4m_1429e5660 {
// src: PC_PDB_2019 0x1429e5660: fLightLevelMuzzleFlashRadiusMax. One definition, two functions: its dynamic initializer 0x1429e5660 and its atexit
// destructor 0x142b77010.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMax("fLightLevelMuzzleFlashRadiusMax", 512.0f);
}   // namespace f4m_1429e5660

// @f4 0x1429e56d0
namespace f4m_1429e56d0 {
// src: PC_PDB_2019 0x1429e56d0: fLightLevelMuzzleFlashRadiusMin. One definition, two functions: its dynamic initializer 0x1429e56d0 and its atexit
// destructor 0x142b77050.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMin("fLightLevelMuzzleFlashRadiusMin", 0.0f);
}   // namespace f4m_1429e56d0

// @f4 0x1429e5740
namespace f4m_1429e5740 {
// src: PC_PDB_2019 0x1429e5740: fLightLevelMuzzleFlashRadiusMultMax. One definition, two functions: its dynamic initializer 0x1429e5740 and its atexit
// destructor 0x142b77090.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMax("fLightLevelMuzzleFlashRadiusMultMax", 1.0f);
}   // namespace f4m_1429e5740

// @f4 0x1429e57b0
namespace f4m_1429e57b0 {
// src: PC_PDB_2019 0x1429e57b0: fLightLevelMuzzleFlashRadiusMultMin. One definition, two functions: its dynamic initializer 0x1429e57b0 and its atexit
// destructor 0x142b770d0.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMin("fLightLevelMuzzleFlashRadiusMultMin", 0.0f);
}   // namespace f4m_1429e57b0

// @f4 0x1429e5820
namespace f4m_1429e5820 {
// src: PC_PDB_2019 0x1429e5820: fLightLevelMuzzleFlashTimeThreshold. One definition, two functions: its dynamic initializer 0x1429e5820 and its atexit
// destructor 0x142b77110.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashTimeThreshold("fLightLevelMuzzleFlashTimeThreshold", 1.5f);
}   // namespace f4m_1429e5820

// @f4 0x1429e5890
namespace f4m_1429e5890 {
// src: PC_PDB_2019 0x1429e5890: fLightRecalcTimer. One definition, two functions: its dynamic initializer 0x1429e5890 and its atexit
// destructor 0x142b77150.
SettingT<GameSettingCollection> fLightRecalcTimer("fLightRecalcTimer", 2.0f);
}   // namespace f4m_1429e5890

// @f4 0x1429e5900
namespace f4m_1429e5900 {
// src: PC_PDB_2019 0x1429e5900: fLightRecalcTimerPlayer. One definition, two functions: its dynamic initializer 0x1429e5900 and its atexit
// destructor 0x142b77190.
SettingT<GameSettingCollection> fLightRecalcTimerPlayer("fLightRecalcTimerPlayer", 0.5f);
}   // namespace f4m_1429e5900

// @f4 0x1429e5970
namespace f4m_1429e5970 {
// src: PC_PDB_2019 0x1429e5970: fLockLevelBase. One definition, two functions: its dynamic initializer 0x1429e5970 and its atexit
// destructor 0x142b771d0.
SettingT<GameSettingCollection> fLockLevelBase("fLockLevelBase", 0.0f);
}   // namespace f4m_1429e5970

// @f4 0x1429e59e0
namespace f4m_1429e59e0 {
// src: PC_PDB_2019 0x1429e59e0: fLockLevelMult. One definition, two functions: its dynamic initializer 0x1429e59e0 and its atexit
// destructor 0x142b77210.
SettingT<GameSettingCollection> fLockLevelMult("fLockLevelMult", -1.0f);
}   // namespace f4m_1429e59e0

// @f4 0x1429e5a50
namespace f4m_1429e5a50 {
// src: PC_PDB_2019 0x1429e5a50: fLockPickBreakBase. One definition, two functions: its dynamic initializer 0x1429e5a50 and its atexit
// destructor 0x142b77250.
SettingT<GameSettingCollection> fLockPickBreakBase("fLockPickBreakBase", 0.05f);
}   // namespace f4m_1429e5a50

// @f4 0x1429e5ac0
namespace f4m_1429e5ac0 {
// src: PC_PDB_2019 0x1429e5ac0: fLockPickBreakMult. One definition, two functions: its dynamic initializer 0x1429e5ac0 and its atexit
// destructor 0x142b77290.
SettingT<GameSettingCollection> fLockPickBreakMult("fLockPickBreakMult", -0.001f);
}   // namespace f4m_1429e5ac0

// @f4 0x1429e5b30
namespace f4m_1429e5b30 {
// src: PC_PDB_2019 0x1429e5b30: fLockPickQualityBase. One definition, two functions: its dynamic initializer 0x1429e5b30 and its atexit
// destructor 0x142b772d0.
SettingT<GameSettingCollection> fLockPickQualityBase("fLockPickQualityBase", 1.0f);
}   // namespace f4m_1429e5b30

// @f4 0x1429e5ba0
namespace f4m_1429e5ba0 {
// src: PC_PDB_2019 0x1429e5ba0: fLockPickQualityMult. One definition, two functions: its dynamic initializer 0x1429e5ba0 and its atexit
// destructor 0x142b77310.
SettingT<GameSettingCollection> fLockPickQualityMult("fLockPickQualityMult", 0.02f);
}   // namespace f4m_1429e5ba0

// @f4 0x1429e5c10
namespace f4m_1429e5c10 {
// src: PC_PDB_2019 0x1429e5c10: fLockTrapGoOffBase. One definition, two functions: its dynamic initializer 0x1429e5c10 and its atexit
// destructor 0x142b77350.
SettingT<GameSettingCollection> fLockTrapGoOffBase("fLockTrapGoOffBase", 0.02f);
}   // namespace f4m_1429e5c10

// @f4 0x1429e5c80
namespace f4m_1429e5c80 {
// src: PC_PDB_2019 0x1429e5c80: fLockTrapGoOffMult. One definition, two functions: its dynamic initializer 0x1429e5c80 and its atexit
// destructor 0x142b77390.
SettingT<GameSettingCollection> fLockTrapGoOffMult("fLockTrapGoOffMult", -0.002f);
}   // namespace f4m_1429e5c80

// @f4 0x1429e5d10
namespace f4m_1429e5d10 {
// src: PC_PDB_2019 0x1429e5d10: fMaxFurnitureApproachAngleToMaintainSpeed. One definition, two functions: its dynamic initializer 0x1429e5d10 and its atexit
// destructor 0x142b773d0.
SettingT<GameSettingCollection> fMaxFurnitureApproachAngleToMaintainSpeed("fMaxFurnitureApproachAngleToMaintainSpeed", 0.18f);
}   // namespace f4m_1429e5d10

// @f4 0x1429e5d80
namespace f4m_1429e5d80 {
// src: PC_PDB_2019 0x1429e5d80: fMaxFurnitureExitAngleToConsiderSmooth. One definition, two functions: its dynamic initializer 0x1429e5d80 and its atexit
// destructor 0x142b77410.
SettingT<GameSettingCollection> fMaxFurnitureExitAngleToConsiderSmooth("fMaxFurnitureExitAngleToConsiderSmooth", 0.7f);
}   // namespace f4m_1429e5d80

// @f4 0x1429e5df0
namespace f4m_1429e5df0 {
// src: PC_PDB_2019 0x1429e5df0: fMaxSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5df0 and its atexit
// destructor 0x142b77450.
SettingT<GameSettingCollection> fMaxSandboxRescanSeconds("fMaxSandboxRescanSeconds", 6.0f);
}   // namespace f4m_1429e5df0

// @f4 0x1429e5e60
namespace f4m_1429e5e60 {
// src: PC_PDB_2019 0x1429e5e60: fMinSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5e60 and its atexit
// destructor 0x142b77490.
SettingT<GameSettingCollection> fMinSandboxRescanSeconds("fMinSandboxRescanSeconds", 3.0f);
}   // namespace f4m_1429e5e60

// @f4 0x1429e5ed0
namespace f4m_1429e5ed0 {
// src: PC_PDB_2019 0x1429e5ed0: fMotionBlurIntensity. One definition, two functions: its dynamic initializer 0x1429e5ed0 and its atexit
// destructor 0x142b774d0.
SettingT<GameSettingCollection> fMotionBlurIntensity("fMotionBlurIntensity", 50.0f);
}   // namespace f4m_1429e5ed0

// @f4 0x1429e5f40
namespace f4m_1429e5f40 {
// src: PC_PDB_2019 0x1429e5f40: fMotionBlurMaxBlur. One definition, two functions: its dynamic initializer 0x1429e5f40 and its atexit
// destructor 0x142b77510.
SettingT<GameSettingCollection> fMotionBlurMaxBlur("fMotionBlurMaxBlur", 0.01f);
}   // namespace f4m_1429e5f40

// @f4 0x1429e5fb0
namespace f4m_1429e5fb0 {
// src: PC_PDB_2019 0x1429e5fb0: fMountedMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e5fb0 and its atexit
// destructor 0x142b77550.
SettingT<GameSettingCollection> fMountedMaxLookingDown("fMountedMaxLookingDown", 40.0f);
}   // namespace f4m_1429e5fb0
