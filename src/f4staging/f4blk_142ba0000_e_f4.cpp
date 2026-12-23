// src/f4staging/f4blk_142ba0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bae030
namespace f4m_142bae030 {
// src: PC_PDB_2019 0x142a457b0: sFastTravelNoTravelHealthDamage. One definition, two functions: its dynamic initializer 0x142a457b0 and its atexit
// destructor 0x142bae030.
SettingT<GameSettingCollection> sFastTravelNoTravelHealthDamage("sFastTravelNoTravelHealthDamage", "You can't fast travel while taking health damage");
}   // namespace f4m_142bae030

// @f4 0x142bae070
namespace f4m_142bae070 {
// src: PC_PDB_2019 0x142a45810: sFatigueWarningString. One definition, two functions: its dynamic initializer 0x142a45810 and its atexit
// destructor 0x142bae070.
SettingT<GameSettingCollection> sFatigueWarningString("sFatigueWarningString", "+FATIGUE");
}   // namespace f4m_142bae070

// @f4 0x142bae0b0
namespace f4m_142bae0b0 {
// src: PC_PDB_2019 0x142a45870: sFavoriteComponents. One definition, two functions: its dynamic initializer 0x142a45870 and its atexit
// destructor 0x142bae0b0.
SettingT<GameSettingCollection> sFavoriteComponents("sFavoriteComponents", "TAG FOR SEARCH");
}   // namespace f4m_142bae0b0

// @f4 0x142bae0f0
namespace f4m_142bae0f0 {
// src: PC_PDB_2019 0x142a458d0: sFavorites. One definition, two functions: its dynamic initializer 0x142a458d0 and its atexit
// destructor 0x142bae0f0.
SettingT<GameSettingCollection> sFavorites("sFavorites", "FAVORITES");
}   // namespace f4m_142bae0f0

// @f4 0x142bae130
namespace f4m_142bae130 {
// src: PC_PDB_2019 0x142a45930: sFileNotFound. One definition, two functions: its dynamic initializer 0x142a45930 and its atexit
// destructor 0x142bae130.
SettingT<GameSettingCollection> sFileNotFound("sFileNotFound", "File does not exist");
}   // namespace f4m_142bae130

// @f4 0x142bae170
namespace f4m_142bae170 {
// src: PC_PDB_2019 0x142a45990: sFindingContentMessage. One definition, two functions: its dynamic initializer 0x142a45990 and its atexit
// destructor 0x142bae170.
SettingT<GameSettingCollection> sFindingContentMessage("sFindingContentMessage", "Looking for content.  Please wait.");
}   // namespace f4m_142bae170

// @f4 0x142bae1b0
namespace f4m_142bae1b0 {
// src: PC_PDB_2019 0x142a459f0: sFood. One definition, two functions: its dynamic initializer 0x142a459f0 and its atexit
// destructor 0x142bae1b0.
SettingT<GameSettingCollection> sFood("sFood", "FOOD");
}   // namespace f4m_142bae1b0

// @f4 0x142bae1f0
namespace f4m_142bae1f0 {
// src: PC_PDB_2019 0x142a45a50: sFor. One definition, two functions: its dynamic initializer 0x142a45a50 and its atexit
// destructor 0x142bae1f0.
SettingT<GameSettingCollection> sFor("sFor", "for");
}   // namespace f4m_142bae1f0

// @f4 0x142bae230
namespace f4m_142bae230 {
// src: PC_PDB_2019 0x142a45ab0: sFullHealth. One definition, two functions: its dynamic initializer 0x142a45ab0 and its atexit
// destructor 0x142bae230.
SettingT<GameSettingCollection> sFullHealth("sFullHealth", "You are already at full health.");
}   // namespace f4m_142bae230

// @f4 0x142bae270
namespace f4m_142bae270 {
// src: PC_PDB_2019 0x142a45b10: sFurnitureSleep. One definition, two functions: its dynamic initializer 0x142a45b10 and its atexit
// destructor 0x142bae270.
SettingT<GameSettingCollection> sFurnitureSleep("sFurnitureSleep", "Sleep");
}   // namespace f4m_142bae270

// @f4 0x142bae2b0
namespace f4m_142bae2b0 {
// src: PC_PDB_2019 0x142a45b70: sGlass. One definition, two functions: its dynamic initializer 0x142a45b70 and its atexit
// destructor 0x142bae2b0.
SettingT<GameSettingCollection> sGlass("sGlass", "GLASS");
}   // namespace f4m_142bae2b0

// @f4 0x142bae2f0
namespace f4m_142bae2f0 {
// src: PC_PDB_2019 0x142a45bd0: sGold. One definition, two functions: its dynamic initializer 0x142a45bd0 and its atexit
// destructor 0x142bae2f0.
SettingT<GameSettingCollection> sGold("sGold", "gold");
}   // namespace f4m_142bae2f0

// @f4 0x142bae330
namespace f4m_142bae330 {
// src: PC_PDB_2019 0x142a45c30: sGotAwayWithStealing. One definition, two functions: its dynamic initializer 0x142a45c30 and its atexit
// destructor 0x142bae330.
SettingT<GameSettingCollection> sGotAwayWithStealing("sGotAwayWithStealing", "got away with stealing");
}   // namespace f4m_142bae330

// @f4 0x142bae370
namespace f4m_142bae370 {
// src: PC_PDB_2019 0x142a45c90: sHUDArmorRating. One definition, two functions: its dynamic initializer 0x142a45c90 and its atexit
// destructor 0x142bae370.
SettingT<GameSettingCollection> sHUDArmorRating("sHUDArmorRating", "ARMOR RATING");
}   // namespace f4m_142bae370

// @f4 0x142bae3b0
namespace f4m_142bae3b0 {
// src: PC_PDB_2019 0x142a45cf0: sHUDCommandAssign. One definition, two functions: its dynamic initializer 0x142a45cf0 and its atexit
// destructor 0x142bae3b0.
SettingT<GameSettingCollection> sHUDCommandAssign("sHUDCommandAssign", "Assign");
}   // namespace f4m_142bae3b0

// @f4 0x142bae3f0
namespace f4m_142bae3f0 {
// src: PC_PDB_2019 0x142a45d50: sHUDCommandAttack. One definition, two functions: its dynamic initializer 0x142a45d50 and its atexit
// destructor 0x142bae3f0.
SettingT<GameSettingCollection> sHUDCommandAttack("sHUDCommandAttack", "Attack");
}   // namespace f4m_142bae3f0

// @f4 0x142bae430
namespace f4m_142bae430 {
// src: PC_PDB_2019 0x142a45db0: sHUDCommandCall. One definition, two functions: its dynamic initializer 0x142a45db0 and its atexit
// destructor 0x142bae430.
SettingT<GameSettingCollection> sHUDCommandCall("sHUDCommandCall", "Command");
}   // namespace f4m_142bae430

// @f4 0x142bae470
namespace f4m_142bae470 {
// src: PC_PDB_2019 0x142a45e10: sHUDCommandDrink. One definition, two functions: its dynamic initializer 0x142a45e10 and its atexit
// destructor 0x142bae470.
SettingT<GameSettingCollection> sHUDCommandDrink("sHUDCommandDrink", "Drink Water");
}   // namespace f4m_142bae470

// @f4 0x142bae4b0
namespace f4m_142bae4b0 {
// src: PC_PDB_2019 0x142a45e70: sHUDCommandEnter. One definition, two functions: its dynamic initializer 0x142a45e70 and its atexit
// destructor 0x142bae4b0.
SettingT<GameSettingCollection> sHUDCommandEnter("sHUDCommandEnter", "Enter");
}   // namespace f4m_142bae4b0

// @f4 0x142bae4f0
namespace f4m_142bae4f0 {
// src: PC_PDB_2019 0x142a45ed0: sHUDCommandFollow. One definition, two functions: its dynamic initializer 0x142a45ed0 and its atexit
// destructor 0x142bae4f0.
SettingT<GameSettingCollection> sHUDCommandFollow("sHUDCommandFollow", "Follow");
}   // namespace f4m_142bae4f0

// @f4 0x142bae530
namespace f4m_142bae530 {
// src: PC_PDB_2019 0x142a45f30: sHUDCommandHeal. One definition, two functions: its dynamic initializer 0x142a45f30 and its atexit
// destructor 0x142bae530.
SettingT<GameSettingCollection> sHUDCommandHeal("sHUDCommandHeal", "Stimpak");
}   // namespace f4m_142bae530

// @f4 0x142bae570
namespace f4m_142bae570 {
// src: PC_PDB_2019 0x142a45f90: sHUDCommandInspect. One definition, two functions: its dynamic initializer 0x142a45f90 and its atexit
// destructor 0x142bae570.
SettingT<GameSettingCollection> sHUDCommandInspect("sHUDCommandInspect", "Inspect");
}   // namespace f4m_142bae570

// @f4 0x142bae5b0
namespace f4m_142bae5b0 {
// src: PC_PDB_2019 0x142a45ff0: sHUDCommandInspectChair. One definition, two functions: its dynamic initializer 0x142a45ff0 and its atexit
// destructor 0x142bae5b0.
SettingT<GameSettingCollection> sHUDCommandInspectChair("sHUDCommandInspectChair", "Sit");
}   // namespace f4m_142bae5b0

// @f4 0x142bae5f0
namespace f4m_142bae5f0 {
// src: PC_PDB_2019 0x142a46050: sHUDCommandMove. One definition, two functions: its dynamic initializer 0x142a46050 and its atexit
// destructor 0x142bae5f0.
SettingT<GameSettingCollection> sHUDCommandMove("sHUDCommandMove", "Go");
}   // namespace f4m_142bae5f0

// @f4 0x142bae630
namespace f4m_142bae630 {
// src: PC_PDB_2019 0x142a460b0: sHUDCommandRetrieve. One definition, two functions: its dynamic initializer 0x142a460b0 and its atexit
// destructor 0x142bae630.
SettingT<GameSettingCollection> sHUDCommandRetrieve("sHUDCommandRetrieve", "Get");
}   // namespace f4m_142bae630

// @f4 0x142bae670
namespace f4m_142bae670 {
// src: PC_PDB_2019 0x142a46110: sHUDCommandRide. One definition, two functions: its dynamic initializer 0x142a46110 and its atexit
// destructor 0x142bae670.
SettingT<GameSettingCollection> sHUDCommandRide("sHUDCommandRide", "Ride");
}   // namespace f4m_142bae670

// @f4 0x142bae6b0
namespace f4m_142bae6b0 {
// src: PC_PDB_2019 0x142a46170: sHUDCommandStay. One definition, two functions: its dynamic initializer 0x142a46170 and its atexit
// destructor 0x142bae6b0.
SettingT<GameSettingCollection> sHUDCommandStay("sHUDCommandStay", "Stay");
}   // namespace f4m_142bae6b0

// @f4 0x142bae6f0
namespace f4m_142bae6f0 {
// src: PC_PDB_2019 0x142a461d0: sHUDCompleted. One definition, two functions: its dynamic initializer 0x142a461d0 and its atexit
// destructor 0x142bae6f0.
SettingT<GameSettingCollection> sHUDCompleted("sHUDCompleted", "Completed");
}   // namespace f4m_142bae6f0

// @f4 0x142bae730
namespace f4m_142bae730 {
// src: PC_PDB_2019 0x142a46230: sHUDDamage. One definition, two functions: its dynamic initializer 0x142a46230 and its atexit
// destructor 0x142bae730.
SettingT<GameSettingCollection> sHUDDamage("sHUDDamage", "DAMAGE");
}   // namespace f4m_142bae730

// @f4 0x142bae770
namespace f4m_142bae770 {
// src: PC_PDB_2019 0x142a46290: sHUDDrink. One definition, two functions: its dynamic initializer 0x142a46290 and its atexit
// destructor 0x142bae770.
SettingT<GameSettingCollection> sHUDDrink("sHUDDrink", "WATER\nDRINK");
}   // namespace f4m_142bae770

// @f4 0x142bae7b0
namespace f4m_142bae7b0 {
// src: PC_PDB_2019 0x142a462f0: sHUDFailed. One definition, two functions: its dynamic initializer 0x142a462f0 and its atexit
// destructor 0x142bae7b0.
SettingT<GameSettingCollection> sHUDFailed("sHUDFailed", "Failed");
}   // namespace f4m_142bae7b0

// @f4 0x142bae7f0
namespace f4m_142bae7f0 {
// src: PC_PDB_2019 0x142a46350: sHUDFailed_UpperCase. One definition, two functions: its dynamic initializer 0x142a46350 and its atexit
// destructor 0x142bae7f0.
SettingT<GameSettingCollection> sHUDFailed_UpperCase("sHUDFailed_UpperCase", "FAILED");
}   // namespace f4m_142bae7f0

// @f4 0x142bae830
namespace f4m_142bae830 {
// src: PC_PDB_2019 0x142a463b0: sHUDLevelUp. One definition, two functions: its dynamic initializer 0x142a463b0 and its atexit
// destructor 0x142bae830.
SettingT<GameSettingCollection> sHUDLevelUp("sHUDLevelUp", "LEVEL UP!");
}   // namespace f4m_142bae830

// @f4 0x142bae870
namespace f4m_142bae870 {
// src: PC_PDB_2019 0x142a46410: sHUDRads. One definition, two functions: its dynamic initializer 0x142a46410 and its atexit
// destructor 0x142bae870.
SettingT<GameSettingCollection> sHUDRads("sHUDRads", "RADS");
}   // namespace f4m_142bae870

// @f4 0x142bae8b0
namespace f4m_142bae8b0 {
// src: PC_PDB_2019 0x142a46470: sHUDStarted. One definition, two functions: its dynamic initializer 0x142a46470 and its atexit
// destructor 0x142bae8b0.
SettingT<GameSettingCollection> sHUDStarted("sHUDStarted", "Started");
}   // namespace f4m_142bae8b0

// @f4 0x142bae8f0
namespace f4m_142bae8f0 {
// src: PC_PDB_2019 0x142a464d0: sHUDXP. One definition, two functions: its dynamic initializer 0x142a464d0 and its atexit
// destructor 0x142bae8f0.
SettingT<GameSettingCollection> sHUDXP("sHUDXP", "XP");
}   // namespace f4m_142bae8f0

// @f4 0x142bae930
namespace f4m_142bae930 {
// src: PC_PDB_2019 0x142a46530: sHackingAccepted. One definition, two functions: its dynamic initializer 0x142a46530 and its atexit
// destructor 0x142bae930.
SettingT<GameSettingCollection> sHackingAccepted("sHackingAccepted", "Password Accepted.");
}   // namespace f4m_142bae930

// @f4 0x142bae970
namespace f4m_142bae970 {
// src: PC_PDB_2019 0x142a46590: sHackingDudRemoved. One definition, two functions: its dynamic initializer 0x142a46590 and its atexit
// destructor 0x142bae970.
SettingT<GameSettingCollection> sHackingDudRemoved("sHackingDudRemoved", "Dud Removed");
}   // namespace f4m_142bae970

// @f4 0x142bae9b0
namespace f4m_142bae9b0 {
// src: PC_PDB_2019 0x142a465f0: sHackingError. One definition, two functions: its dynamic initializer 0x142a465f0 and its atexit
// destructor 0x142bae9b0.
SettingT<GameSettingCollection> sHackingError("sHackingError", "Error");
}   // namespace f4m_142bae9b0

// @f4 0x142bae9f0
namespace f4m_142bae9f0 {
// src: PC_PDB_2019 0x142a46650: sHackingGateFail. One definition, two functions: its dynamic initializer 0x142a46650 and its atexit
// destructor 0x142bae9f0.
SettingT<GameSettingCollection> sHackingGateFail("sHackingGateFail", "Your intelligence is too low.");
}   // namespace f4m_142bae9f0

// @f4 0x142baea30
namespace f4m_142baea30 {
// src: PC_PDB_2019 0x142a466b0: sHackingKeyOnly. One definition, two functions: its dynamic initializer 0x142a466b0 and its atexit
// destructor 0x142baea30.
SettingT<GameSettingCollection> sHackingKeyOnly("sHackingKeyOnly", "%s needed for terminal.");
}   // namespace f4m_142baea30

// @f4 0x142baea70
namespace f4m_142baea70 {
// src: PC_PDB_2019 0x142a46710: sHackingLikeness. One definition, two functions: its dynamic initializer 0x142a46710 and its atexit
// destructor 0x142baea70.
SettingT<GameSettingCollection> sHackingLikeness("sHackingLikeness", "Likeness=%d");
}   // namespace f4m_142baea70

// @f4 0x142baeab0
namespace f4m_142baeab0 {
// src: PC_PDB_2019 0x142a46770: sHackingLockout. One definition, two functions: its dynamic initializer 0x142a46770 and its atexit
// destructor 0x142baeab0.
SettingT<GameSettingCollection> sHackingLockout("sHackingLockout", "Init Lockout");
}   // namespace f4m_142baeab0

// @f4 0x142baeaf0
namespace f4m_142baeaf0 {
// src: PC_PDB_2019 0x142a467d0: sHackingRejected. One definition, two functions: its dynamic initializer 0x142a467d0 and its atexit
// destructor 0x142baeaf0.
SettingT<GameSettingCollection> sHackingRejected("sHackingRejected", "Entry denied");
}   // namespace f4m_142baeaf0

// @f4 0x142baeb30
namespace f4m_142baeb30 {
// src: PC_PDB_2019 0x142a46830: sHackingTriesReset. One definition, two functions: its dynamic initializer 0x142a46830 and its atexit
// destructor 0x142baeb30.
SettingT<GameSettingCollection> sHackingTriesReset("sHackingTriesReset", "Tries Reset");
}   // namespace f4m_142baeb30

// @f4 0x142baeb70
namespace f4m_142baeb70 {
// src: PC_PDB_2019 0x142a46890: sHairColor0. One definition, two functions: its dynamic initializer 0x142a46890 and its atexit
// destructor 0x142baeb70.
SettingT<GameSettingCollection> sHairColor0("sHairColor0", "sHairColor0");
}   // namespace f4m_142baeb70

// @f4 0x142baebb0
namespace f4m_142baebb0 {
// src: PC_PDB_2019 0x142a468f0: sHairColor10. One definition, two functions: its dynamic initializer 0x142a468f0 and its atexit
// destructor 0x142baebb0.
SettingT<GameSettingCollection> sHairColor10("sHairColor10", "sHairColor10");
}   // namespace f4m_142baebb0

// @f4 0x142baebf0
namespace f4m_142baebf0 {
// src: PC_PDB_2019 0x142a46950: sHairColor11. One definition, two functions: its dynamic initializer 0x142a46950 and its atexit
// destructor 0x142baebf0.
SettingT<GameSettingCollection> sHairColor11("sHairColor11", "sHairColor11");
}   // namespace f4m_142baebf0

// @f4 0x142baec30
namespace f4m_142baec30 {
// src: PC_PDB_2019 0x142a469b0: sHairColor12. One definition, two functions: its dynamic initializer 0x142a469b0 and its atexit
// destructor 0x142baec30.
SettingT<GameSettingCollection> sHairColor12("sHairColor12", "sHairColor12");
}   // namespace f4m_142baec30

// @f4 0x142baec70
namespace f4m_142baec70 {
// src: PC_PDB_2019 0x142a46a10: sHairColor13. One definition, two functions: its dynamic initializer 0x142a46a10 and its atexit
// destructor 0x142baec70.
SettingT<GameSettingCollection> sHairColor13("sHairColor13", "sHairColor13");
}   // namespace f4m_142baec70

// @f4 0x142baecb0
namespace f4m_142baecb0 {
// src: PC_PDB_2019 0x142a46a70: sHairColor14. One definition, two functions: its dynamic initializer 0x142a46a70 and its atexit
// destructor 0x142baecb0.
SettingT<GameSettingCollection> sHairColor14("sHairColor14", "sHairColor14");
}   // namespace f4m_142baecb0

// @f4 0x142baecf0
namespace f4m_142baecf0 {
// src: PC_PDB_2019 0x142a46ad0: sHairColor15. One definition, two functions: its dynamic initializer 0x142a46ad0 and its atexit
// destructor 0x142baecf0.
SettingT<GameSettingCollection> sHairColor15("sHairColor15", "sHairColor15");
}   // namespace f4m_142baecf0

// @f4 0x142baed30
namespace f4m_142baed30 {
// src: PC_PDB_2019 0x142a46b30: sHairColor1. One definition, two functions: its dynamic initializer 0x142a46b30 and its atexit
// destructor 0x142baed30.
SettingT<GameSettingCollection> sHairColor1("sHairColor1", "sHairColor1");
}   // namespace f4m_142baed30

// @f4 0x142baed70
namespace f4m_142baed70 {
// src: PC_PDB_2019 0x142a46b90: sHairColor2. One definition, two functions: its dynamic initializer 0x142a46b90 and its atexit
// destructor 0x142baed70.
SettingT<GameSettingCollection> sHairColor2("sHairColor2", "sHairColor2");
}   // namespace f4m_142baed70

// @f4 0x142baedb0
namespace f4m_142baedb0 {
// src: PC_PDB_2019 0x142a46bf0: sHairColor3. One definition, two functions: its dynamic initializer 0x142a46bf0 and its atexit
// destructor 0x142baedb0.
SettingT<GameSettingCollection> sHairColor3("sHairColor3", "sHairColor3");
}   // namespace f4m_142baedb0

// @f4 0x142baedf0
namespace f4m_142baedf0 {
// src: PC_PDB_2019 0x142a46c50: sHairColor4. One definition, two functions: its dynamic initializer 0x142a46c50 and its atexit
// destructor 0x142baedf0.
SettingT<GameSettingCollection> sHairColor4("sHairColor4", "sHairColor4");
}   // namespace f4m_142baedf0

// @f4 0x142baee30
namespace f4m_142baee30 {
// src: PC_PDB_2019 0x142a46cb0: sHairColor5. One definition, two functions: its dynamic initializer 0x142a46cb0 and its atexit
// destructor 0x142baee30.
SettingT<GameSettingCollection> sHairColor5("sHairColor5", "sHairColor5");
}   // namespace f4m_142baee30

// @f4 0x142baee70
namespace f4m_142baee70 {
// src: PC_PDB_2019 0x142a46d10: sHairColor6. One definition, two functions: its dynamic initializer 0x142a46d10 and its atexit
// destructor 0x142baee70.
SettingT<GameSettingCollection> sHairColor6("sHairColor6", "sHairColor6");
}   // namespace f4m_142baee70

// @f4 0x142baeeb0
namespace f4m_142baeeb0 {
// src: PC_PDB_2019 0x142a46d70: sHairColor7. One definition, two functions: its dynamic initializer 0x142a46d70 and its atexit
// destructor 0x142baeeb0.
SettingT<GameSettingCollection> sHairColor7("sHairColor7", "sHairColor7");
}   // namespace f4m_142baeeb0

// @f4 0x142baeef0
namespace f4m_142baeef0 {
// src: PC_PDB_2019 0x142a46dd0: sHairColor8. One definition, two functions: its dynamic initializer 0x142a46dd0 and its atexit
// destructor 0x142baeef0.
SettingT<GameSettingCollection> sHairColor8("sHairColor8", "sHairColor8");
}   // namespace f4m_142baeef0

// @f4 0x142baef30
namespace f4m_142baef30 {
// src: PC_PDB_2019 0x142a46e30: sHairColor9. One definition, two functions: its dynamic initializer 0x142a46e30 and its atexit
// destructor 0x142baef30.
SettingT<GameSettingCollection> sHairColor9("sHairColor9", "sHairColor9");
}   // namespace f4m_142baef30

// @f4 0x142baef70
namespace f4m_142baef70 {
// src: PC_PDB_2019 0x142a46e90: sHarvest. One definition, two functions: its dynamic initializer 0x142a46e90 and its atexit
// destructor 0x142baef70.
SettingT<GameSettingCollection> sHarvest("sHarvest", "Harvest");
}   // namespace f4m_142baef70

// @f4 0x142baefb0
namespace f4m_142baefb0 {
// src: PC_PDB_2019 0x142a46ef0: sHealth. One definition, two functions: its dynamic initializer 0x142a46ef0 and its atexit
// destructor 0x142baefb0.
SettingT<GameSettingCollection> sHealth("sHealth", "HP");
}   // namespace f4m_142baefb0

// @f4 0x142baeff0
namespace f4m_142baeff0 {
// src: PC_PDB_2019 0x142a46f50: sHeavyArmorNoJump. One definition, two functions: its dynamic initializer 0x142a46f50 and its atexit
// destructor 0x142baeff0.
SettingT<GameSettingCollection> sHeavyArmorNoJump("sHeavyArmorNoJump", "Your heavy armor prevents you from jumping.");
}   // namespace f4m_142baeff0
