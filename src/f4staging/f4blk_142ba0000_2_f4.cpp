// src/f4staging/f4blk_142ba0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ba2030
namespace f4m_142ba2030 {
// src: PC_PDB_2019 0x142a30570: fPartialPickHard. One definition, two functions: its dynamic initializer 0x142a30570 and its atexit
// destructor 0x142ba2030.
SettingT<GameSettingCollection> fPartialPickHard("fPartialPickHard", 26.0f);
}   // namespace f4m_142ba2030

// @f4 0x142ba2070
namespace f4m_142ba2070 {
// src: PC_PDB_2019 0x142a305e0: fPartialPickVeryHard. One definition, two functions: its dynamic initializer 0x142a305e0 and its atexit
// destructor 0x142ba2070.
SettingT<GameSettingCollection> fPartialPickVeryHard("fPartialPickVeryHard", 26.0f);
}   // namespace f4m_142ba2070

// @f4 0x142ba20b0
namespace f4m_142ba20b0 {
// src: PC_PDB_2019 0x142a30650: fPerkComponentRadarCheckDistance. One definition, two functions: its dynamic initializer 0x142a30650 and its atexit
// destructor 0x142ba20b0.
SettingT<GameSettingCollection> fPerkComponentRadarCheckDistance("fPerkComponentRadarCheckDistance", 192.0f);
}   // namespace f4m_142ba20b0

// @f4 0x142ba20f0
namespace f4m_142ba20f0 {
// src: PC_PDB_2019 0x142a306c0: fPerkComponentRadarDeactivateDistance. One definition, two functions: its dynamic initializer 0x142a306c0 and its atexit
// destructor 0x142ba20f0.
SettingT<GameSettingCollection> fPerkComponentRadarDeactivateDistance("fPerkComponentRadarDeactivateDistance", 96.0f);
}   // namespace f4m_142ba20f0

// @f4 0x142ba2130
namespace f4m_142ba2130 {
// src: PC_PDB_2019 0x142a30730: fPerkComponentRadarVATSBrightness. One definition, two functions: its dynamic initializer 0x142a30730 and its atexit
// destructor 0x142ba2130.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness("fPerkComponentRadarVATSBrightness", 0.33f);
}   // namespace f4m_142ba2130

// @f4 0x142ba2170
namespace f4m_142ba2170 {
// src: PC_PDB_2019 0x142a307a0: fPerkComponentRadarVATSBurstAmount. One definition, two functions: its dynamic initializer 0x142a307a0 and its atexit
// destructor 0x142ba2170.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount("fPerkComponentRadarVATSBurstAmount", -1.5f);
}   // namespace f4m_142ba2170

// @f4 0x142ba21b0
namespace f4m_142ba21b0 {
// src: PC_PDB_2019 0x142a30810: fPerkHeavyArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30810 and its atexit
// destructor 0x142ba21b0.
SettingT<GameSettingCollection> fPerkHeavyArmorExpertSpeedMult("fPerkHeavyArmorExpertSpeedMult", 0.5f);
}   // namespace f4m_142ba21b0

// @f4 0x142ba21f0
namespace f4m_142ba21f0 {
// src: PC_PDB_2019 0x142a30880: fPerkHeavyArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30880 and its atexit
// destructor 0x142ba21f0.
SettingT<GameSettingCollection> fPerkHeavyArmorJourneymanDamageMult("fPerkHeavyArmorJourneymanDamageMult", 0.5f);
}   // namespace f4m_142ba21f0

// @f4 0x142ba2230
namespace f4m_142ba2230 {
// src: PC_PDB_2019 0x142a308f0: fPerkHeavyArmorMasterSpeedMult. One definition, two functions: its dynamic initializer 0x142a308f0 and its atexit
// destructor 0x142ba2230.
SettingT<GameSettingCollection> fPerkHeavyArmorMasterSpeedMult("fPerkHeavyArmorMasterSpeedMult", 0.0f);
}   // namespace f4m_142ba2230

// @f4 0x142ba2270
namespace f4m_142ba2270 {
// src: PC_PDB_2019 0x142a30960: fPerkHeavyArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30960 and its atexit
// destructor 0x142ba2270.
SettingT<GameSettingCollection> fPerkHeavyArmorNoviceDamageMult("fPerkHeavyArmorNoviceDamageMult", 1.5f);
}   // namespace f4m_142ba2270

// @f4 0x142ba22b0
namespace f4m_142ba22b0 {
// src: PC_PDB_2019 0x142a309d0: fPerkHeavyArmorSinkGravityMult. One definition, two functions: its dynamic initializer 0x142a309d0 and its atexit
// destructor 0x142ba22b0.
SettingT<GameSettingCollection> fPerkHeavyArmorSinkGravityMult("fPerkHeavyArmorSinkGravityMult", 15.0f);
}   // namespace f4m_142ba22b0

// @f4 0x142ba22f0
namespace f4m_142ba22f0 {
// src: PC_PDB_2019 0x142a30a40: fPerkLightArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30a40 and its atexit
// destructor 0x142ba22f0.
SettingT<GameSettingCollection> fPerkLightArmorExpertSpeedMult("fPerkLightArmorExpertSpeedMult", 0.0f);
}   // namespace f4m_142ba22f0

// @f4 0x142ba2330
namespace f4m_142ba2330 {
// src: PC_PDB_2019 0x142a30ab0: fPerkLightArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30ab0 and its atexit
// destructor 0x142ba2330.
SettingT<GameSettingCollection> fPerkLightArmorJourneymanDamageMult("fPerkLightArmorJourneymanDamageMult", 0.5f);
}   // namespace f4m_142ba2330

// @f4 0x142ba2370
namespace f4m_142ba2370 {
// src: PC_PDB_2019 0x142a30b20: fPerkLightArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30b20 and its atexit
// destructor 0x142ba2370.
SettingT<GameSettingCollection> fPerkLightArmorNoviceDamageMult("fPerkLightArmorNoviceDamageMult", 1.5f);
}   // namespace f4m_142ba2370

// @f4 0x142ba23b0
namespace f4m_142ba23b0 {
// src: PC_PDB_2019 0x142a30b90: fPersAdmireAggr. One definition, two functions: its dynamic initializer 0x142a30b90 and its atexit
// destructor 0x142ba23b0.
SettingT<GameSettingCollection> fPersAdmireAggr("fPersAdmireAggr", -5.0f);
}   // namespace f4m_142ba23b0

// @f4 0x142ba23f0
namespace f4m_142ba23f0 {
// src: PC_PDB_2019 0x142a30c00: fPersAdmireConf. One definition, two functions: its dynamic initializer 0x142a30c00 and its atexit
// destructor 0x142ba23f0.
SettingT<GameSettingCollection> fPersAdmireConf("fPersAdmireConf", 1.0f);
}   // namespace f4m_142ba23f0

// @f4 0x142ba2430
namespace f4m_142ba2430 {
// src: PC_PDB_2019 0x142a30c70: fPersAdmireEner. One definition, two functions: its dynamic initializer 0x142a30c70 and its atexit
// destructor 0x142ba2430.
SettingT<GameSettingCollection> fPersAdmireEner("fPersAdmireEner", -2.0f);
}   // namespace f4m_142ba2430

// @f4 0x142ba2470
namespace f4m_142ba2470 {
// src: PC_PDB_2019 0x142a30ce0: fPersAdmireIntel. One definition, two functions: its dynamic initializer 0x142a30ce0 and its atexit
// destructor 0x142ba2470.
SettingT<GameSettingCollection> fPersAdmireIntel("fPersAdmireIntel", -1.0f);
}   // namespace f4m_142ba2470

// @f4 0x142ba24b0
namespace f4m_142ba24b0 {
// src: PC_PDB_2019 0x142a30d50: fPersAdmirePers. One definition, two functions: its dynamic initializer 0x142a30d50 and its atexit
// destructor 0x142ba24b0.
SettingT<GameSettingCollection> fPersAdmirePers("fPersAdmirePers", -1.0f);
}   // namespace f4m_142ba24b0

// @f4 0x142ba24f0
namespace f4m_142ba24f0 {
// src: PC_PDB_2019 0x142a30dc0: fPersAdmireResp. One definition, two functions: its dynamic initializer 0x142a30dc0 and its atexit
// destructor 0x142ba24f0.
SettingT<GameSettingCollection> fPersAdmireResp("fPersAdmireResp", 2.0f);
}   // namespace f4m_142ba24f0

// @f4 0x142ba2530
namespace f4m_142ba2530 {
// src: PC_PDB_2019 0x142a30e30: fPersAdmireStre. One definition, two functions: its dynamic initializer 0x142a30e30 and its atexit
// destructor 0x142ba2530.
SettingT<GameSettingCollection> fPersAdmireStre("fPersAdmireStre", 1.0f);
}   // namespace f4m_142ba2530

// @f4 0x142ba2570
namespace f4m_142ba2570 {
// src: PC_PDB_2019 0x142a30ea0: fPersAdmireWillp. One definition, two functions: its dynamic initializer 0x142a30ea0 and its atexit
// destructor 0x142ba2570.
SettingT<GameSettingCollection> fPersAdmireWillp("fPersAdmireWillp", -2.0f);
}   // namespace f4m_142ba2570

// @f4 0x142ba25b0
namespace f4m_142ba25b0 {
// src: PC_PDB_2019 0x142a30f10: fPersBoastAggr. One definition, two functions: its dynamic initializer 0x142a30f10 and its atexit
// destructor 0x142ba25b0.
SettingT<GameSettingCollection> fPersBoastAggr("fPersBoastAggr", 10.0f);
}   // namespace f4m_142ba25b0

// @f4 0x142ba25f0
namespace f4m_142ba25f0 {
// src: PC_PDB_2019 0x142a30f80: fPersBoastConf. One definition, two functions: its dynamic initializer 0x142a30f80 and its atexit
// destructor 0x142ba25f0.
SettingT<GameSettingCollection> fPersBoastConf("fPersBoastConf", -2.0f);
}   // namespace f4m_142ba25f0

// @f4 0x142ba2630
namespace f4m_142ba2630 {
// src: PC_PDB_2019 0x142a30ff0: fPersBoastEner. One definition, two functions: its dynamic initializer 0x142a30ff0 and its atexit
// destructor 0x142ba2630.
SettingT<GameSettingCollection> fPersBoastEner("fPersBoastEner", -1.0f);
}   // namespace f4m_142ba2630

// @f4 0x142ba2670
namespace f4m_142ba2670 {
// src: PC_PDB_2019 0x142a31060: fPersBoastIntel. One definition, two functions: its dynamic initializer 0x142a31060 and its atexit
// destructor 0x142ba2670.
SettingT<GameSettingCollection> fPersBoastIntel("fPersBoastIntel", 2.0f);
}   // namespace f4m_142ba2670

// @f4 0x142ba26b0
namespace f4m_142ba26b0 {
// src: PC_PDB_2019 0x142a310d0: fPersBoastPers. One definition, two functions: its dynamic initializer 0x142a310d0 and its atexit
// destructor 0x142ba26b0.
SettingT<GameSettingCollection> fPersBoastPers("fPersBoastPers", -2.0f);
}   // namespace f4m_142ba26b0

// @f4 0x142ba26f0
namespace f4m_142ba26f0 {
// src: PC_PDB_2019 0x142a31140: fPersBoastResp. One definition, two functions: its dynamic initializer 0x142a31140 and its atexit
// destructor 0x142ba26f0.
SettingT<GameSettingCollection> fPersBoastResp("fPersBoastResp", 1.0f);
}   // namespace f4m_142ba26f0

// @f4 0x142ba2730
namespace f4m_142ba2730 {
// src: PC_PDB_2019 0x142a311b0: fPersBoastStre. One definition, two functions: its dynamic initializer 0x142a311b0 and its atexit
// destructor 0x142ba2730.
SettingT<GameSettingCollection> fPersBoastStre("fPersBoastStre", 1.0f);
}   // namespace f4m_142ba2730

// @f4 0x142ba2770
namespace f4m_142ba2770 {
// src: PC_PDB_2019 0x142a31220: fPersBoastWillp. One definition, two functions: its dynamic initializer 0x142a31220 and its atexit
// destructor 0x142ba2770.
SettingT<GameSettingCollection> fPersBoastWillp("fPersBoastWillp", -1.0f);
}   // namespace f4m_142ba2770

// @f4 0x142ba27b0
namespace f4m_142ba27b0 {
// src: PC_PDB_2019 0x142a31290: fPersBullyAggr. One definition, two functions: its dynamic initializer 0x142a31290 and its atexit
// destructor 0x142ba27b0.
SettingT<GameSettingCollection> fPersBullyAggr("fPersBullyAggr", -10.0f);
}   // namespace f4m_142ba27b0

// @f4 0x142ba27f0
namespace f4m_142ba27f0 {
// src: PC_PDB_2019 0x142a31300: fPersBullyConf. One definition, two functions: its dynamic initializer 0x142a31300 and its atexit
// destructor 0x142ba27f0.
SettingT<GameSettingCollection> fPersBullyConf("fPersBullyConf", 2.0f);
}   // namespace f4m_142ba27f0

// @f4 0x142ba2830
namespace f4m_142ba2830 {
// src: PC_PDB_2019 0x142a31370: fPersBullyEner. One definition, two functions: its dynamic initializer 0x142a31370 and its atexit
// destructor 0x142ba2830.
SettingT<GameSettingCollection> fPersBullyEner("fPersBullyEner", 1.0f);
}   // namespace f4m_142ba2830

// @f4 0x142ba2870
namespace f4m_142ba2870 {
// src: PC_PDB_2019 0x142a313e0: fPersBullyIntel. One definition, two functions: its dynamic initializer 0x142a313e0 and its atexit
// destructor 0x142ba2870.
SettingT<GameSettingCollection> fPersBullyIntel("fPersBullyIntel", -1.0f);
}   // namespace f4m_142ba2870

// @f4 0x142ba28b0
namespace f4m_142ba28b0 {
// src: PC_PDB_2019 0x142a31450: fPersBullyPers. One definition, two functions: its dynamic initializer 0x142a31450 and its atexit
// destructor 0x142ba28b0.
SettingT<GameSettingCollection> fPersBullyPers("fPersBullyPers", -2.0f);
}   // namespace f4m_142ba28b0

// @f4 0x142ba28f0
namespace f4m_142ba28f0 {
// src: PC_PDB_2019 0x142a314c0: fPersBullyResp. One definition, two functions: its dynamic initializer 0x142a314c0 and its atexit
// destructor 0x142ba28f0.
SettingT<GameSettingCollection> fPersBullyResp("fPersBullyResp", -1.0f);
}   // namespace f4m_142ba28f0

// @f4 0x142ba2930
namespace f4m_142ba2930 {
// src: PC_PDB_2019 0x142a31530: fPersBullyStre. One definition, two functions: its dynamic initializer 0x142a31530 and its atexit
// destructor 0x142ba2930.
SettingT<GameSettingCollection> fPersBullyStre("fPersBullyStre", 2.0f);
}   // namespace f4m_142ba2930

// @f4 0x142ba2970
namespace f4m_142ba2970 {
// src: PC_PDB_2019 0x142a315a0: fPersBullyWillp. One definition, two functions: its dynamic initializer 0x142a315a0 and its atexit
// destructor 0x142ba2970.
SettingT<GameSettingCollection> fPersBullyWillp("fPersBullyWillp", 1.0f);
}   // namespace f4m_142ba2970

// @f4 0x142ba29b0
namespace f4m_142ba29b0 {
// src: PC_PDB_2019 0x142a31610: fPersJokeAggr. One definition, two functions: its dynamic initializer 0x142a31610 and its atexit
// destructor 0x142ba29b0.
SettingT<GameSettingCollection> fPersJokeAggr("fPersJokeAggr", 5.0f);
}   // namespace f4m_142ba29b0

// @f4 0x142ba29f0
namespace f4m_142ba29f0 {
// src: PC_PDB_2019 0x142a31680: fPersJokeConf. One definition, two functions: its dynamic initializer 0x142a31680 and its atexit
// destructor 0x142ba29f0.
SettingT<GameSettingCollection> fPersJokeConf("fPersJokeConf", -1.0f);
}   // namespace f4m_142ba29f0

// @f4 0x142ba2a30
namespace f4m_142ba2a30 {
// src: PC_PDB_2019 0x142a316f0: fPersJokeEner. One definition, two functions: its dynamic initializer 0x142a316f0 and its atexit
// destructor 0x142ba2a30.
SettingT<GameSettingCollection> fPersJokeEner("fPersJokeEner", 2.0f);
}   // namespace f4m_142ba2a30

// @f4 0x142ba2a70
namespace f4m_142ba2a70 {
// src: PC_PDB_2019 0x142a31760: fPersJokeIntel. One definition, two functions: its dynamic initializer 0x142a31760 and its atexit
// destructor 0x142ba2a70.
SettingT<GameSettingCollection> fPersJokeIntel("fPersJokeIntel", -2.0f);
}   // namespace f4m_142ba2a70

// @f4 0x142ba2ab0
namespace f4m_142ba2ab0 {
// src: PC_PDB_2019 0x142a317d0: fPersJokePers. One definition, two functions: its dynamic initializer 0x142a317d0 and its atexit
// destructor 0x142ba2ab0.
SettingT<GameSettingCollection> fPersJokePers("fPersJokePers", 1.0f);
}   // namespace f4m_142ba2ab0

// @f4 0x142ba2af0
namespace f4m_142ba2af0 {
// src: PC_PDB_2019 0x142a31840: fPersJokeResp. One definition, two functions: its dynamic initializer 0x142a31840 and its atexit
// destructor 0x142ba2af0.
SettingT<GameSettingCollection> fPersJokeResp("fPersJokeResp", -2.0f);
}   // namespace f4m_142ba2af0

// @f4 0x142ba2b30
namespace f4m_142ba2b30 {
// src: PC_PDB_2019 0x142a318b0: fPersJokeStre. One definition, two functions: its dynamic initializer 0x142a318b0 and its atexit
// destructor 0x142ba2b30.
SettingT<GameSettingCollection> fPersJokeStre("fPersJokeStre", 1.0f);
}   // namespace f4m_142ba2b30

// @f4 0x142ba2b70
namespace f4m_142ba2b70 {
// src: PC_PDB_2019 0x142a31920: fPersJokeWillp. One definition, two functions: its dynamic initializer 0x142a31920 and its atexit
// destructor 0x142ba2b70.
SettingT<GameSettingCollection> fPersJokeWillp("fPersJokeWillp", 2.0f);
}   // namespace f4m_142ba2b70

// @f4 0x142ba2bb0
namespace f4m_142ba2bb0 {
// src: PC_PDB_2019 0x142a31990: fPersuasionAccuracyMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31990 and its atexit
// destructor 0x142ba2bb0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxDisposition("fPersuasionAccuracyMaxDisposition", 1.0f);
}   // namespace f4m_142ba2bb0

// @f4 0x142ba2bf0
namespace f4m_142ba2bf0 {
// src: PC_PDB_2019 0x142a31a00: fPersuasionAccuracyMaxSelect. One definition, two functions: its dynamic initializer 0x142a31a00 and its atexit
// destructor 0x142ba2bf0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxSelect("fPersuasionAccuracyMaxSelect", 100.0f);
}   // namespace f4m_142ba2bf0

// @f4 0x142ba2c30
namespace f4m_142ba2c30 {
// src: PC_PDB_2019 0x142a31a70: fPersuasionAccuracyMinDisposition. One definition, two functions: its dynamic initializer 0x142a31a70 and its atexit
// destructor 0x142ba2c30.
SettingT<GameSettingCollection> fPersuasionAccuracyMinDisposition("fPersuasionAccuracyMinDispostion", 0.05f);
}   // namespace f4m_142ba2c30

// @f4 0x142ba2c70
namespace f4m_142ba2c70 {
// src: PC_PDB_2019 0x142a31ae0: fPersuasionAccuracyMinSelect. One definition, two functions: its dynamic initializer 0x142a31ae0 and its atexit
// destructor 0x142ba2c70.
SettingT<GameSettingCollection> fPersuasionAccuracyMinSelect("fPersuasionAccuracyMinSelect", 0.0f);
}   // namespace f4m_142ba2c70

// @f4 0x142ba2cb0
namespace f4m_142ba2cb0 {
// src: PC_PDB_2019 0x142a31b50: fPersuasionBaseValueMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31b50 and its atexit
// destructor 0x142ba2cb0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxDisposition("fPersuasionBaseValueMaxDisposition", 5.0f);
}   // namespace f4m_142ba2cb0

// @f4 0x142ba2cf0
namespace f4m_142ba2cf0 {
// src: PC_PDB_2019 0x142a31bc0: fPersuasionBaseValueMaxSelect. One definition, two functions: its dynamic initializer 0x142a31bc0 and its atexit
// destructor 0x142ba2cf0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxSelect("fPersuasionBaseValueMaxSelect", 100.0f);
}   // namespace f4m_142ba2cf0

// @f4 0x142ba2d30
namespace f4m_142ba2d30 {
// src: PC_PDB_2019 0x142a31c30: fPersuasionBaseValueMinDisposition. One definition, two functions: its dynamic initializer 0x142a31c30 and its atexit
// destructor 0x142ba2d30.
SettingT<GameSettingCollection> fPersuasionBaseValueMinDisposition("fPersuasionBaseValueMinDispostion", 0.4f);
}   // namespace f4m_142ba2d30

// @f4 0x142ba2d70
namespace f4m_142ba2d70 {
// src: PC_PDB_2019 0x142a31ca0: fPersuasionBaseValueMinSelect. One definition, two functions: its dynamic initializer 0x142a31ca0 and its atexit
// destructor 0x142ba2d70.
SettingT<GameSettingCollection> fPersuasionBaseValueMinSelect("fPersuasionBaseValueMinSelect", 0.0f);
}   // namespace f4m_142ba2d70

// @f4 0x142ba2db0
namespace f4m_142ba2db0 {
// src: PC_PDB_2019 0x142a31d10: fPersuasionBaseValueShape. One definition, two functions: its dynamic initializer 0x142a31d10 and its atexit
// destructor 0x142ba2db0.
SettingT<GameSettingCollection> fPersuasionBaseValueShape("fPersuasionBaseValueShape", 14.5f);
}   // namespace f4m_142ba2db0

// @f4 0x142ba2df0
namespace f4m_142ba2df0 {
// src: PC_PDB_2019 0x142a31d80: fPersuasionMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31d80 and its atexit
// destructor 0x142ba2df0.
SettingT<GameSettingCollection> fPersuasionMaxDisposition("fPersuasionMaxDisposition", 50.0f);
}   // namespace f4m_142ba2df0

// @f4 0x142ba2e30
namespace f4m_142ba2e30 {
// src: PC_PDB_2019 0x142a31df0: fPersuasionMaxInput. One definition, two functions: its dynamic initializer 0x142a31df0 and its atexit
// destructor 0x142ba2e30.
SettingT<GameSettingCollection> fPersuasionMaxInput("fPersuasionMaxInput", 100.0f);
}   // namespace f4m_142ba2e30

// @f4 0x142ba2e70
namespace f4m_142ba2e70 {
// src: PC_PDB_2019 0x142a31e60: fPersuasionMaxSelect. One definition, two functions: its dynamic initializer 0x142a31e60 and its atexit
// destructor 0x142ba2e70.
SettingT<GameSettingCollection> fPersuasionMaxSelect("fPersuasionMaxSelect", 100.0f);
}   // namespace f4m_142ba2e70

// @f4 0x142ba2eb0
namespace f4m_142ba2eb0 {
// src: PC_PDB_2019 0x142a31ed0: fPersuasionMinDisposition. One definition, two functions: its dynamic initializer 0x142a31ed0 and its atexit
// destructor 0x142ba2eb0.
SettingT<GameSettingCollection> fPersuasionMinDisposition("fPersuasionMinDispostion", 5.0f);
}   // namespace f4m_142ba2eb0

// @f4 0x142ba2ef0
namespace f4m_142ba2ef0 {
// src: PC_PDB_2019 0x142a31f40: fPersuasionMinInput. One definition, two functions: its dynamic initializer 0x142a31f40 and its atexit
// destructor 0x142ba2ef0.
SettingT<GameSettingCollection> fPersuasionMinInput("fPersuasionMinInput", 0.0f);
}   // namespace f4m_142ba2ef0

// @f4 0x142ba2f30
namespace f4m_142ba2f30 {
// src: PC_PDB_2019 0x142a31fb0: fPersuasionMinPercentCircle. One definition, two functions: its dynamic initializer 0x142a31fb0 and its atexit
// destructor 0x142ba2f30.
SettingT<GameSettingCollection> fPersuasionMinPercentCircle("fPersuasionMinPercentCircle", 25.0f);
}   // namespace f4m_142ba2f30

// @f4 0x142ba2f70
namespace f4m_142ba2f70 {
// src: PC_PDB_2019 0x142a32020: fPersuasionMinSelect. One definition, two functions: its dynamic initializer 0x142a32020 and its atexit
// destructor 0x142ba2f70.
SettingT<GameSettingCollection> fPersuasionMinSelect("fPersuasionMinSelect", 0.0f);
}   // namespace f4m_142ba2f70

// @f4 0x142ba2fb0
namespace f4m_142ba2fb0 {
// src: PC_PDB_2019 0x142a32090: fPersuasionShape. One definition, two functions: its dynamic initializer 0x142a32090 and its atexit
// destructor 0x142ba2fb0.
SettingT<GameSettingCollection> fPersuasionShape("fPersuasionShape", 10.0f);
}   // namespace f4m_142ba2fb0

// @f4 0x142ba2ff0
namespace f4m_142ba2ff0 {
// src: PC_PDB_2019 0x142a32100: fPickpocketSkillUsesCurve. One definition, two functions: its dynamic initializer 0x142a32100 and its atexit
// destructor 0x142ba2ff0.
SettingT<GameSettingCollection> fPickpocketSkillUsesCurve("fPickpocketSkillUsesCurve", 1.0f);
}   // namespace f4m_142ba2ff0
