// src/f4staging/f4blk_1429e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ea580
namespace f4m_1429ea580 {
// src: PC_PDB_2019 0x1429ea580: iAIMaxSocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea580 and its atexit
// destructor 0x142b79d10.
SettingT<GameSettingCollection> iAIMaxSocialDistanceToTriggerEvent("iAIMaxSocialDistanceToTriggerEvent", 500);
}   // namespace f4m_1429ea580

// @f4 0x1429ea5e0
namespace f4m_1429ea5e0 {
// src: PC_PDB_2019 0x1429ea5e0: iAINumberActorsComplexScene. One definition, two functions: its dynamic initializer 0x1429ea5e0 and its atexit
// destructor 0x142b79d50.
SettingT<GameSettingCollection> iAINumberActorsComplexScene("iAINumberActorsComplexScene", 20);
}   // namespace f4m_1429ea5e0

// @f4 0x1429ea640
namespace f4m_1429ea640 {
// src: PC_PDB_2019 0x1429ea640: iAINumberDaysToStayAngryforCrime. One definition, two functions: its dynamic initializer 0x1429ea640 and its atexit
// destructor 0x142b79d90.
SettingT<GameSettingCollection> iAINumberDaysToStayAngryforCrime("iAINumberDaysToStayAngryforCrime", 1);
}   // namespace f4m_1429ea640

// @f4 0x1429ea6a0
namespace f4m_1429ea6a0 {
// src: PC_PDB_2019 0x1429ea6a0: iAINumberDaysToStayBribed. One definition, two functions: its dynamic initializer 0x1429ea6a0 and its atexit
// destructor 0x142b79dd0.
SettingT<GameSettingCollection> iAINumberDaysToStayBribed("iAINumberDaysToStayBribed", 1);
}   // namespace f4m_1429ea6a0

// @f4 0x1429ea700
namespace f4m_1429ea700 {
// src: PC_PDB_2019 0x1429ea700: iAINumberDaysToStayIntimidated. One definition, two functions: its dynamic initializer 0x1429ea700 and its atexit
// destructor 0x142b79e10.
SettingT<GameSettingCollection> iAINumberDaysToStayIntimidated("iAINumberDaysToStayIntimidated", 1);
}   // namespace f4m_1429ea700

// @f4 0x1429ea760
namespace f4m_1429ea760 {
// src: PC_PDB_2019 0x1429ea760: iAISocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea760 and its atexit
// destructor 0x142b79e50.
SettingT<GameSettingCollection> iAISocialDistanceToTriggerEvent("iAISocialDistanceToTriggerEvent", 90);
}   // namespace f4m_1429ea760

// @f4 0x1429ea7c0
namespace f4m_1429ea7c0 {
// src: PC_PDB_2019 0x1429ea7c0: iAIVoicefileFadeOut. One definition, two functions: its dynamic initializer 0x1429ea7c0 and its atexit
// destructor 0x142b79e90.
SettingT<GameSettingCollection> iAIVoicefileFadeOut("iAIVoicefileFadeOut", 1000);
}   // namespace f4m_1429ea7c0

// @f4 0x1429ea820
namespace f4m_1429ea820 {
// src: PC_PDB_2019 0x1429ea820: iActorIntelligenceHigh. One definition, two functions: its dynamic initializer 0x1429ea820 and its atexit
// destructor 0x142b79ed0.
SettingT<GameSettingCollection> iActorIntelligenceHigh("iActorIntelligenceHigh", 7);
}   // namespace f4m_1429ea820

// @f4 0x1429ea880
namespace f4m_1429ea880 {
// src: PC_PDB_2019 0x1429ea880: iActorIntelligenceModerate. One definition, two functions: its dynamic initializer 0x1429ea880 and its atexit
// destructor 0x142b79f10.
SettingT<GameSettingCollection> iActorIntelligenceModerate("iActorIntelligenceModerate", 3);
}   // namespace f4m_1429ea880

// @f4 0x1429ea8e0
namespace f4m_1429ea8e0 {
// src: PC_PDB_2019 0x1429ea8e0: iActorIntelligenceNone. One definition, two functions: its dynamic initializer 0x1429ea8e0 and its atexit
// destructor 0x142b79f50.
SettingT<GameSettingCollection> iActorIntelligenceNone("iActorIntelligenceNone", 0);
}   // namespace f4m_1429ea8e0

// @f4 0x1429ea940
namespace f4m_1429ea940 {
// src: PC_PDB_2019 0x1429ea940: iActorIntelligenceNormal. One definition, two functions: its dynamic initializer 0x1429ea940 and its atexit
// destructor 0x142b79f90.
SettingT<GameSettingCollection> iActorIntelligenceNormal("iActorIntelligenceNormal", 5);
}   // namespace f4m_1429ea940

// @f4 0x1429ea9a0
namespace f4m_1429ea9a0 {
// src: PC_PDB_2019 0x1429ea9a0: iActorKeepTurnDegree. One definition, two functions: its dynamic initializer 0x1429ea9a0 and its atexit
// destructor 0x142b79fd0.
SettingT<GameSettingCollection> iActorKeepTurnDegree("iActorKeepTurnDegree", 10);
}   // namespace f4m_1429ea9a0

// @f4 0x1429eaa00
namespace f4m_1429eaa00 {
// src: PC_PDB_2019 0x1429eaa00: iActorTorsoMaxRotation. One definition, two functions: its dynamic initializer 0x1429eaa00 and its atexit
// destructor 0x142b7a010.
SettingT<GameSettingCollection> iActorTorsoMaxRotation("iActorTorsoMaxRotation", 45);
}   // namespace f4m_1429eaa00

// @f4 0x1429eaa60
namespace f4m_1429eaa60 {
// src: PC_PDB_2019 0x1429eaa60: iAlertAgressionMin. One definition, two functions: its dynamic initializer 0x1429eaa60 and its atexit
// destructor 0x142b7a050.
SettingT<GameSettingCollection> iAlertAgressionMin("iAlertAgressionMin", 50);
}   // namespace f4m_1429eaa60

// @f4 0x1429eaac0
namespace f4m_1429eaac0 {
// src: PC_PDB_2019 0x1429eaac0: iAllyHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eaac0 and its atexit
// destructor 0x142b7a090.
SettingT<GameSettingCollection> iAllyHitCombatAllowed("iAllyHitCombatAllowed", 1000);
}   // namespace f4m_1429eaac0

// @f4 0x1429eab20
namespace f4m_1429eab20 {
// src: PC_PDB_2019 0x1429eab20: iAllyHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eab20 and its atexit
// destructor 0x142b7a0d0.
SettingT<GameSettingCollection> iAllyHitNonCombatAllowed("iAllyHitNonCombatAllowed", 3);
}   // namespace f4m_1429eab20

// @f4 0x1429eab80
namespace f4m_1429eab80 {
// src: PC_PDB_2019 0x1429eab80: iArrestOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eab80 and its atexit
// destructor 0x142b7a110.
SettingT<GameSettingCollection> iArrestOnSightNonViolent("iArrestOnSightNonViolent", 1000);
}   // namespace f4m_1429eab80

// @f4 0x1429eabe0
namespace f4m_1429eabe0 {
// src: PC_PDB_2019 0x1429eabe0: iArrestOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eabe0 and its atexit
// destructor 0x142b7a150.
SettingT<GameSettingCollection> iArrestOnSightViolent("iArrestOnSightViolent", 999);
}   // namespace f4m_1429eabe0

// @f4 0x1429eac40
namespace f4m_1429eac40 {
// src: PC_PDB_2019 0x1429eac40: iAttackOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eac40 and its atexit
// destructor 0x142b7a190.
SettingT<GameSettingCollection> iAttackOnSightNonViolent("iAttackOnSightNonViolent", 0);
}   // namespace f4m_1429eac40

// @f4 0x1429eaca0
namespace f4m_1429eaca0 {
// src: PC_PDB_2019 0x1429eaca0: iAttackOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eaca0 and its atexit
// destructor 0x142b7a1d0.
SettingT<GameSettingCollection> iAttackOnSightViolent("iAttackOnSightViolent", 2999);
}   // namespace f4m_1429eaca0

// @f4 0x1429ead00
namespace f4m_1429ead00 {
// src: PC_PDB_2019 0x1429ead00: iBoneLODDistMult. One definition, two functions: its dynamic initializer 0x1429ead00 and its atexit
// destructor 0x142b7a210.
SettingT<GameSettingCollection> iBoneLODDistMult("iBoneLODDistMult", 1000);
}   // namespace f4m_1429ead00

// @f4 0x1429ead60
namespace f4m_1429ead60 {
// src: PC_PDB_2019 0x1429ead60: iCombatCurrentTargetBonus. One definition, two functions: its dynamic initializer 0x1429ead60 and its atexit
// destructor 0x142b7a250.
SettingT<GameSettingCollection> iCombatCurrentTargetBonus("iCurrentTargetBonus", 50);
}   // namespace f4m_1429ead60

// @f4 0x1429eadc0
namespace f4m_1429eadc0 {
// src: PC_PDB_2019 0x1429eadc0: iCrimeAlarmLowRecDistance. One definition, two functions: its dynamic initializer 0x1429eadc0 and its atexit
// destructor 0x142b7a290.
SettingT<GameSettingCollection> iCrimeAlarmLowRecDistance("iCrimeAlarmLowRecDistance", 2000);
}   // namespace f4m_1429eadc0

// @f4 0x1429eae20
namespace f4m_1429eae20 {
// src: PC_PDB_2019 0x1429eae20: iCrimeAlarmRecDistance. One definition, two functions: its dynamic initializer 0x1429eae20 and its atexit
// destructor 0x142b7a2d0.
SettingT<GameSettingCollection> iCrimeAlarmRecDistance("iCrimeAlarmRecDistance", 4000);
}   // namespace f4m_1429eae20

// @f4 0x1429eae80
namespace f4m_1429eae80 {
// src: PC_PDB_2019 0x1429eae80: iCrimeCommentNumber. One definition, two functions: its dynamic initializer 0x1429eae80 and its atexit
// destructor 0x142b7a310.
SettingT<GameSettingCollection> iCrimeCommentNumber("iCrimeCommentNumber", 2);
}   // namespace f4m_1429eae80

// @f4 0x1429eaee0
namespace f4m_1429eaee0 {
// src: PC_PDB_2019 0x1429eaee0: iCrimeEnemyCoolDownTimer. One definition, two functions: its dynamic initializer 0x1429eaee0 and its atexit
// destructor 0x142b7a350.
SettingT<GameSettingCollection> iCrimeEnemyCoolDownTimer("iCrimeEnemyCoolDownTimer", 24);
}   // namespace f4m_1429eaee0

// @f4 0x1429eaf40
namespace f4m_1429eaf40 {
// src: PC_PDB_2019 0x1429eaf40: iCrimeFavorBaseValue. One definition, two functions: its dynamic initializer 0x1429eaf40 and its atexit
// destructor 0x142b7a390.
SettingT<GameSettingCollection> iCrimeFavorBaseValue("iCrimeFavorBaseValue", 0);
}   // namespace f4m_1429eaf40

// @f4 0x1429eafa0
namespace f4m_1429eafa0 {
// src: PC_PDB_2019 0x1429eafa0: iCrimeRegardBaseValue. One definition, two functions: its dynamic initializer 0x1429eafa0 and its atexit
// destructor 0x142b7a3d0.
SettingT<GameSettingCollection> iCrimeRegardBaseValue("iCrimeRegardBaseValue", 0);
}   // namespace f4m_1429eafa0
