// src/f4staging/f4blk_1429e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429eb000
namespace f4m_1429eb000 {
// src: PC_PDB_2019 0x1429eb000: iCrimeStealDontCareValue. One definition, two functions: its dynamic initializer 0x1429eb000 and its atexit
// destructor 0x142b7a410.
SettingT<GameSettingCollection> iCrimeStealDontCareValue("iCrimeStealDontCareValue", 3);
}   // namespace f4m_1429eb000

// @f4 0x1429eb060
namespace f4m_1429eb060 {
// src: PC_PDB_2019 0x1429eb060: iDetectEventLightLevelExterior. One definition, two functions: its dynamic initializer 0x1429eb060 and its atexit
// destructor 0x142b7a450.
SettingT<GameSettingCollection> iDetectEventLightLevelExterior("iDetectEventLightLevelExterior", 100);
}   // namespace f4m_1429eb060

// @f4 0x1429eb0c0
namespace f4m_1429eb0c0 {
// src: PC_PDB_2019 0x1429eb0c0: iDetectEventLightLevelInterior. One definition, two functions: its dynamic initializer 0x1429eb0c0 and its atexit
// destructor 0x142b7a490.
SettingT<GameSettingCollection> iDetectEventLightLevelInterior("iDetectEventLightLevelInterior", 100);
}   // namespace f4m_1429eb0c0

// @f4 0x1429eb120
namespace f4m_1429eb120 {
// src: PC_PDB_2019 0x1429eb120: iDetectionObjectVisibilityMax. One definition, two functions: its dynamic initializer 0x1429eb120 and its atexit
// destructor 0x142b7a4d0.
SettingT<GameSettingCollection> iDetectionObjectVisibilityMax("iDetectionObjectVisibilityMax", 3);
}   // namespace f4m_1429eb120

// @f4 0x1429eb180
namespace f4m_1429eb180 {
// src: PC_PDB_2019 0x1429eb180: iDispKaramMax. One definition, two functions: its dynamic initializer 0x1429eb180 and its atexit
// destructor 0x142b7a510.
SettingT<GameSettingCollection> iDispKaramMax("iDispKaramMax", 20);
}   // namespace f4m_1429eb180

// @f4 0x1429eb1e0
namespace f4m_1429eb1e0 {
// src: PC_PDB_2019 0x1429eb1e0: iDistancetoAttackedTarget. One definition, two functions: its dynamic initializer 0x1429eb1e0 and its atexit
// destructor 0x142b7a550.
SettingT<GameSettingCollection> iDistancetoAttackedTarget("iDistancetoAttackedTarget", 384);
}   // namespace f4m_1429eb1e0

// @f4 0x1429eb240
namespace f4m_1429eb240 {
// src: PC_PDB_2019 0x1429eb240: iFavorAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429eb240 and its atexit
// destructor 0x142b7a590.
SettingT<GameSettingCollection> iFavorAcquaintanceValue("iFavorAcquaintanceValue", 0);
}   // namespace f4m_1429eb240

// @f4 0x1429eb2a0
namespace f4m_1429eb2a0 {
// src: PC_PDB_2019 0x1429eb2a0: iFavorAllyValue. One definition, two functions: its dynamic initializer 0x1429eb2a0 and its atexit
// destructor 0x142b7a5d0.
SettingT<GameSettingCollection> iFavorAllyValue("iFavorAllyValue", 300);
}   // namespace f4m_1429eb2a0

// @f4 0x1429eb300
namespace f4m_1429eb300 {
// src: PC_PDB_2019 0x1429eb300: iFavorArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429eb300 and its atexit
// destructor 0x142b7a610.
SettingT<GameSettingCollection> iFavorArchnemesisValue("iFavorArchnemesisValue", 0);
}   // namespace f4m_1429eb300

// @f4 0x1429eb360
namespace f4m_1429eb360 {
// src: PC_PDB_2019 0x1429eb360: iFavorConfidantValue. One definition, two functions: its dynamic initializer 0x1429eb360 and its atexit
// destructor 0x142b7a650.
SettingT<GameSettingCollection> iFavorConfidantValue("iFavorConfidantValue", 200);
}   // namespace f4m_1429eb360

// @f4 0x1429eb3c0
namespace f4m_1429eb3c0 {
// src: PC_PDB_2019 0x1429eb3c0: iFavorEnemyValue. One definition, two functions: its dynamic initializer 0x1429eb3c0 and its atexit
// destructor 0x142b7a690.
SettingT<GameSettingCollection> iFavorEnemyValue("iFavorEnemyValue", 0);
}   // namespace f4m_1429eb3c0

// @f4 0x1429eb420
namespace f4m_1429eb420 {
// src: PC_PDB_2019 0x1429eb420: iFavorFoeValue. One definition, two functions: its dynamic initializer 0x1429eb420 and its atexit
// destructor 0x142b7a6d0.
SettingT<GameSettingCollection> iFavorFoeValue("iFavorFoeValue", 0);
}   // namespace f4m_1429eb420

// @f4 0x1429eb480
namespace f4m_1429eb480 {
// src: PC_PDB_2019 0x1429eb480: iFavorFriendValue. One definition, two functions: its dynamic initializer 0x1429eb480 and its atexit
// destructor 0x142b7a710.
SettingT<GameSettingCollection> iFavorFriendValue("iFavorFriendValue", 100);
}   // namespace f4m_1429eb480

// @f4 0x1429eb4e0
namespace f4m_1429eb4e0 {
// src: PC_PDB_2019 0x1429eb4e0: iFavorLoverValue. One definition, two functions: its dynamic initializer 0x1429eb4e0 and its atexit
// destructor 0x142b7a750.
SettingT<GameSettingCollection> iFavorLoverValue("iFavorLoverValue", 400);
}   // namespace f4m_1429eb4e0

// @f4 0x1429eb540
namespace f4m_1429eb540 {
// src: PC_PDB_2019 0x1429eb540: iFavorPointsRestore. One definition, two functions: its dynamic initializer 0x1429eb540 and its atexit
// destructor 0x142b7a790.
SettingT<GameSettingCollection> iFavorPointsRestore("iFavorPointsRestore", 4);
}   // namespace f4m_1429eb540

// @f4 0x1429eb5a0
namespace f4m_1429eb5a0 {
// src: PC_PDB_2019 0x1429eb5a0: iFavorRivalValue. One definition, two functions: its dynamic initializer 0x1429eb5a0 and its atexit
// destructor 0x142b7a7d0.
SettingT<GameSettingCollection> iFavorRivalValue("iFavorRivalValue", 0);
}   // namespace f4m_1429eb5a0

// @f4 0x1429eb600
namespace f4m_1429eb600 {
// src: PC_PDB_2019 0x1429eb600: iFriendHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb600 and its atexit
// destructor 0x142b7a810.
SettingT<GameSettingCollection> iFriendHitCombatAllowed("iFriendHitCombatAllowed", 3);
}   // namespace f4m_1429eb600

// @f4 0x1429eb660
namespace f4m_1429eb660 {
// src: PC_PDB_2019 0x1429eb660: iFriendHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb660 and its atexit
// destructor 0x142b7a850.
SettingT<GameSettingCollection> iFriendHitNonCombatAllowed("iFriendHitNonCombatAllowed", 0);
}   // namespace f4m_1429eb660

// @f4 0x1429eb6c0
namespace f4m_1429eb6c0 {
// src: PC_PDB_2019 0x1429eb6c0: iGuardWarnings. One definition, two functions: its dynamic initializer 0x1429eb6c0 and its atexit
// destructor 0x142b7a890.
SettingT<GameSettingCollection> iGuardWarnings("iGuardWarnings", 2);
}   // namespace f4m_1429eb6c0

// @f4 0x1429eb720
namespace f4m_1429eb720 {
// src: PC_PDB_2019 0x1429eb720: iKarmaMax. One definition, two functions: its dynamic initializer 0x1429eb720 and its atexit
// destructor 0x142b7a8d0.
SettingT<GameSettingCollection> iKarmaMax("iKarmaMax", 1000);
}   // namespace f4m_1429eb720

// @f4 0x1429eb780
namespace f4m_1429eb780 {
// src: PC_PDB_2019 0x1429eb780: iKarmaMin. One definition, two functions: its dynamic initializer 0x1429eb780 and its atexit
// destructor 0x142b7a910.
SettingT<GameSettingCollection> iKarmaMin("iKarmaMin", -1000);
}   // namespace f4m_1429eb780

// @f4 0x1429eb7e0
namespace f4m_1429eb7e0 {
// src: PC_PDB_2019 0x1429eb7e0: iLightLevelExteriorMod. One definition, two functions: its dynamic initializer 0x1429eb7e0 and its atexit
// destructor 0x142b7a950.
SettingT<GameSettingCollection> iLightLevelExteriorMod("iLightLevelExteriorMod", 0);
}   // namespace f4m_1429eb7e0

// @f4 0x1429eb840
namespace f4m_1429eb840 {
// src: PC_PDB_2019 0x1429eb840: iLightLevelInteriorMod. One definition, two functions: its dynamic initializer 0x1429eb840 and its atexit
// destructor 0x142b7a990.
SettingT<GameSettingCollection> iLightLevelInteriorMod("iLightLevelInteriorMod", 50);
}   // namespace f4m_1429eb840

// @f4 0x1429eb8a0
namespace f4m_1429eb8a0 {
// src: PC_PDB_2019 0x1429eb8a0: iLightLevelMax. One definition, two functions: its dynamic initializer 0x1429eb8a0 and its atexit
// destructor 0x142b7a9d0.
SettingT<GameSettingCollection> iLightLevelMax("iLightLevelMax", 300);
}   // namespace f4m_1429eb8a0

// @f4 0x1429eb900
namespace f4m_1429eb900 {
// src: PC_PDB_2019 0x1429eb900: iMoodFaceValue. One definition, two functions: its dynamic initializer 0x1429eb900 and its atexit
// destructor 0x142b7aa10.
SettingT<GameSettingCollection> iMoodFaceValue("iMoodFaceValue", 50);
}   // namespace f4m_1429eb900

// @f4 0x1429eb960
namespace f4m_1429eb960 {
// src: PC_PDB_2019 0x1429eb960: iNumberActorsAllowedToFollowPlayer. One definition, two functions: its dynamic initializer 0x1429eb960 and its atexit
// destructor 0x142b7aa50.
SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer("iNumberActorsAllowedToFollowPlayer", 6);
}   // namespace f4m_1429eb960

// @f4 0x1429eb9c0
namespace f4m_1429eb9c0 {
// src: PC_PDB_2019 0x1429eb9c0: iNumberActorsInCombatPlayer. One definition, two functions: its dynamic initializer 0x1429eb9c0 and its atexit
// destructor 0x142b7aa90.
SettingT<GameSettingCollection> iNumberActorsInCombatPlayer("iNumberActorsInCombatPlayer", 20);
}   // namespace f4m_1429eb9c0

// @f4 0x1429eba20
namespace f4m_1429eba20 {
// src: PC_PDB_2019 0x1429eba20: iNumberGuardsCrimeResponse. One definition, two functions: its dynamic initializer 0x1429eba20 and its atexit
// destructor 0x142b7aad0.
SettingT<GameSettingCollection> iNumberGuardsCrimeResponse("iNumberGuardsCrimeResponse", 4);
}   // namespace f4m_1429eba20

// @f4 0x1429eba80
namespace f4m_1429eba80 {
// src: PC_PDB_2019 0x1429eba80: iPickPocketWarnings. One definition, two functions: its dynamic initializer 0x1429eba80 and its atexit
// destructor 0x142b7ab10.
SettingT<GameSettingCollection> iPickPocketWarnings("iPickPocketWarnings", 2);
}   // namespace f4m_1429eba80

// @f4 0x1429ebae0
namespace f4m_1429ebae0 {
// src: PC_PDB_2019 0x1429ebae0: iRelationshipAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429ebae0 and its atexit
// destructor 0x142b7ab50.
SettingT<GameSettingCollection> iRelationshipAcquaintanceValue("iRelationshipAcquaintanceValue", 0);
}   // namespace f4m_1429ebae0

// @f4 0x1429ebb40
namespace f4m_1429ebb40 {
// src: PC_PDB_2019 0x1429ebb40: iRelationshipAllyValue. One definition, two functions: its dynamic initializer 0x1429ebb40 and its atexit
// destructor 0x142b7ab90.
SettingT<GameSettingCollection> iRelationshipAllyValue("iRelationshipAllyValue", 300);
}   // namespace f4m_1429ebb40

// @f4 0x1429ebba0
namespace f4m_1429ebba0 {
// src: PC_PDB_2019 0x1429ebba0: iRelationshipArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429ebba0 and its atexit
// destructor 0x142b7abd0.
SettingT<GameSettingCollection> iRelationshipArchnemesisValue("iRelationshipArchnemesisValue", -400);
}   // namespace f4m_1429ebba0

// @f4 0x1429ebc00
namespace f4m_1429ebc00 {
// src: PC_PDB_2019 0x1429ebc00: iRelationshipConfidantValue. One definition, two functions: its dynamic initializer 0x1429ebc00 and its atexit
// destructor 0x142b7ac10.
SettingT<GameSettingCollection> iRelationshipConfidantValue("iRelationshipConfidantValue", 200);
}   // namespace f4m_1429ebc00

// @f4 0x1429ebc60
namespace f4m_1429ebc60 {
// src: PC_PDB_2019 0x1429ebc60: iRelationshipEnemyValue. One definition, two functions: its dynamic initializer 0x1429ebc60 and its atexit
// destructor 0x142b7ac50.
SettingT<GameSettingCollection> iRelationshipEnemyValue("iRelationshipEnemyValue", -300);
}   // namespace f4m_1429ebc60

// @f4 0x1429ebcc0
namespace f4m_1429ebcc0 {
// src: PC_PDB_2019 0x1429ebcc0: iRelationshipFoeValue. One definition, two functions: its dynamic initializer 0x1429ebcc0 and its atexit
// destructor 0x142b7ac90.
SettingT<GameSettingCollection> iRelationshipFoeValue("iRelationshipFoeValue", -200);
}   // namespace f4m_1429ebcc0

// @f4 0x1429ebd20
namespace f4m_1429ebd20 {
// src: PC_PDB_2019 0x1429ebd20: iRelationshipFriendValue. One definition, two functions: its dynamic initializer 0x1429ebd20 and its atexit
// destructor 0x142b7acd0.
SettingT<GameSettingCollection> iRelationshipFriendValue("iRelationshipFriendValue", 100);
}   // namespace f4m_1429ebd20

// @f4 0x1429ebd80
namespace f4m_1429ebd80 {
// src: PC_PDB_2019 0x1429ebd80: iRelationshipLoverValue. One definition, two functions: its dynamic initializer 0x1429ebd80 and its atexit
// destructor 0x142b7ad10.
SettingT<GameSettingCollection> iRelationshipLoverValue("iRelationshipLoverValue", 400);
}   // namespace f4m_1429ebd80

// @f4 0x1429ebde0
namespace f4m_1429ebde0 {
// src: PC_PDB_2019 0x1429ebde0: iRelationshipRivalValue. One definition, two functions: its dynamic initializer 0x1429ebde0 and its atexit
// destructor 0x142b7ad50.
SettingT<GameSettingCollection> iRelationshipRivalValue("iRelationshipRivalValue", -100);
}   // namespace f4m_1429ebde0

// @f4 0x1429ebe40
namespace f4m_1429ebe40 {
// src: PC_PDB_2019 0x1429ebe40: iSecondsToSleepPerUpdate. One definition, two functions: its dynamic initializer 0x1429ebe40 and its atexit
// destructor 0x142b7ad90.
SettingT<GameSettingCollection> iSecondsToSleepPerUpdate("iSecondsToSleepPerUpdate", 900);
}   // namespace f4m_1429ebe40

// @f4 0x1429ebea0
namespace f4m_1429ebea0 {
// src: PC_PDB_2019 0x1429ebea0: iSkillPointsTagSkillMult. One definition, two functions: its dynamic initializer 0x1429ebea0 and its atexit
// destructor 0x142b7add0.
SettingT<GameSettingCollection> iSkillPointsTagSkillMult("iSkillPointsTagSkillMult", 1);
}   // namespace f4m_1429ebea0

// @f4 0x1429ebf00
namespace f4m_1429ebf00 {
// src: PC_PDB_2019 0x1429ebf00: iSneakSkillUseDistance. One definition, two functions: its dynamic initializer 0x1429ebf00 and its atexit
// destructor 0x142b7ae10.
SettingT<GameSettingCollection> iSneakSkillUseDistance("iSneakSkillUseDistance", 1000);
}   // namespace f4m_1429ebf00

// @f4 0x1429ebf60
namespace f4m_1429ebf60 {
// src: PC_PDB_2019 0x1429ebf60: iSoundLevelLoud. One definition, two functions: its dynamic initializer 0x1429ebf60 and its atexit
// destructor 0x142b7ae50.
SettingT<GameSettingCollection> iSoundLevelLoud("iSoundLevelLoud", 100);
}   // namespace f4m_1429ebf60

// @f4 0x1429ebfc0
namespace f4m_1429ebfc0 {
// src: PC_PDB_2019 0x1429ebfc0: iSoundLevelNormal. One definition, two functions: its dynamic initializer 0x1429ebfc0 and its atexit
// destructor 0x142b7ae90.
SettingT<GameSettingCollection> iSoundLevelNormal("iSoundLevelNormal", 50);
}   // namespace f4m_1429ebfc0
