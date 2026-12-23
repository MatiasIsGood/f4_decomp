// src/f4staging/f4blk_142a30000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a36000
namespace f4m_142a36000 {
// src: PC_PDB_2019 0x142a36000: iClassRogue. One definition, two functions: its dynamic initializer 0x142a36000 and its atexit
// destructor 0x142ba5470.
SettingT<GameSettingCollection> iClassRogue("iClassRogue", 145292);
}   // namespace f4m_142a36000

// @f4 0x142a36060
namespace f4m_142a36060 {
// src: PC_PDB_2019 0x142a36060: iClassScout. One definition, two functions: its dynamic initializer 0x142a36060 and its atexit
// destructor 0x142ba54b0.
SettingT<GameSettingCollection> iClassScout("iClassScout", 145290);
}   // namespace f4m_142a36060

// @f4 0x142a360c0
namespace f4m_142a360c0 {
// src: PC_PDB_2019 0x142a360c0: iClassSorcerer. One definition, two functions: its dynamic initializer 0x142a360c0 and its atexit
// destructor 0x142ba54f0.
SettingT<GameSettingCollection> iClassSorcerer("iClassSorcerer", 145324);
}   // namespace f4m_142a360c0

// @f4 0x142a36120
namespace f4m_142a36120 {
// src: PC_PDB_2019 0x142a36120: iClassSpellsword. One definition, two functions: its dynamic initializer 0x142a36120 and its atexit
// destructor 0x142ba5530.
SettingT<GameSettingCollection> iClassSpellsword("iClassSpellsword", 146439);
}   // namespace f4m_142a36120

// @f4 0x142a36180
namespace f4m_142a36180 {
// src: PC_PDB_2019 0x142a36180: iClassThief. One definition, two functions: its dynamic initializer 0x142a36180 and its atexit
// destructor 0x142ba5570.
SettingT<GameSettingCollection> iClassThief("iClassThief", 145295);
}   // namespace f4m_142a36180

// @f4 0x142a361e0
namespace f4m_142a361e0 {
// src: PC_PDB_2019 0x142a361e0: iClassWarrior. One definition, two functions: its dynamic initializer 0x142a361e0 and its atexit
// destructor 0x142ba55b0.
SettingT<GameSettingCollection> iClassWarrior("iClassWarrior", 145287);
}   // namespace f4m_142a361e0

// @f4 0x142a36240
namespace f4m_142a36240 {
// src: PC_PDB_2019 0x142a36240: iClassWitchhunter. One definition, two functions: its dynamic initializer 0x142a36240 and its atexit
// destructor 0x142ba55f0.
SettingT<GameSettingCollection> iClassWitchhunter("iClassWitchhunter", 145816);
}   // namespace f4m_142a36240

// @f4 0x142a362a0
namespace f4m_142a362a0 {
// src: PC_PDB_2019 0x142a362a0: iCrimeDaysInPrisonMod. One definition, two functions: its dynamic initializer 0x142a362a0 and its atexit
// destructor 0x142ba5630.
SettingT<GameSettingCollection> iCrimeDaysInPrisonMod("iCrimeDaysInPrisonMod", 100);
}   // namespace f4m_142a362a0

// @f4 0x142a36300
namespace f4m_142a36300 {
// src: PC_PDB_2019 0x142a36300: iCrimeGoldAttack. One definition, two functions: its dynamic initializer 0x142a36300 and its atexit
// destructor 0x142ba5670.
SettingT<GameSettingCollection> iCrimeGoldAttack("iCrimeGoldAttack", 40);
}   // namespace f4m_142a36300

// @f4 0x142a36360
namespace f4m_142a36360 {
// src: PC_PDB_2019 0x142a36360: iCrimeGoldEscape. One definition, two functions: its dynamic initializer 0x142a36360 and its atexit
// destructor 0x142ba56b0.
SettingT<GameSettingCollection> iCrimeGoldEscape("iCrimeGoldEscape", 100);
}   // namespace f4m_142a36360

// @f4 0x142a363c0
namespace f4m_142a363c0 {
// src: PC_PDB_2019 0x142a363c0: iCrimeGoldMinValue. One definition, two functions: its dynamic initializer 0x142a363c0 and its atexit
// destructor 0x142ba56f0.
SettingT<GameSettingCollection> iCrimeGoldMinValue("iCrimeGoldMinValue", 10);
}   // namespace f4m_142a363c0

// @f4 0x142a36420
namespace f4m_142a36420 {
// src: PC_PDB_2019 0x142a36420: iCrimeGoldMurder. One definition, two functions: its dynamic initializer 0x142a36420 and its atexit
// destructor 0x142ba5730.
SettingT<GameSettingCollection> iCrimeGoldMurder("iCrimeGoldMurder", 1000);
}   // namespace f4m_142a36420

// @f4 0x142a36480
namespace f4m_142a36480 {
// src: PC_PDB_2019 0x142a36480: iCrimeGoldPickpocket. One definition, two functions: its dynamic initializer 0x142a36480 and its atexit
// destructor 0x142ba5770.
SettingT<GameSettingCollection> iCrimeGoldPickpocket("iCrimeGoldPickpocket", 25);
}   // namespace f4m_142a36480

// @f4 0x142a364e0
namespace f4m_142a364e0 {
// src: PC_PDB_2019 0x142a364e0: iCrimeGoldStealHorse. One definition, two functions: its dynamic initializer 0x142a364e0 and its atexit
// destructor 0x142ba57b0.
SettingT<GameSettingCollection> iCrimeGoldStealHorse("iCrimeGoldStealHorse", 25);
}   // namespace f4m_142a364e0

// @f4 0x142a36540
namespace f4m_142a36540 {
// src: PC_PDB_2019 0x142a36540: iCrimeGoldTrespass. One definition, two functions: its dynamic initializer 0x142a36540 and its atexit
// destructor 0x142ba57f0.
SettingT<GameSettingCollection> iCrimeGoldTrespass("iCrimeGoldTrespass", 5);
}   // namespace f4m_142a36540

// @f4 0x142a365a0
namespace f4m_142a365a0 {
// src: PC_PDB_2019 0x142a365a0: iCrimeMaxNumberofDaysinJail. One definition, two functions: its dynamic initializer 0x142a365a0 and its atexit
// destructor 0x142ba5830.
SettingT<GameSettingCollection> iCrimeMaxNumberofDaysinJail("iCrimeMaxNumberofDaysinJail", 7);
}   // namespace f4m_142a365a0

// @f4 0x142a36600
namespace f4m_142a36600 {
// src: PC_PDB_2019 0x142a36600: iCrimeValueAttackValue. One definition, two functions: its dynamic initializer 0x142a36600 and its atexit
// destructor 0x142ba5870.
SettingT<GameSettingCollection> iCrimeValueAttackValue("iCrimeValueAttackValue", 100);
}   // namespace f4m_142a36600

// @f4 0x142a36660
namespace f4m_142a36660 {
// src: PC_PDB_2019 0x142a36660: iDeathDropWeaponChance. One definition, two functions: its dynamic initializer 0x142a36660 and its atexit
// destructor 0x142ba58b0.
SettingT<GameSettingCollection> iDeathDropWeaponChance("iDeathDropWeaponChance", 0);
}   // namespace f4m_142a36660

// @f4 0x142a366c0
namespace f4m_142a366c0 {
// src: PC_PDB_2019 0x142a366c0: iDialogueDispositionFriendValue. One definition, two functions: its dynamic initializer 0x142a366c0 and its atexit
// destructor 0x142ba58f0.
SettingT<GameSettingCollection> iDialogueDispositionFriendValue("iDialogueDispositionFriendValue", 50);
}   // namespace f4m_142a366c0

// @f4 0x142a36720
namespace f4m_142a36720 {
// src: PC_PDB_2019 0x142a36720: iFallLegDamageChance. One definition, two functions: its dynamic initializer 0x142a36720 and its atexit
// destructor 0x142ba5930.
SettingT<GameSettingCollection> iFallLegDamageChance("iFallLegDamageChance", 50);
}   // namespace f4m_142a36720

// @f4 0x142a36780
namespace f4m_142a36780 {
// src: PC_PDB_2019 0x142a36780: iFlyLandingPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a36780 and its atexit
// destructor 0x142ba5970.
SettingT<GameSettingCollection> iFlyLandingPreferredSpeed("iFlyLandingPreferredSpeed", 2);
}   // namespace f4m_142a36780

// @f4 0x142a367e0
namespace f4m_142a367e0 {
// src: PC_PDB_2019 0x142a367e0: iFlyMountedFastTravelPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a367e0 and its atexit
// destructor 0x142ba59b0.
SettingT<GameSettingCollection> iFlyMountedFastTravelPreferredSpeed("iFlyMountedFastTravelPreferredSpeed", 2);
}   // namespace f4m_142a367e0

// @f4 0x142a36840
namespace f4m_142a36840 {
// src: PC_PDB_2019 0x142a36840: iGameplayiSpeakingEmotionDeltaChange. One definition, two functions: its dynamic initializer 0x142a36840 and its atexit
// destructor 0x142ba59f0.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionDeltaChange("iGameplayiSpeakingEmotionDeltaChange", 10);
}   // namespace f4m_142a36840

// @f4 0x142a368a0
namespace f4m_142a368a0 {
// src: PC_PDB_2019 0x142a368a0: iGameplayiSpeakingEmotionListenValue. One definition, two functions: its dynamic initializer 0x142a368a0 and its atexit
// destructor 0x142ba5a30.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionListenValue("iGameplayiSpeakingEmotionListenValue", 50);
}   // namespace f4m_142a368a0

// @f4 0x142a36900
namespace f4m_142a36900 {
// src: PC_PDB_2019 0x142a36900: iHackingMaxWords. One definition, two functions: its dynamic initializer 0x142a36900 and its atexit
// destructor 0x142ba5a70.
SettingT<GameSettingCollection> iHackingMaxWords("iHackingMaxWords", 20);
}   // namespace f4m_142a36900

// @f4 0x142a36960
namespace f4m_142a36960 {
// src: PC_PDB_2019 0x142a36960: iHackingMinWords. One definition, two functions: its dynamic initializer 0x142a36960 and its atexit
// destructor 0x142ba5ab0.
SettingT<GameSettingCollection> iHackingMinWords("iHackingMinWords", 6);
}   // namespace f4m_142a36960

// @f4 0x142a369c0
namespace f4m_142a369c0 {
// src: PC_PDB_2019 0x142a369c0: iHorseTurnDegreesPerSecond. One definition, two functions: its dynamic initializer 0x142a369c0 and its atexit
// destructor 0x142ba5af0.
SettingT<GameSettingCollection> iHorseTurnDegreesPerSecond("iHorseTurnDegreesPerSecond", 45);
}   // namespace f4m_142a369c0

// @f4 0x142a36a20
namespace f4m_142a36a20 {
// src: PC_PDB_2019 0x142a36a20: iHorseTurnDegreesRampUpPerSecond. One definition, two functions: its dynamic initializer 0x142a36a20 and its atexit
// destructor 0x142ba5b30.
SettingT<GameSettingCollection> iHorseTurnDegreesRampUpPerSecond("iHorseTurnDegreesRampUpPerSecond", 80);
}   // namespace f4m_142a36a20

// @f4 0x142a36a80
namespace f4m_142a36a80 {
// src: PC_PDB_2019 0x142a36a80: iLowLevelNPCMaxLevel. One definition, two functions: its dynamic initializer 0x142a36a80 and its atexit
// destructor 0x142ba5b70.
SettingT<GameSettingCollection> iLowLevelNPCMaxLevel("iLowLevelNPCMaxLevel", 3);
}   // namespace f4m_142a36a80

// @f4 0x142a36ae0
namespace f4m_142a36ae0 {
// src: PC_PDB_2019 0x142a36ae0: iNPCBasePerLevelHealthMult. One definition, two functions: its dynamic initializer 0x142a36ae0 and its atexit
// destructor 0x142ba5bb0.
SettingT<GameSettingCollection> iNPCBasePerLevelHealthMult("iNPCBasePerLevelHealthMult", 4);
}   // namespace f4m_142a36ae0

// @f4 0x142a36b40
namespace f4m_142a36b40 {
// src: PC_PDB_2019 0x142a36b40: iNumExplosionDecalCDPoint. One definition, two functions: its dynamic initializer 0x142a36b40 and its atexit
// destructor 0x142ba5bf0.
SettingT<GameSettingCollection> iNumExplosionDecalCDPoint("iNumExplosionDecalCDPoint", 250);
}   // namespace f4m_142a36b40

// @f4 0x142a36ba0
namespace f4m_142a36ba0 {
// src: PC_PDB_2019 0x142a36ba0: iNumberActorsGoThroughLoadDoorInCombat. One definition, two functions: its dynamic initializer 0x142a36ba0 and its atexit
// destructor 0x142ba5c30.
SettingT<GameSettingCollection> iNumberActorsGoThroughLoadDoorInCombat("iNumberActorsGoThroughLoadDoorInCombat", 2);
}   // namespace f4m_142a36ba0

// @f4 0x142a36c00
namespace f4m_142a36c00 {
// src: PC_PDB_2019 0x142a36c00: iPCStartSpellSkillLevel. One definition, two functions: its dynamic initializer 0x142a36c00 and its atexit
// destructor 0x142ba5c70.
SettingT<GameSettingCollection> iPCStartSpellSkillLevel("iPCStartSpellSkillLevel", 30);
}   // namespace f4m_142a36c00

// @f4 0x142a36c60
namespace f4m_142a36c60 {
// src: PC_PDB_2019 0x142a36c60: iPerkHeavyArmorJumpSum. One definition, two functions: its dynamic initializer 0x142a36c60 and its atexit
// destructor 0x142ba5cb0.
SettingT<GameSettingCollection> iPerkHeavyArmorJumpSum("iPerkHeavyArmorJumpSum", 35);
}   // namespace f4m_142a36c60

// @f4 0x142a36cc0
namespace f4m_142a36cc0 {
// src: PC_PDB_2019 0x142a36cc0: iPerkHeavyArmorSinkSum. One definition, two functions: its dynamic initializer 0x142a36cc0 and its atexit
// destructor 0x142ba5cf0.
SettingT<GameSettingCollection> iPerkHeavyArmorSinkSum("iPerkHeavyArmorSinkSum", 35);
}   // namespace f4m_142a36cc0

// @f4 0x142a36d20
namespace f4m_142a36d20 {
// src: PC_PDB_2019 0x142a36d20: iPersuasionAngleMax. One definition, two functions: its dynamic initializer 0x142a36d20 and its atexit
// destructor 0x142ba5d30.
SettingT<GameSettingCollection> iPersuasionAngleMax("iPersuasionAngleMax", 90);
}   // namespace f4m_142a36d20

// @f4 0x142a36d80
namespace f4m_142a36d80 {
// src: PC_PDB_2019 0x142a36d80: iPersuasionAngleMin. One definition, two functions: its dynamic initializer 0x142a36d80 and its atexit
// destructor 0x142ba5d70.
SettingT<GameSettingCollection> iPersuasionAngleMin("iPersuasionAngleMin", 10);
}   // namespace f4m_142a36d80

// @f4 0x142a36de0
namespace f4m_142a36de0 {
// src: PC_PDB_2019 0x142a36de0: iPersuasionBribeCrime. One definition, two functions: its dynamic initializer 0x142a36de0 and its atexit
// destructor 0x142ba5db0.
SettingT<GameSettingCollection> iPersuasionBribeCrime("iPersuasionBribeCrime", 90);
}   // namespace f4m_142a36de0

// @f4 0x142a36e40
namespace f4m_142a36e40 {
// src: PC_PDB_2019 0x142a36e40: iPersuasionBribeGold. One definition, two functions: its dynamic initializer 0x142a36e40 and its atexit
// destructor 0x142ba5df0.
SettingT<GameSettingCollection> iPersuasionBribeGold("iPersuasionBribeGold", 10);
}   // namespace f4m_142a36e40

// @f4 0x142a36ea0
namespace f4m_142a36ea0 {
// src: PC_PDB_2019 0x142a36ea0: iPersuasionBribeRefuse. One definition, two functions: its dynamic initializer 0x142a36ea0 and its atexit
// destructor 0x142ba5e30.
SettingT<GameSettingCollection> iPersuasionBribeRefuse("iPersuasionBribeRefuse", 60);
}   // namespace f4m_142a36ea0

// @f4 0x142a36f00
namespace f4m_142a36f00 {
// src: PC_PDB_2019 0x142a36f00: iPersuasionBribeScale. One definition, two functions: its dynamic initializer 0x142a36f00 and its atexit
// destructor 0x142ba5e70.
SettingT<GameSettingCollection> iPersuasionBribeScale("iPersuasionBribeScale", 5);
}   // namespace f4m_142a36f00

// @f4 0x142a36f60
namespace f4m_142a36f60 {
// src: PC_PDB_2019 0x142a36f60: iPersuasionDemandDisposition. One definition, two functions: its dynamic initializer 0x142a36f60 and its atexit
// destructor 0x142ba5eb0.
SettingT<GameSettingCollection> iPersuasionDemandDisposition("iPersuasionDemandDisposition", -2);
}   // namespace f4m_142a36f60

// @f4 0x142a36fc0
namespace f4m_142a36fc0 {
// src: PC_PDB_2019 0x142a36fc0: iPersuasionDemandGold. One definition, two functions: its dynamic initializer 0x142a36fc0 and its atexit
// destructor 0x142ba5ef0.
SettingT<GameSettingCollection> iPersuasionDemandGold("iPersuasionDemandGold", 10);
}   // namespace f4m_142a36fc0
