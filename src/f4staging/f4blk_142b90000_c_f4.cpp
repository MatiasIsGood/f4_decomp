// src/f4staging/f4blk_142b90000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b9c030
namespace f4m_142b9c030 {
// src: PC_PDB_2019 0x142a26130: fVATSTargetMaxNavmeshZOffsetAbove. One definition, two functions: its dynamic initializer 0x142a26130 and its atexit
// destructor 0x142b9c030.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetAbove("fVATSTargetMaxNavmeshZOffsetAbove", 200.0f);
}   // namespace f4m_142b9c030

// @f4 0x142b9c070
namespace f4m_142b9c070 {
// src: PC_PDB_2019 0x142a261a0: fVATSTargetMaxNavmeshZOffsetBelow. One definition, two functions: its dynamic initializer 0x142a261a0 and its atexit
// destructor 0x142b9c070.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetBelow("fVATSTargetMaxNavmeshZOffsetBelow", 30.0f);
}   // namespace f4m_142b9c070

// @f4 0x142b9c0b0
namespace f4m_142b9c0b0 {
// src: PC_PDB_2019 0x142a26210: fVATSThrownWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a26210 and its atexit
// destructor 0x142b9c0b0.
SettingT<GameSettingCollection> fVATSThrownWeaponRangeMult("fVATSThrownWeaponRangeMult", 2.0f);
}   // namespace f4m_142b9c0b0

// @f4 0x142b9c0f0
namespace f4m_142b9c0f0 {
// src: PC_PDB_2019 0x142a26280: fWeaponAccuracyConeOfFireNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26280 and its atexit
// destructor 0x142b9c0f0.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMax("fWeaponAccuracyConeOfFireNormalizationMax", 20.0f);
}   // namespace f4m_142b9c0f0

// @f4 0x142b9c130
namespace f4m_142b9c130 {
// src: PC_PDB_2019 0x142a262f0: fWeaponAccuracyConeOfFireNormalizationMin. One definition, two functions: its dynamic initializer 0x142a262f0 and its atexit
// destructor 0x142b9c130.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMin("fWeaponAccuracyConeOfFireNormalizationMin", 0.0f);
}   // namespace f4m_142b9c130

// @f4 0x142b9c170
namespace f4m_142b9c170 {
// src: PC_PDB_2019 0x142a26360: fWeaponAccuracyConeOfFireWeight. One definition, two functions: its dynamic initializer 0x142a26360 and its atexit
// destructor 0x142b9c170.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireWeight("fWeaponAccuracyConeOfFireWeight", 0.6f);
}   // namespace f4m_142b9c170

// @f4 0x142b9c1b0
namespace f4m_142b9c1b0 {
// src: PC_PDB_2019 0x142a263d0: fWeaponAccuracyFOVNormalizationMax. One definition, two functions: its dynamic initializer 0x142a263d0 and its atexit
// destructor 0x142b9c1b0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMax("fWeaponAccuracyFOVNormalizationMax", 12.0f);
}   // namespace f4m_142b9c1b0

// @f4 0x142b9c1f0
namespace f4m_142b9c1f0 {
// src: PC_PDB_2019 0x142a26440: fWeaponAccuracyFOVNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26440 and its atexit
// destructor 0x142b9c1f0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMin("fWeaponAccuracyFOVNormalizationMin", 0.0f);
}   // namespace f4m_142b9c1f0

// @f4 0x142b9c230
namespace f4m_142b9c230 {
// src: PC_PDB_2019 0x142a264b0: fWeaponAccuracyFOVWeight. One definition, two functions: its dynamic initializer 0x142a264b0 and its atexit
// destructor 0x142b9c230.
SettingT<GameSettingCollection> fWeaponAccuracyFOVWeight("fWeaponAccuracyFOVWeight", 0.4f);
}   // namespace f4m_142b9c230

// @f4 0x142b9c270
namespace f4m_142b9c270 {
// src: PC_PDB_2019 0x142a26520: fWeaponAccuracyRecoilNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26520 and its atexit
// destructor 0x142b9c270.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMax("fWeaponAccuracyRecoilNormalizationMax", 30.0f);
}   // namespace f4m_142b9c270

// @f4 0x142b9c2b0
namespace f4m_142b9c2b0 {
// src: PC_PDB_2019 0x142a26590: fWeaponAccuracyRecoilNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26590 and its atexit
// destructor 0x142b9c2b0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMin("fWeaponAccuracyRecoilNormalizationMin", 0.0f);
}   // namespace f4m_142b9c2b0

// @f4 0x142b9c2f0
namespace f4m_142b9c2f0 {
// src: PC_PDB_2019 0x142a26600: fWeaponAccuracyRecoilWeight. One definition, two functions: its dynamic initializer 0x142a26600 and its atexit
// destructor 0x142b9c2f0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilWeight("fWeaponAccuracyRecoilWeight", 0.2f);
}   // namespace f4m_142b9c2f0

// @f4 0x142b9c330
namespace f4m_142b9c330 {
// src: PC_PDB_2019 0x142a26670: fWeaponBashMax. One definition, two functions: its dynamic initializer 0x142a26670 and its atexit
// destructor 0x142b9c330.
SettingT<GameSettingCollection> fWeaponBashMax("fWeaponBashMax", 0.5f);
}   // namespace f4m_142b9c330

// @f4 0x142b9c370
namespace f4m_142b9c370 {
// src: PC_PDB_2019 0x142a266e0: fWeaponBashMin. One definition, two functions: its dynamic initializer 0x142a266e0 and its atexit
// destructor 0x142b9c370.
SettingT<GameSettingCollection> fWeaponBashMin("fWeaponBashMin", 0.1f);
}   // namespace f4m_142b9c370

// @f4 0x142b9c3b0
namespace f4m_142b9c3b0 {
// src: PC_PDB_2019 0x142a26750: fWeaponBashPCMax. One definition, two functions: its dynamic initializer 0x142a26750 and its atexit
// destructor 0x142b9c3b0.
SettingT<GameSettingCollection> fWeaponBashPCMax("fWeaponBashPCMax", 0.5f);
}   // namespace f4m_142b9c3b0

// @f4 0x142b9c3f0
namespace f4m_142b9c3f0 {
// src: PC_PDB_2019 0x142a267c0: fWeaponBashPCMin. One definition, two functions: its dynamic initializer 0x142a267c0 and its atexit
// destructor 0x142b9c3f0.
SettingT<GameSettingCollection> fWeaponBashPCMin("fWeaponBashPCMin", 0.1f);
}   // namespace f4m_142b9c3f0

// @f4 0x142b9c430
namespace f4m_142b9c430 {
// src: PC_PDB_2019 0x142a26830: fWeaponBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26830 and its atexit
// destructor 0x142b9c430.
SettingT<GameSettingCollection> fWeaponBashSkillUseBase("fWeaponBashSkillUseBase", 1.0f);
}   // namespace f4m_142b9c430

// @f4 0x142b9c470
namespace f4m_142b9c470 {
// src: PC_PDB_2019 0x142a268a0: fWeaponBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a268a0 and its atexit
// destructor 0x142b9c470.
SettingT<GameSettingCollection> fWeaponBashSkillUseMult("fWeaponBashSkillUseMult", 0.0f);
}   // namespace f4m_142b9c470

// @f4 0x142b9c4b0
namespace f4m_142b9c4b0 {
// src: PC_PDB_2019 0x142a26910: fWeaponBlockSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26910 and its atexit
// destructor 0x142b9c4b0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseBase("fWeaponBlockSkillUseBase", 0.0f);
}   // namespace f4m_142b9c4b0

// @f4 0x142b9c4f0
namespace f4m_142b9c4f0 {
// src: PC_PDB_2019 0x142a26980: fWeaponBlockSkillUseMult. One definition, two functions: its dynamic initializer 0x142a26980 and its atexit
// destructor 0x142b9c4f0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseMult("fWeaponBlockSkillUseMult", 1.0f);
}   // namespace f4m_142b9c4f0

// @f4 0x142b9c530
namespace f4m_142b9c530 {
// src: PC_PDB_2019 0x142a269f0: fWeaponClutterKnockBipedScale. One definition, two functions: its dynamic initializer 0x142a269f0 and its atexit
// destructor 0x142b9c530.
SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale("fWeaponClutterKnockBipedScale", 5.0f);
}   // namespace f4m_142b9c530

// @f4 0x142b9c570
namespace f4m_142b9c570 {
// src: PC_PDB_2019 0x142a26a60: fWeaponClutterKnockMaxWeaponMass. One definition, two functions: its dynamic initializer 0x142a26a60 and its atexit
// destructor 0x142b9c570.
SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass("fWeaponClutterKnockMaxWeaponMass", 5.0f);
}   // namespace f4m_142b9c570

// @f4 0x142b9c5b0
namespace f4m_142b9c5b0 {
// src: PC_PDB_2019 0x142a26ad0: fWeaponClutterKnockMinClutterMass. One definition, two functions: its dynamic initializer 0x142a26ad0 and its atexit
// destructor 0x142b9c5b0.
SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass("fWeaponClutterKnockMinClutterMass", 15.0f);
}   // namespace f4m_142b9c5b0

// @f4 0x142b9c5f0
namespace f4m_142b9c5f0 {
// src: PC_PDB_2019 0x142a26b40: fWeaponClutterKnockMult. One definition, two functions: its dynamic initializer 0x142a26b40 and its atexit
// destructor 0x142b9c5f0.
SettingT<GameSettingCollection> fWeaponClutterKnockMult("fWeaponClutterKnockMult", 750.0f);
}   // namespace f4m_142b9c5f0

// @f4 0x142b9c630
namespace f4m_142b9c630 {
// src: PC_PDB_2019 0x142a26bb0: fWeaponConditionJam10. One definition, two functions: its dynamic initializer 0x142a26bb0 and its atexit
// destructor 0x142b9c630.
SettingT<GameSettingCollection> fWeaponConditionJam10("fWeaponConditionJam10", 0.0f);
}   // namespace f4m_142b9c630

// @f4 0x142b9c670
namespace f4m_142b9c670 {
// src: PC_PDB_2019 0x142a26c20: fWeaponConditionJam1. One definition, two functions: its dynamic initializer 0x142a26c20 and its atexit
// destructor 0x142b9c670.
SettingT<GameSettingCollection> fWeaponConditionJam1("fWeaponConditionJam1", 0.4f);
}   // namespace f4m_142b9c670

// @f4 0x142b9c6b0
namespace f4m_142b9c6b0 {
// src: PC_PDB_2019 0x142a26c90: fWeaponConditionJam2. One definition, two functions: its dynamic initializer 0x142a26c90 and its atexit
// destructor 0x142b9c6b0.
SettingT<GameSettingCollection> fWeaponConditionJam2("fWeaponConditionJam2", 0.2f);
}   // namespace f4m_142b9c6b0

// @f4 0x142b9c6f0
namespace f4m_142b9c6f0 {
// src: PC_PDB_2019 0x142a26d00: fWeaponConditionJam3. One definition, two functions: its dynamic initializer 0x142a26d00 and its atexit
// destructor 0x142b9c6f0.
SettingT<GameSettingCollection> fWeaponConditionJam3("fWeaponConditionJam3", 0.1f);
}   // namespace f4m_142b9c6f0

// @f4 0x142b9c730
namespace f4m_142b9c730 {
// src: PC_PDB_2019 0x142a26d70: fWeaponConditionJam4. One definition, two functions: its dynamic initializer 0x142a26d70 and its atexit
// destructor 0x142b9c730.
SettingT<GameSettingCollection> fWeaponConditionJam4("fWeaponConditionJam4", 0.05f);
}   // namespace f4m_142b9c730

// @f4 0x142b9c770
namespace f4m_142b9c770 {
// src: PC_PDB_2019 0x142a26de0: fWeaponConditionJam5. One definition, two functions: its dynamic initializer 0x142a26de0 and its atexit
// destructor 0x142b9c770.
SettingT<GameSettingCollection> fWeaponConditionJam5("fWeaponConditionJam5", 0.0f);
}   // namespace f4m_142b9c770

// @f4 0x142b9c7b0
namespace f4m_142b9c7b0 {
// src: PC_PDB_2019 0x142a26e50: fWeaponConditionJam6. One definition, two functions: its dynamic initializer 0x142a26e50 and its atexit
// destructor 0x142b9c7b0.
SettingT<GameSettingCollection> fWeaponConditionJam6("fWeaponConditionJam6", 0.0f);
}   // namespace f4m_142b9c7b0

// @f4 0x142b9c7f0
namespace f4m_142b9c7f0 {
// src: PC_PDB_2019 0x142a26ec0: fWeaponConditionJam7. One definition, two functions: its dynamic initializer 0x142a26ec0 and its atexit
// destructor 0x142b9c7f0.
SettingT<GameSettingCollection> fWeaponConditionJam7("fWeaponConditionJam7", 0.0f);
}   // namespace f4m_142b9c7f0

// @f4 0x142b9c830
namespace f4m_142b9c830 {
// src: PC_PDB_2019 0x142a26f30: fWeaponConditionJam8. One definition, two functions: its dynamic initializer 0x142a26f30 and its atexit
// destructor 0x142b9c830.
SettingT<GameSettingCollection> fWeaponConditionJam8("fWeaponConditionJam8", 0.0f);
}   // namespace f4m_142b9c830

// @f4 0x142b9c870
namespace f4m_142b9c870 {
// src: PC_PDB_2019 0x142a26fa0: fWeaponConditionJam9. One definition, two functions: its dynamic initializer 0x142a26fa0 and its atexit
// destructor 0x142b9c870.
SettingT<GameSettingCollection> fWeaponConditionJam9("fWeaponConditionJam9", 0.0f);
}   // namespace f4m_142b9c870

// @f4 0x142b9c8b0
namespace f4m_142b9c8b0 {
// src: PC_PDB_2019 0x142a27010: fWeaponConditionRateOfFire10. One definition, two functions: its dynamic initializer 0x142a27010 and its atexit
// destructor 0x142b9c8b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire10("fWeaponConditionRateOfFire10", 1.0f);
}   // namespace f4m_142b9c8b0

// @f4 0x142b9c8f0
namespace f4m_142b9c8f0 {
// src: PC_PDB_2019 0x142a27080: fWeaponConditionRateOfFire1. One definition, two functions: its dynamic initializer 0x142a27080 and its atexit
// destructor 0x142b9c8f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire1("fWeaponConditionRateOfFire1", 0.5f);
}   // namespace f4m_142b9c8f0

// @f4 0x142b9c930
namespace f4m_142b9c930 {
// src: PC_PDB_2019 0x142a270f0: fWeaponConditionRateOfFire2. One definition, two functions: its dynamic initializer 0x142a270f0 and its atexit
// destructor 0x142b9c930.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire2("fWeaponConditionRateOfFire2", 0.55f);
}   // namespace f4m_142b9c930

// @f4 0x142b9c970
namespace f4m_142b9c970 {
// src: PC_PDB_2019 0x142a27160: fWeaponConditionRateOfFire3. One definition, two functions: its dynamic initializer 0x142a27160 and its atexit
// destructor 0x142b9c970.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire3("fWeaponConditionRateOfFire3", 0.6f);
}   // namespace f4m_142b9c970

// @f4 0x142b9c9b0
namespace f4m_142b9c9b0 {
// src: PC_PDB_2019 0x142a271d0: fWeaponConditionRateOfFire4. One definition, two functions: its dynamic initializer 0x142a271d0 and its atexit
// destructor 0x142b9c9b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire4("fWeaponConditionRateOfFire4", 0.65f);
}   // namespace f4m_142b9c9b0

// @f4 0x142b9c9f0
namespace f4m_142b9c9f0 {
// src: PC_PDB_2019 0x142a27240: fWeaponConditionRateOfFire5. One definition, two functions: its dynamic initializer 0x142a27240 and its atexit
// destructor 0x142b9c9f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire5("fWeaponConditionRateOfFire5", 0.7f);
}   // namespace f4m_142b9c9f0

// @f4 0x142b9ca30
namespace f4m_142b9ca30 {
// src: PC_PDB_2019 0x142a272b0: fWeaponConditionRateOfFire6. One definition, two functions: its dynamic initializer 0x142a272b0 and its atexit
// destructor 0x142b9ca30.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire6("fWeaponConditionRateOfFire6", 0.75f);
}   // namespace f4m_142b9ca30

// @f4 0x142b9ca70
namespace f4m_142b9ca70 {
// src: PC_PDB_2019 0x142a27320: fWeaponConditionRateOfFire7. One definition, two functions: its dynamic initializer 0x142a27320 and its atexit
// destructor 0x142b9ca70.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire7("fWeaponConditionRateOfFire7", 0.8f);
}   // namespace f4m_142b9ca70

// @f4 0x142b9cab0
namespace f4m_142b9cab0 {
// src: PC_PDB_2019 0x142a27390: fWeaponConditionRateOfFire8. One definition, two functions: its dynamic initializer 0x142a27390 and its atexit
// destructor 0x142b9cab0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire8("fWeaponConditionRateOfFire8", 0.85f);
}   // namespace f4m_142b9cab0

// @f4 0x142b9caf0
namespace f4m_142b9caf0 {
// src: PC_PDB_2019 0x142a27400: fWeaponConditionRateOfFire9. One definition, two functions: its dynamic initializer 0x142a27400 and its atexit
// destructor 0x142b9caf0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire9("fWeaponConditionRateOfFire9", 0.9f);
}   // namespace f4m_142b9caf0

// @f4 0x142b9cb30
namespace f4m_142b9cb30 {
// src: PC_PDB_2019 0x142a27470: fWeaponConditionReloadJam10. One definition, two functions: its dynamic initializer 0x142a27470 and its atexit
// destructor 0x142b9cb30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam10("fWeaponConditionReloadJam10", 0.0f);
}   // namespace f4m_142b9cb30

// @f4 0x142b9cb70
namespace f4m_142b9cb70 {
// src: PC_PDB_2019 0x142a274e0: fWeaponConditionReloadJam1. One definition, two functions: its dynamic initializer 0x142a274e0 and its atexit
// destructor 0x142b9cb70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam1("fWeaponConditionReloadJam1", 1.0f);
}   // namespace f4m_142b9cb70

// @f4 0x142b9cbb0
namespace f4m_142b9cbb0 {
// src: PC_PDB_2019 0x142a27550: fWeaponConditionReloadJam2. One definition, two functions: its dynamic initializer 0x142a27550 and its atexit
// destructor 0x142b9cbb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam2("fWeaponConditionReloadJam2", 0.75f);
}   // namespace f4m_142b9cbb0

// @f4 0x142b9cbf0
namespace f4m_142b9cbf0 {
// src: PC_PDB_2019 0x142a275c0: fWeaponConditionReloadJam3. One definition, two functions: its dynamic initializer 0x142a275c0 and its atexit
// destructor 0x142b9cbf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam3("fWeaponConditionReloadJam3", 0.5f);
}   // namespace f4m_142b9cbf0

// @f4 0x142b9cc30
namespace f4m_142b9cc30 {
// src: PC_PDB_2019 0x142a27630: fWeaponConditionReloadJam4. One definition, two functions: its dynamic initializer 0x142a27630 and its atexit
// destructor 0x142b9cc30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam4("fWeaponConditionReloadJam4", 0.25f);
}   // namespace f4m_142b9cc30

// @f4 0x142b9cc70
namespace f4m_142b9cc70 {
// src: PC_PDB_2019 0x142a276a0: fWeaponConditionReloadJam5. One definition, two functions: its dynamic initializer 0x142a276a0 and its atexit
// destructor 0x142b9cc70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam5("fWeaponConditionReloadJam5", 0.1f);
}   // namespace f4m_142b9cc70

// @f4 0x142b9ccb0
namespace f4m_142b9ccb0 {
// src: PC_PDB_2019 0x142a27710: fWeaponConditionReloadJam6. One definition, two functions: its dynamic initializer 0x142a27710 and its atexit
// destructor 0x142b9ccb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam6("fWeaponConditionReloadJam6", 0.0f);
}   // namespace f4m_142b9ccb0

// @f4 0x142b9ccf0
namespace f4m_142b9ccf0 {
// src: PC_PDB_2019 0x142a27780: fWeaponConditionReloadJam7. One definition, two functions: its dynamic initializer 0x142a27780 and its atexit
// destructor 0x142b9ccf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam7("fWeaponConditionReloadJam7", 0.0f);
}   // namespace f4m_142b9ccf0

// @f4 0x142b9cd30
namespace f4m_142b9cd30 {
// src: PC_PDB_2019 0x142a277f0: fWeaponConditionReloadJam8. One definition, two functions: its dynamic initializer 0x142a277f0 and its atexit
// destructor 0x142b9cd30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam8("fWeaponConditionReloadJam8", 0.0f);
}   // namespace f4m_142b9cd30

// @f4 0x142b9cd70
namespace f4m_142b9cd70 {
// src: PC_PDB_2019 0x142a27860: fWeaponConditionReloadJam9. One definition, two functions: its dynamic initializer 0x142a27860 and its atexit
// destructor 0x142b9cd70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam9("fWeaponConditionReloadJam9", 0.0f);
}   // namespace f4m_142b9cd70

// @f4 0x142b9cdb0
namespace f4m_142b9cdb0 {
// src: PC_PDB_2019 0x142a278d0: fWeaponConditionSpread10. One definition, two functions: its dynamic initializer 0x142a278d0 and its atexit
// destructor 0x142b9cdb0.
SettingT<GameSettingCollection> fWeaponConditionSpread10("fWeaponConditionSpread10", 0.0f);
}   // namespace f4m_142b9cdb0

// @f4 0x142b9cdf0
namespace f4m_142b9cdf0 {
// src: PC_PDB_2019 0x142a27940: fWeaponConditionSpread1. One definition, two functions: its dynamic initializer 0x142a27940 and its atexit
// destructor 0x142b9cdf0.
SettingT<GameSettingCollection> fWeaponConditionSpread1("fWeaponConditionSpread1", 1.0f);
}   // namespace f4m_142b9cdf0

// @f4 0x142b9ce30
namespace f4m_142b9ce30 {
// src: PC_PDB_2019 0x142a279b0: fWeaponConditionSpread2. One definition, two functions: its dynamic initializer 0x142a279b0 and its atexit
// destructor 0x142b9ce30.
SettingT<GameSettingCollection> fWeaponConditionSpread2("fWeaponConditionSpread2", 0.8f);
}   // namespace f4m_142b9ce30

// @f4 0x142b9ce70
namespace f4m_142b9ce70 {
// src: PC_PDB_2019 0x142a27a20: fWeaponConditionSpread3. One definition, two functions: its dynamic initializer 0x142a27a20 and its atexit
// destructor 0x142b9ce70.
SettingT<GameSettingCollection> fWeaponConditionSpread3("fWeaponConditionSpread3", 0.7f);
}   // namespace f4m_142b9ce70

// @f4 0x142b9ceb0
namespace f4m_142b9ceb0 {
// src: PC_PDB_2019 0x142a27a90: fWeaponConditionSpread4. One definition, two functions: its dynamic initializer 0x142a27a90 and its atexit
// destructor 0x142b9ceb0.
SettingT<GameSettingCollection> fWeaponConditionSpread4("fWeaponConditionSpread4", 0.6f);
}   // namespace f4m_142b9ceb0

// @f4 0x142b9cef0
namespace f4m_142b9cef0 {
// src: PC_PDB_2019 0x142a27b00: fWeaponConditionSpread5. One definition, two functions: its dynamic initializer 0x142a27b00 and its atexit
// destructor 0x142b9cef0.
SettingT<GameSettingCollection> fWeaponConditionSpread5("fWeaponConditionSpread5", 0.5f);
}   // namespace f4m_142b9cef0

// @f4 0x142b9cf30
namespace f4m_142b9cf30 {
// src: PC_PDB_2019 0x142a27b70: fWeaponConditionSpread6. One definition, two functions: its dynamic initializer 0x142a27b70 and its atexit
// destructor 0x142b9cf30.
SettingT<GameSettingCollection> fWeaponConditionSpread6("fWeaponConditionSpread6", 0.4f);
}   // namespace f4m_142b9cf30

// @f4 0x142b9cf70
namespace f4m_142b9cf70 {
// src: PC_PDB_2019 0x142a27be0: fWeaponConditionSpread7. One definition, two functions: its dynamic initializer 0x142a27be0 and its atexit
// destructor 0x142b9cf70.
SettingT<GameSettingCollection> fWeaponConditionSpread7("fWeaponConditionSpread7", 0.3f);
}   // namespace f4m_142b9cf70

// @f4 0x142b9cfb0
namespace f4m_142b9cfb0 {
// src: PC_PDB_2019 0x142a27c50: fWeaponConditionSpread8. One definition, two functions: its dynamic initializer 0x142a27c50 and its atexit
// destructor 0x142b9cfb0.
SettingT<GameSettingCollection> fWeaponConditionSpread8("fWeaponConditionSpread8", 0.2f);
}   // namespace f4m_142b9cfb0

// @f4 0x142b9cff0
namespace f4m_142b9cff0 {
// src: PC_PDB_2019 0x142a27cc0: fWeaponConditionSpread9. One definition, two functions: its dynamic initializer 0x142a27cc0 and its atexit
// destructor 0x142b9cff0.
SettingT<GameSettingCollection> fWeaponConditionSpread9("fWeaponConditionSpread9", 0.1f);
}   // namespace f4m_142b9cff0
