// src/f4staging/f4blk_142a30000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a30030
namespace f4m_142a30030 {
// src: PC_PDB_2019 0x142a30030: fNecksUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a30030 and its atexit
// destructor 0x142ba1d30.
SettingT<GameSettingCollection> fNecksUnderwaterThreshold("fNeckUnderwaterThreshold", 0.875f);
}   // namespace f4m_142a30030

// @f4 0x142a300a0
namespace f4m_142a300a0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142ba1d70();
extern "C" uint8_t DAT_14372a840[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a300a0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_14372a840);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142ba1d70);
}
}   // namespace f4m_142a300a0

// @f4 0x142a30110
namespace f4m_142a30110 {
// src: PC_PDB_2019 0x142a30110: fObjectHitH2HReach. One definition, two functions: its dynamic initializer 0x142a30110 and its atexit
// destructor 0x142ba1db0.
SettingT<GameSettingCollection> fObjectHitH2HReach("fObjectHitH2HReach", 64.0f);
}   // namespace f4m_142a30110

// @f4 0x142a30180
namespace f4m_142a30180 {
// src: PC_PDB_2019 0x142a30180: fObjectHitTwoHandReach. One definition, two functions: its dynamic initializer 0x142a30180 and its atexit
// destructor 0x142ba1df0.
SettingT<GameSettingCollection> fObjectHitTwoHandReach("fObjectHitTwoHandReach", 112.0f);
}   // namespace f4m_142a30180

// @f4 0x142a30340
namespace f4m_142a30340 {
// src: PC_PDB_2019 0x142a30340: fPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a30340 and its atexit
// destructor 0x142ba1ef0.
SettingT<GameSettingCollection> fPCBaseMagickaMult("fPCBaseMagickaMult", 0.5f);
}   // namespace f4m_142a30340

// @f4 0x142a30420
namespace f4m_142a30420 {
// src: PC_PDB_2019 0x142a30420: fPainDelay. One definition, two functions: its dynamic initializer 0x142a30420 and its atexit
// destructor 0x142ba1f70.
SettingT<GameSettingCollection> fPainDelay("fPainDelay", 1.5f);
}   // namespace f4m_142a30420

// @f4 0x142a30570
namespace f4m_142a30570 {
// src: PC_PDB_2019 0x142a30570: fPartialPickHard. One definition, two functions: its dynamic initializer 0x142a30570 and its atexit
// destructor 0x142ba2030.
SettingT<GameSettingCollection> fPartialPickHard("fPartialPickHard", 26.0f);
}   // namespace f4m_142a30570

// @f4 0x142a305e0
namespace f4m_142a305e0 {
// src: PC_PDB_2019 0x142a305e0: fPartialPickVeryHard. One definition, two functions: its dynamic initializer 0x142a305e0 and its atexit
// destructor 0x142ba2070.
SettingT<GameSettingCollection> fPartialPickVeryHard("fPartialPickVeryHard", 26.0f);
}   // namespace f4m_142a305e0

// @f4 0x142a30650
namespace f4m_142a30650 {
// src: PC_PDB_2019 0x142a30650: fPerkComponentRadarCheckDistance. One definition, two functions: its dynamic initializer 0x142a30650 and its atexit
// destructor 0x142ba20b0.
SettingT<GameSettingCollection> fPerkComponentRadarCheckDistance("fPerkComponentRadarCheckDistance", 192.0f);
}   // namespace f4m_142a30650

// @f4 0x142a306c0
namespace f4m_142a306c0 {
// src: PC_PDB_2019 0x142a306c0: fPerkComponentRadarDeactivateDistance. One definition, two functions: its dynamic initializer 0x142a306c0 and its atexit
// destructor 0x142ba20f0.
SettingT<GameSettingCollection> fPerkComponentRadarDeactivateDistance("fPerkComponentRadarDeactivateDistance", 96.0f);
}   // namespace f4m_142a306c0

// @f4 0x142a30730
namespace f4m_142a30730 {
// src: PC_PDB_2019 0x142a30730: fPerkComponentRadarVATSBrightness. One definition, two functions: its dynamic initializer 0x142a30730 and its atexit
// destructor 0x142ba2130.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness("fPerkComponentRadarVATSBrightness", 0.33f);
}   // namespace f4m_142a30730

// @f4 0x142a307a0
namespace f4m_142a307a0 {
// src: PC_PDB_2019 0x142a307a0: fPerkComponentRadarVATSBurstAmount. One definition, two functions: its dynamic initializer 0x142a307a0 and its atexit
// destructor 0x142ba2170.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount("fPerkComponentRadarVATSBurstAmount", -1.5f);
}   // namespace f4m_142a307a0

// @f4 0x142a30810
namespace f4m_142a30810 {
// src: PC_PDB_2019 0x142a30810: fPerkHeavyArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30810 and its atexit
// destructor 0x142ba21b0.
SettingT<GameSettingCollection> fPerkHeavyArmorExpertSpeedMult("fPerkHeavyArmorExpertSpeedMult", 0.5f);
}   // namespace f4m_142a30810

// @f4 0x142a30880
namespace f4m_142a30880 {
// src: PC_PDB_2019 0x142a30880: fPerkHeavyArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30880 and its atexit
// destructor 0x142ba21f0.
SettingT<GameSettingCollection> fPerkHeavyArmorJourneymanDamageMult("fPerkHeavyArmorJourneymanDamageMult", 0.5f);
}   // namespace f4m_142a30880

// @f4 0x142a30960
namespace f4m_142a30960 {
// src: PC_PDB_2019 0x142a30960: fPerkHeavyArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30960 and its atexit
// destructor 0x142ba2270.
SettingT<GameSettingCollection> fPerkHeavyArmorNoviceDamageMult("fPerkHeavyArmorNoviceDamageMult", 1.5f);
}   // namespace f4m_142a30960

// @f4 0x142a309d0
namespace f4m_142a309d0 {
// src: PC_PDB_2019 0x142a309d0: fPerkHeavyArmorSinkGravityMult. One definition, two functions: its dynamic initializer 0x142a309d0 and its atexit
// destructor 0x142ba22b0.
SettingT<GameSettingCollection> fPerkHeavyArmorSinkGravityMult("fPerkHeavyArmorSinkGravityMult", 15.0f);
}   // namespace f4m_142a309d0

// @f4 0x142a30a40
namespace f4m_142a30a40 {
// src: PC_PDB_2019 0x142a30a40: fPerkLightArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30a40 and its atexit
// destructor 0x142ba22f0.
SettingT<GameSettingCollection> fPerkLightArmorExpertSpeedMult("fPerkLightArmorExpertSpeedMult", 0.0f);
}   // namespace f4m_142a30a40

// @f4 0x142a30ab0
namespace f4m_142a30ab0 {
// src: PC_PDB_2019 0x142a30ab0: fPerkLightArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30ab0 and its atexit
// destructor 0x142ba2330.
SettingT<GameSettingCollection> fPerkLightArmorJourneymanDamageMult("fPerkLightArmorJourneymanDamageMult", 0.5f);
}   // namespace f4m_142a30ab0

// @f4 0x142a30b20
namespace f4m_142a30b20 {
// src: PC_PDB_2019 0x142a30b20: fPerkLightArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30b20 and its atexit
// destructor 0x142ba2370.
SettingT<GameSettingCollection> fPerkLightArmorNoviceDamageMult("fPerkLightArmorNoviceDamageMult", 1.5f);
}   // namespace f4m_142a30b20

// @f4 0x142a30b90
namespace f4m_142a30b90 {
// src: PC_PDB_2019 0x142a30b90: fPersAdmireAggr. One definition, two functions: its dynamic initializer 0x142a30b90 and its atexit
// destructor 0x142ba23b0.
SettingT<GameSettingCollection> fPersAdmireAggr("fPersAdmireAggr", -5.0f);
}   // namespace f4m_142a30b90

// @f4 0x142a30c00
namespace f4m_142a30c00 {
// src: PC_PDB_2019 0x142a30c00: fPersAdmireConf. One definition, two functions: its dynamic initializer 0x142a30c00 and its atexit
// destructor 0x142ba23f0.
SettingT<GameSettingCollection> fPersAdmireConf("fPersAdmireConf", 1.0f);
}   // namespace f4m_142a30c00

// @f4 0x142a30c70
namespace f4m_142a30c70 {
// src: PC_PDB_2019 0x142a30c70: fPersAdmireEner. One definition, two functions: its dynamic initializer 0x142a30c70 and its atexit
// destructor 0x142ba2430.
SettingT<GameSettingCollection> fPersAdmireEner("fPersAdmireEner", -2.0f);
}   // namespace f4m_142a30c70

// @f4 0x142a30ce0
namespace f4m_142a30ce0 {
// src: PC_PDB_2019 0x142a30ce0: fPersAdmireIntel. One definition, two functions: its dynamic initializer 0x142a30ce0 and its atexit
// destructor 0x142ba2470.
SettingT<GameSettingCollection> fPersAdmireIntel("fPersAdmireIntel", -1.0f);
}   // namespace f4m_142a30ce0

// @f4 0x142a30d50
namespace f4m_142a30d50 {
// src: PC_PDB_2019 0x142a30d50: fPersAdmirePers. One definition, two functions: its dynamic initializer 0x142a30d50 and its atexit
// destructor 0x142ba24b0.
SettingT<GameSettingCollection> fPersAdmirePers("fPersAdmirePers", -1.0f);
}   // namespace f4m_142a30d50

// @f4 0x142a30f80
namespace f4m_142a30f80 {
// src: PC_PDB_2019 0x142a30f80: fPersBoastConf. One definition, two functions: its dynamic initializer 0x142a30f80 and its atexit
// destructor 0x142ba25f0.
SettingT<GameSettingCollection> fPersBoastConf("fPersBoastConf", -2.0f);
}   // namespace f4m_142a30f80
