// src/f4staging/f4blk_142ba0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ba4030
namespace f4m_142ba4030 {
// src: PC_PDB_2019 0x142a33db0: fSpeechCraftBase. One definition, two functions: its dynamic initializer 0x142a33db0 and its atexit
// destructor 0x142ba4030.
SettingT<GameSettingCollection> fSpeechCraftBase("fSpeechCraftBase", 100.0f);
}   // namespace f4m_142ba4030

// @f4 0x142ba4070
namespace f4m_142ba4070 {
// src: PC_PDB_2019 0x142a33e20: fSpeechCraftMult. One definition, two functions: its dynamic initializer 0x142a33e20 and its atexit
// destructor 0x142ba4070.
SettingT<GameSettingCollection> fSpeechCraftMult("fSpeechCraftMult", 1.0f);
}   // namespace f4m_142ba4070

// @f4 0x142ba40b0
namespace f4m_142ba40b0 {
// src: PC_PDB_2019 0x142a33e90: fSplashScale1. One definition, two functions: its dynamic initializer 0x142a33e90 and its atexit
// destructor 0x142ba40b0.
SettingT<GameSettingCollection> fSplashScale1("fSplashScale1", 1.0f);
}   // namespace f4m_142ba40b0

// @f4 0x142ba40f0
namespace f4m_142ba40f0 {
// src: PC_PDB_2019 0x142a33f00: fSplashScale2. One definition, two functions: its dynamic initializer 0x142a33f00 and its atexit
// destructor 0x142ba40f0.
SettingT<GameSettingCollection> fSplashScale2("fSplashScale2", 0.75f);
}   // namespace f4m_142ba40f0

// @f4 0x142ba4130
namespace f4m_142ba4130 {
// src: PC_PDB_2019 0x142a33f70: fSplashScale3. One definition, two functions: its dynamic initializer 0x142a33f70 and its atexit
// destructor 0x142ba4130.
SettingT<GameSettingCollection> fSplashScale3("fSplashScale3", 0.4f);
}   // namespace f4m_142ba4130

// @f4 0x142ba4170
namespace f4m_142ba4170 {
// src: PC_PDB_2019 0x142a33fe0: fSplashSoundHeavy. One definition, two functions: its dynamic initializer 0x142a33fe0 and its atexit
// destructor 0x142ba4170.
SettingT<GameSettingCollection> fSplashSoundHeavy("fSplashSoundHeavy", 50.0f);
}   // namespace f4m_142ba4170

// @f4 0x142ba41b0
namespace f4m_142ba41b0 {
// src: PC_PDB_2019 0x142a34050: fSplashSoundLight. One definition, two functions: its dynamic initializer 0x142a34050 and its atexit
// destructor 0x142ba41b0.
SettingT<GameSettingCollection> fSplashSoundLight("fSplashSoundLight", 5.0f);
}   // namespace f4m_142ba41b0

// @f4 0x142ba41f0
namespace f4m_142ba41f0 {
// src: PC_PDB_2019 0x142a340c0: fSplashSoundMedium. One definition, two functions: its dynamic initializer 0x142a340c0 and its atexit
// destructor 0x142ba41f0.
SettingT<GameSettingCollection> fSplashSoundMedium("fSplashSoundMedium", 25.0f);
}   // namespace f4m_142ba41f0

// @f4 0x142ba4230
namespace f4m_142ba4230 {
// src: PC_PDB_2019 0x142a34130: fSplashSoundOutMult. One definition, two functions: its dynamic initializer 0x142a34130 and its atexit
// destructor 0x142ba4230.
SettingT<GameSettingCollection> fSplashSoundOutMult("fSplashSoundOutMult", 0.5f);
}   // namespace f4m_142ba4230

// @f4 0x142ba4270
namespace f4m_142ba4270 {
// src: PC_PDB_2019 0x142a341a0: fSplashSoundTimer. One definition, two functions: its dynamic initializer 0x142a341a0 and its atexit
// destructor 0x142ba4270.
SettingT<GameSettingCollection> fSplashSoundTimer("fSplashSoundTimer", 0.25f);
}   // namespace f4m_142ba4270

// @f4 0x142ba42b0
namespace f4m_142ba42b0 {
// src: PC_PDB_2019 0x142a34210: fSplashSoundVelocityMult. One definition, two functions: its dynamic initializer 0x142a34210 and its atexit
// destructor 0x142ba42b0.
SettingT<GameSettingCollection> fSplashSoundVelocityMult("fSplashSoundVelocityMult", 0.05f);
}   // namespace f4m_142ba42b0

// @f4 0x142ba42f0
namespace f4m_142ba42f0 {
// src: PC_PDB_2019 0x142a34280: fSprintActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a34280 and its atexit
// destructor 0x142ba42f0.
SettingT<GameSettingCollection> fSprintActionPointsDrainMult("fSprintActionPointsDrainMult", 15.0f);
}   // namespace f4m_142ba42f0

// @f4 0x142ba4330
namespace f4m_142ba4330 {
// src: PC_PDB_2019 0x142a342f0: fSprintActionPointsEndBase. One definition, two functions: its dynamic initializer 0x142a342f0 and its atexit
// destructor 0x142ba4330.
SettingT<GameSettingCollection> fSprintActionPointsEndBase("fSprintActionPointsEndBase", 1.0f);
}   // namespace f4m_142ba4330

// @f4 0x142ba4370
namespace f4m_142ba4370 {
// src: PC_PDB_2019 0x142a34360: fSprintActionPointsEndMult. One definition, two functions: its dynamic initializer 0x142a34360 and its atexit
// destructor 0x142ba4370.
SettingT<GameSettingCollection> fSprintActionPointsEndMult("fSprintActionPointsEndMult", 0.0f);
}   // namespace f4m_142ba4370

// @f4 0x142ba43b0
namespace f4m_142ba43b0 {
// src: PC_PDB_2019 0x142a343d0: fSprintActionPointsWeightBase. One definition, two functions: its dynamic initializer 0x142a343d0 and its atexit
// destructor 0x142ba43b0.
SettingT<GameSettingCollection> fSprintActionPointsWeightBase("fSprintActionPointsWeightBase", 1.0f);
}   // namespace f4m_142ba43b0

// @f4 0x142ba43f0
namespace f4m_142ba43f0 {
// src: PC_PDB_2019 0x142a34440: fSprintActionPointsWeightMult. One definition, two functions: its dynamic initializer 0x142a34440 and its atexit
// destructor 0x142ba43f0.
SettingT<GameSettingCollection> fSprintActionPointsWeightMult("fSprintActionPointsWeightMult", 0.0f);
}   // namespace f4m_142ba43f0

// @f4 0x142ba4430
namespace f4m_142ba4430 {
// src: PC_PDB_2019 0x142a344b0: fSprintBatteryDrainRate. One definition, two functions: its dynamic initializer 0x142a344b0 and its atexit
// destructor 0x142ba4430.
SettingT<GameSettingCollection> fSprintBatteryDrainRate("fSprintBatteryDrainRate", 15.0f);
}   // namespace f4m_142ba4430

// @f4 0x142ba4470
namespace f4m_142ba4470 {
// src: PC_PDB_2019 0x142a34520: fSprintEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a34520 and its atexit
// destructor 0x142ba4470.
SettingT<GameSettingCollection> fSprintEncumbranceMult("fSprintEncumbranceMult", 1.0f);
}   // namespace f4m_142ba4470

// @f4 0x142ba44b0
namespace f4m_142ba44b0 {
// src: PC_PDB_2019 0x142a34590: fStatsHealthLevelMult. One definition, two functions: its dynamic initializer 0x142a34590 and its atexit
// destructor 0x142ba44b0.
SettingT<GameSettingCollection> fStatsHealthLevelMult("fStatsHealthLevelMult", 0.1f);
}   // namespace f4m_142ba44b0

// @f4 0x142ba44f0
namespace f4m_142ba44f0 {
// src: PC_PDB_2019 0x142a34600: fStatsHealthStartMult. One definition, two functions: its dynamic initializer 0x142a34600 and its atexit
// destructor 0x142ba44f0.
SettingT<GameSettingCollection> fStatsHealthStartMult("fStatsHealthStartMult", 0.5f);
}   // namespace f4m_142ba44f0

// @f4 0x142ba4530
namespace f4m_142ba4530 {
// src: PC_PDB_2019 0x142a34670: fSubmergedAngularDamping. One definition, two functions: its dynamic initializer 0x142a34670 and its atexit
// destructor 0x142ba4530.
SettingT<GameSettingCollection> fSubmergedAngularDamping("fSubmergedAngularDamping", 0.75f);
}   // namespace f4m_142ba4530

// @f4 0x142ba4570
namespace f4m_142ba4570 {
// src: PC_PDB_2019 0x142a346e0: fSubmergedLODDistance. One definition, two functions: its dynamic initializer 0x142a346e0 and its atexit
// destructor 0x142ba4570.
SettingT<GameSettingCollection> fSubmergedLODDistance("fSubmergedLODDistance", 384.0f);
}   // namespace f4m_142ba4570

// @f4 0x142ba45b0
namespace f4m_142ba45b0 {
// src: PC_PDB_2019 0x142a34750: fSubmergedLinearDampingH. One definition, two functions: its dynamic initializer 0x142a34750 and its atexit
// destructor 0x142ba45b0.
SettingT<GameSettingCollection> fSubmergedLinearDampingH("fSubmergedLinearDampingH", 2.0f);
}   // namespace f4m_142ba45b0

// @f4 0x142ba45f0
namespace f4m_142ba45f0 {
// src: PC_PDB_2019 0x142a347c0: fSubmergedLinearDampingV. One definition, two functions: its dynamic initializer 0x142a347c0 and its atexit
// destructor 0x142ba45f0.
SettingT<GameSettingCollection> fSubmergedLinearDampingV("fSubmergedLinearDampingV", 4.0f);
}   // namespace f4m_142ba45f0

// @f4 0x142ba4630
namespace f4m_142ba4630 {
// src: PC_PDB_2019 0x142a34830: fSubmergedMaxSpeed. One definition, two functions: its dynamic initializer 0x142a34830 and its atexit
// destructor 0x142ba4630.
SettingT<GameSettingCollection> fSubmergedMaxSpeed("fSubmergedMaxSpeed", 2.0f);
}   // namespace f4m_142ba4630

// @f4 0x142ba4670
namespace f4m_142ba4670 {
// src: PC_PDB_2019 0x142a348a0: fSubmergedMaxWaterDistance. One definition, two functions: its dynamic initializer 0x142a348a0 and its atexit
// destructor 0x142ba4670.
SettingT<GameSettingCollection> fSubmergedMaxWaterDistance("fSubmergedMaxWaterDistance", 48.0f);
}   // namespace f4m_142ba4670

// @f4 0x142ba46b0
namespace f4m_142ba46b0 {
// src: PC_PDB_2019 0x142a34910: fSweetSpotAverage. One definition, two functions: its dynamic initializer 0x142a34910 and its atexit
// destructor 0x142ba46b0.
SettingT<GameSettingCollection> fSweetSpotAverage("fSweetSpotAverage", 8.0f);
}   // namespace f4m_142ba46b0

// @f4 0x142ba46f0
namespace f4m_142ba46f0 {
// src: PC_PDB_2019 0x142a34980: fSweetSpotEasy. One definition, two functions: its dynamic initializer 0x142a34980 and its atexit
// destructor 0x142ba46f0.
SettingT<GameSettingCollection> fSweetSpotEasy("fSweetSpotEasy", 17.0f);
}   // namespace f4m_142ba46f0

// @f4 0x142ba4730
namespace f4m_142ba4730 {
// src: PC_PDB_2019 0x142a349f0: fSweetSpotHard. One definition, two functions: its dynamic initializer 0x142a349f0 and its atexit
// destructor 0x142ba4730.
SettingT<GameSettingCollection> fSweetSpotHard("fSweetSpotHard", 5.0f);
}   // namespace f4m_142ba4730

// @f4 0x142ba4770
namespace f4m_142ba4770 {
// src: PC_PDB_2019 0x142a34a60: fSweetSpotVeryHard. One definition, two functions: its dynamic initializer 0x142a34a60 and its atexit
// destructor 0x142ba4770.
SettingT<GameSettingCollection> fSweetSpotVeryHard("fSweetSpotVeryHard", 3.0f);
}   // namespace f4m_142ba4770

// @f4 0x142ba47b0
namespace f4m_142ba47b0 {
// src: PC_PDB_2019 0x142a34ad0: fTimerForPlayerFurnitureEnter. One definition, two functions: its dynamic initializer 0x142a34ad0 and its atexit
// destructor 0x142ba47b0.
SettingT<GameSettingCollection> fTimerForPlayerFurnitureEnter("fTimerForPlayerFurnitureEnter", 3.0f);
}   // namespace f4m_142ba47b0

// @f4 0x142ba47f0
namespace f4m_142ba47f0 {
// src: PC_PDB_2019 0x142a34b40: fTorchEvaluationTimer. One definition, two functions: its dynamic initializer 0x142a34b40 and its atexit
// destructor 0x142ba47f0.
SettingT<GameSettingCollection> fTorchEvaluationTimer("fTorchEvaluationTimer", 5.0f);
}   // namespace f4m_142ba47f0

// @f4 0x142ba4830
namespace f4m_142ba4830 {
// src: PC_PDB_2019 0x142a34bb0: fTorchLightLevelInterior. One definition, two functions: its dynamic initializer 0x142a34bb0 and its atexit
// destructor 0x142ba4830.
SettingT<GameSettingCollection> fTorchLightLevelInterior("fTorchLightLevelInterior", 40.0f);
}   // namespace f4m_142ba4830

// @f4 0x142ba4870
namespace f4m_142ba4870 {
// src: PC_PDB_2019 0x142a34c20: fTorchLightLevelMorning. One definition, two functions: its dynamic initializer 0x142a34c20 and its atexit
// destructor 0x142ba4870.
SettingT<GameSettingCollection> fTorchLightLevelMorning("fTorchLightLevelMorning", 0.6f);
}   // namespace f4m_142ba4870

// @f4 0x142ba48b0
namespace f4m_142ba48b0 {
// src: PC_PDB_2019 0x142a34c90: fTorchLightLevelNight. One definition, two functions: its dynamic initializer 0x142a34c90 and its atexit
// destructor 0x142ba48b0.
SettingT<GameSettingCollection> fTorchLightLevelNight("fTorchLightLevelNight", 1.2f);
}   // namespace f4m_142ba48b0

// @f4 0x142ba48f0
namespace f4m_142ba48f0 {
// src: PC_PDB_2019 0x142a34d00: fTrainingBaseCost. One definition, two functions: its dynamic initializer 0x142a34d00 and its atexit
// destructor 0x142ba48f0.
SettingT<GameSettingCollection> fTrainingBaseCost("fTrainingBaseCost", 50.0f);
}   // namespace f4m_142ba48f0

// @f4 0x142ba4930
namespace f4m_142ba4930 {
// src: PC_PDB_2019 0x142a34d70: fTrainingMultCost. One definition, two functions: its dynamic initializer 0x142a34d70 and its atexit
// destructor 0x142ba4930.
SettingT<GameSettingCollection> fTrainingMultCost("fTrainingMultCost", 2.0f);
}   // namespace f4m_142ba4930

// @f4 0x142ba4970
namespace f4m_142ba4970 {
// src: PC_PDB_2019 0x142a34de0: fTryTalkAnimationTimer. One definition, two functions: its dynamic initializer 0x142a34de0 and its atexit
// destructor 0x142ba4970.
SettingT<GameSettingCollection> fTryTalkAnimationTimer("fTryTalkAnimationTimer", 3.0f);
}   // namespace f4m_142ba4970

// @f4 0x142ba49b0
namespace f4m_142ba49b0 {
// src: PC_PDB_2019 0x142a34e50: fVATSCriticalChargeBase. One definition, two functions: its dynamic initializer 0x142a34e50 and its atexit
// destructor 0x142ba49b0.
SettingT<GameSettingCollection> fVATSCriticalChargeBase("fVATSCriticalChargeBase", 5.0f);
}   // namespace f4m_142ba49b0

// @f4 0x142ba49f0
namespace f4m_142ba49f0 {
// src: PC_PDB_2019 0x142a34ec0: fVATSCriticalChargeBonusMult. One definition, two functions: its dynamic initializer 0x142a34ec0 and its atexit
// destructor 0x142ba49f0.
SettingT<GameSettingCollection> fVATSCriticalChargeBonusMult("fVATSCriticalChargeBonusMult", 1.0f);
}   // namespace f4m_142ba49f0

// @f4 0x142ba4a30
namespace f4m_142ba4a30 {
// src: PC_PDB_2019 0x142a34f30: fVATSCriticalChargeMult. One definition, two functions: its dynamic initializer 0x142a34f30 and its atexit
// destructor 0x142ba4a30.
SettingT<GameSettingCollection> fVATSCriticalChargeMult("fVATSCriticalChargeMult", 1.5f);
}   // namespace f4m_142ba4a30

// @f4 0x142ba4a70
namespace f4m_142ba4a70 {
// src: PC_PDB_2019 0x142a34fa0: fVATSSmartCameraCheckHeightMin. One definition, two functions: its dynamic initializer 0x142a34fa0 and its atexit
// destructor 0x142ba4a70.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightMin("fVATSSmartCameraCheckHeightMin", 60.0f);
}   // namespace f4m_142ba4a70

// @f4 0x142ba4ab0
namespace f4m_142ba4ab0 {
// src: PC_PDB_2019 0x142a35010: fVATSSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a35010 and its atexit
// destructor 0x142ba4ab0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightOffset("fVATSSmartCameraCheckHeightOffset", -30.0f);
}   // namespace f4m_142ba4ab0

// @f4 0x142ba4af0
namespace f4m_142ba4af0 {
// src: PC_PDB_2019 0x142a35080: fVATSSmartCameraCheckStepCount. One definition, two functions: its dynamic initializer 0x142a35080 and its atexit
// destructor 0x142ba4af0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepCount("fVATSSmartCameraCheckStepCount", 5.0f);
}   // namespace f4m_142ba4af0

// @f4 0x142ba4b30
namespace f4m_142ba4b30 {
// src: PC_PDB_2019 0x142a350f0: fVATSSmartCameraCheckStepDistance. One definition, two functions: its dynamic initializer 0x142a350f0 and its atexit
// destructor 0x142ba4b30.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepDistance("fVATSSmartCameraCheckStepDistance", 128.0f);
}   // namespace f4m_142ba4b30

// @f4 0x142ba4b70
namespace f4m_142ba4b70 {
// src: PC_PDB_2019 0x142a35160: fValueofItemForNoOwnership. One definition, two functions: its dynamic initializer 0x142a35160 and its atexit
// destructor 0x142ba4b70.
SettingT<GameSettingCollection> fValueofItemForNoOwnership("fValueofItemForNoOwnership", 45.0f);
}   // namespace f4m_142ba4b70

// @f4 0x142ba4bb0
namespace f4m_142ba4bb0 {
// src: PC_PDB_2019 0x142a351d0: fXPDeathRewardHealthThreshold. One definition, two functions: its dynamic initializer 0x142a351d0 and its atexit
// destructor 0x142ba4bb0.
SettingT<GameSettingCollection> fXPDeathRewardHealthThreshold("fXPDeathRewardHealthThreshold", 0.75f);
}   // namespace f4m_142ba4bb0

// @f4 0x142ba4bf0
namespace f4m_142ba4bf0 {
// src: PC_PDB_2019 0x142a35240: fZKeyComplexHelperMinDistance. One definition, two functions: its dynamic initializer 0x142a35240 and its atexit
// destructor 0x142ba4bf0.
SettingT<GameSettingCollection> fZKeyComplexHelperMinDistance("fZKeyComplexHelperMinDistance", 6.0f);
}   // namespace f4m_142ba4bf0

// @f4 0x142ba4c30
namespace f4m_142ba4c30 {
// src: PC_PDB_2019 0x142a352b0: fZKeyComplexHelperScale. One definition, two functions: its dynamic initializer 0x142a352b0 and its atexit
// destructor 0x142ba4c30.
SettingT<GameSettingCollection> fZKeyComplexHelperScale("fZKeyComplexHelperScale", 2.0f);
}   // namespace f4m_142ba4c30

// @f4 0x142ba4c70
namespace f4m_142ba4c70 {
// src: PC_PDB_2019 0x142a35320: fZKeyComplexHelperWeightMax. One definition, two functions: its dynamic initializer 0x142a35320 and its atexit
// destructor 0x142ba4c70.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMax("fZKeyComplexHelperWeightMax", 100.0f);
}   // namespace f4m_142ba4c70

// @f4 0x142ba4cb0
namespace f4m_142ba4cb0 {
// src: PC_PDB_2019 0x142a35390: fZKeyComplexHelperWeightMin. One definition, two functions: its dynamic initializer 0x142a35390 and its atexit
// destructor 0x142ba4cb0.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMin("fZKeyComplexHelperWeightMin", 0.0f);
}   // namespace f4m_142ba4cb0

// @f4 0x142ba4cf0
namespace f4m_142ba4cf0 {
// src: PC_PDB_2019 0x142a35400: fZKeyHeavyWeight. One definition, two functions: its dynamic initializer 0x142a35400 and its atexit
// destructor 0x142ba4cf0.
SettingT<GameSettingCollection> fZKeyHeavyWeight("fZKeyHeavyWeight", 75.0f);
}   // namespace f4m_142ba4cf0

// @f4 0x142ba4d30
namespace f4m_142ba4d30 {
// src: PC_PDB_2019 0x142a35470: fZKeyMaxContactDistance. One definition, two functions: its dynamic initializer 0x142a35470 and its atexit
// destructor 0x142ba4d30.
SettingT<GameSettingCollection> fZKeyMaxContactDistance("fZKeyMaxContactDistance", 10.0f);
}   // namespace f4m_142ba4d30

// @f4 0x142ba4d70
namespace f4m_142ba4d70 {
// src: PC_PDB_2019 0x142a354e0: fZKeyMaxContactMassRatio. One definition, two functions: its dynamic initializer 0x142a354e0 and its atexit
// destructor 0x142ba4d70.
SettingT<GameSettingCollection> fZKeyMaxContactMassRatio("fZKeyMaxContactMassRatio", 4.0f);
}   // namespace f4m_142ba4d70

// @f4 0x142ba4db0
namespace f4m_142ba4db0 {
// src: PC_PDB_2019 0x142a35550: fZKeyMaxForce. One definition, two functions: its dynamic initializer 0x142a35550 and its atexit
// destructor 0x142ba4db0.
SettingT<GameSettingCollection> fZKeyMaxForce("fZKeyMaxForce", 250.0f);
}   // namespace f4m_142ba4db0

// @f4 0x142ba4df0
namespace f4m_142ba4df0 {
// src: PC_PDB_2019 0x142a355c0: fZKeyMaxForceScaleHigh. One definition, two functions: its dynamic initializer 0x142a355c0 and its atexit
// destructor 0x142ba4df0.
SettingT<GameSettingCollection> fZKeyMaxForceScaleHigh("fZKeyMaxForceScaleHigh", 1.0f);
}   // namespace f4m_142ba4df0

// @f4 0x142ba4e30
namespace f4m_142ba4e30 {
// src: PC_PDB_2019 0x142a35630: fZKeyMaxForceScaleLow. One definition, two functions: its dynamic initializer 0x142a35630 and its atexit
// destructor 0x142ba4e30.
SettingT<GameSettingCollection> fZKeyMaxForceScaleLow("fZKeyMaxForceScaleLow", 0.2f);
}   // namespace f4m_142ba4e30

// @f4 0x142ba4e70
namespace f4m_142ba4e70 {
// src: PC_PDB_2019 0x142a356a0: fZKeyMaxForceWeightHigh. One definition, two functions: its dynamic initializer 0x142a356a0 and its atexit
// destructor 0x142ba4e70.
SettingT<GameSettingCollection> fZKeyMaxForceWeightHigh("fZKeyMaxForceWeightHigh", 300.0f);
}   // namespace f4m_142ba4e70

// @f4 0x142ba4eb0
namespace f4m_142ba4eb0 {
// src: PC_PDB_2019 0x142a35710: fZKeyMaxForceWeightLow. One definition, two functions: its dynamic initializer 0x142a35710 and its atexit
// destructor 0x142ba4eb0.
SettingT<GameSettingCollection> fZKeyMaxForceWeightLow("fZKeyMaxForceWeightLow", 0.0f);
}   // namespace f4m_142ba4eb0

// @f4 0x142ba4ef0
namespace f4m_142ba4ef0 {
// src: PC_PDB_2019 0x142a35780: fZKeyObjectDamping. One definition, two functions: its dynamic initializer 0x142a35780 and its atexit
// destructor 0x142ba4ef0.
SettingT<GameSettingCollection> fZKeyObjectDamping("fZKeyObjectDamping", 0.75f);
}   // namespace f4m_142ba4ef0

// @f4 0x142ba4f30
namespace f4m_142ba4f30 {
// src: PC_PDB_2019 0x142a357f0: fZKeySpringDamping. One definition, two functions: its dynamic initializer 0x142a357f0 and its atexit
// destructor 0x142ba4f30.
SettingT<GameSettingCollection> fZKeySpringDamping("fZKeySpringDamping", 0.5f);
}   // namespace f4m_142ba4f30

// @f4 0x142ba4f70
namespace f4m_142ba4f70 {
// src: PC_PDB_2019 0x142a35860: fZKeySpringElasticity. One definition, two functions: its dynamic initializer 0x142a35860 and its atexit
// destructor 0x142ba4f70.
SettingT<GameSettingCollection> fZKeySpringElasticity("fZKeySpringElasticity", 0.2f);
}   // namespace f4m_142ba4f70

// @f4 0x142ba4fb0
namespace f4m_142ba4fb0 {
// src: PC_PDB_2019 0x142a358e0: iActivatePickLength. One definition, two functions: its dynamic initializer 0x142a358e0 and its atexit
// destructor 0x142ba4fb0.
SettingT<GameSettingCollection> iActivatePickLength("iActivatePickLength", 150);
}   // namespace f4m_142ba4fb0

// @f4 0x142ba4ff0
namespace f4m_142ba4ff0 {
// src: PC_PDB_2019 0x142a35940: iActorLuckSkillBase. One definition, two functions: its dynamic initializer 0x142a35940 and its atexit
// destructor 0x142ba4ff0.
SettingT<GameSettingCollection> iActorLuckSkillBase("iActorLuckSkillBase", -20);
}   // namespace f4m_142ba4ff0
