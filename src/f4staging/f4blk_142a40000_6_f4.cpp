// src/f4staging/f4blk_142a40000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a46050
namespace f4m_142a46050 {
// src: PC_PDB_2019 0x142a46050: sHUDCommandMove. One definition, two functions: its dynamic initializer 0x142a46050 and its atexit
// destructor 0x142bae5f0.
SettingT<GameSettingCollection> sHUDCommandMove("sHUDCommandMove", "Go");
}   // namespace f4m_142a46050

// @f4 0x142a460b0
namespace f4m_142a460b0 {
// src: PC_PDB_2019 0x142a460b0: sHUDCommandRetrieve. One definition, two functions: its dynamic initializer 0x142a460b0 and its atexit
// destructor 0x142bae630.
SettingT<GameSettingCollection> sHUDCommandRetrieve("sHUDCommandRetrieve", "Get");
}   // namespace f4m_142a460b0

// @f4 0x142a46110
namespace f4m_142a46110 {
// src: PC_PDB_2019 0x142a46110: sHUDCommandRide. One definition, two functions: its dynamic initializer 0x142a46110 and its atexit
// destructor 0x142bae670.
SettingT<GameSettingCollection> sHUDCommandRide("sHUDCommandRide", "Ride");
}   // namespace f4m_142a46110

// @f4 0x142a46170
namespace f4m_142a46170 {
// src: PC_PDB_2019 0x142a46170: sHUDCommandStay. One definition, two functions: its dynamic initializer 0x142a46170 and its atexit
// destructor 0x142bae6b0.
SettingT<GameSettingCollection> sHUDCommandStay("sHUDCommandStay", "Stay");
}   // namespace f4m_142a46170

// @f4 0x142a461d0
namespace f4m_142a461d0 {
// src: PC_PDB_2019 0x142a461d0: sHUDCompleted. One definition, two functions: its dynamic initializer 0x142a461d0 and its atexit
// destructor 0x142bae6f0.
SettingT<GameSettingCollection> sHUDCompleted("sHUDCompleted", "Completed");
}   // namespace f4m_142a461d0

// @f4 0x142a46230
namespace f4m_142a46230 {
// src: PC_PDB_2019 0x142a46230: sHUDDamage. One definition, two functions: its dynamic initializer 0x142a46230 and its atexit
// destructor 0x142bae730.
SettingT<GameSettingCollection> sHUDDamage("sHUDDamage", "DAMAGE");
}   // namespace f4m_142a46230

// @f4 0x142a46290
namespace f4m_142a46290 {
// src: PC_PDB_2019 0x142a46290: sHUDDrink. One definition, two functions: its dynamic initializer 0x142a46290 and its atexit
// destructor 0x142bae770.
SettingT<GameSettingCollection> sHUDDrink("sHUDDrink", "WATER\nDRINK");
}   // namespace f4m_142a46290

// @f4 0x142a462f0
namespace f4m_142a462f0 {
// src: PC_PDB_2019 0x142a462f0: sHUDFailed. One definition, two functions: its dynamic initializer 0x142a462f0 and its atexit
// destructor 0x142bae7b0.
SettingT<GameSettingCollection> sHUDFailed("sHUDFailed", "Failed");
}   // namespace f4m_142a462f0

// @f4 0x142a46350
namespace f4m_142a46350 {
// src: PC_PDB_2019 0x142a46350: sHUDFailed_UpperCase. One definition, two functions: its dynamic initializer 0x142a46350 and its atexit
// destructor 0x142bae7f0.
SettingT<GameSettingCollection> sHUDFailed_UpperCase("sHUDFailed_UpperCase", "FAILED");
}   // namespace f4m_142a46350

// @f4 0x142a463b0
namespace f4m_142a463b0 {
// src: PC_PDB_2019 0x142a463b0: sHUDLevelUp. One definition, two functions: its dynamic initializer 0x142a463b0 and its atexit
// destructor 0x142bae830.
SettingT<GameSettingCollection> sHUDLevelUp("sHUDLevelUp", "LEVEL UP!");
}   // namespace f4m_142a463b0

// @f4 0x142a46410
namespace f4m_142a46410 {
// src: PC_PDB_2019 0x142a46410: sHUDRads. One definition, two functions: its dynamic initializer 0x142a46410 and its atexit
// destructor 0x142bae870.
SettingT<GameSettingCollection> sHUDRads("sHUDRads", "RADS");
}   // namespace f4m_142a46410

// @f4 0x142a46470
namespace f4m_142a46470 {
// src: PC_PDB_2019 0x142a46470: sHUDStarted. One definition, two functions: its dynamic initializer 0x142a46470 and its atexit
// destructor 0x142bae8b0.
SettingT<GameSettingCollection> sHUDStarted("sHUDStarted", "Started");
}   // namespace f4m_142a46470

// @f4 0x142a464d0
namespace f4m_142a464d0 {
// src: PC_PDB_2019 0x142a464d0: sHUDXP. One definition, two functions: its dynamic initializer 0x142a464d0 and its atexit
// destructor 0x142bae8f0.
SettingT<GameSettingCollection> sHUDXP("sHUDXP", "XP");
}   // namespace f4m_142a464d0

// @f4 0x142a46530
namespace f4m_142a46530 {
// src: PC_PDB_2019 0x142a46530: sHackingAccepted. One definition, two functions: its dynamic initializer 0x142a46530 and its atexit
// destructor 0x142bae930.
SettingT<GameSettingCollection> sHackingAccepted("sHackingAccepted", "Password Accepted.");
}   // namespace f4m_142a46530

// @f4 0x142a46590
namespace f4m_142a46590 {
// src: PC_PDB_2019 0x142a46590: sHackingDudRemoved. One definition, two functions: its dynamic initializer 0x142a46590 and its atexit
// destructor 0x142bae970.
SettingT<GameSettingCollection> sHackingDudRemoved("sHackingDudRemoved", "Dud Removed");
}   // namespace f4m_142a46590

// @f4 0x142a465f0
namespace f4m_142a465f0 {
// src: PC_PDB_2019 0x142a465f0: sHackingError. One definition, two functions: its dynamic initializer 0x142a465f0 and its atexit
// destructor 0x142bae9b0.
SettingT<GameSettingCollection> sHackingError("sHackingError", "Error");
}   // namespace f4m_142a465f0

// @f4 0x142a46650
namespace f4m_142a46650 {
// src: PC_PDB_2019 0x142a46650: sHackingGateFail. One definition, two functions: its dynamic initializer 0x142a46650 and its atexit
// destructor 0x142bae9f0.
SettingT<GameSettingCollection> sHackingGateFail("sHackingGateFail", "Your intelligence is too low.");
}   // namespace f4m_142a46650

// @f4 0x142a466b0
namespace f4m_142a466b0 {
// src: PC_PDB_2019 0x142a466b0: sHackingKeyOnly. One definition, two functions: its dynamic initializer 0x142a466b0 and its atexit
// destructor 0x142baea30.
SettingT<GameSettingCollection> sHackingKeyOnly("sHackingKeyOnly", "%s needed for terminal.");
}   // namespace f4m_142a466b0

// @f4 0x142a46710
namespace f4m_142a46710 {
// src: PC_PDB_2019 0x142a46710: sHackingLikeness. One definition, two functions: its dynamic initializer 0x142a46710 and its atexit
// destructor 0x142baea70.
SettingT<GameSettingCollection> sHackingLikeness("sHackingLikeness", "Likeness=%d");
}   // namespace f4m_142a46710

// @f4 0x142a46770
namespace f4m_142a46770 {
// src: PC_PDB_2019 0x142a46770: sHackingLockout. One definition, two functions: its dynamic initializer 0x142a46770 and its atexit
// destructor 0x142baeab0.
SettingT<GameSettingCollection> sHackingLockout("sHackingLockout", "Init Lockout");
}   // namespace f4m_142a46770

// @f4 0x142a467d0
namespace f4m_142a467d0 {
// src: PC_PDB_2019 0x142a467d0: sHackingRejected. One definition, two functions: its dynamic initializer 0x142a467d0 and its atexit
// destructor 0x142baeaf0.
SettingT<GameSettingCollection> sHackingRejected("sHackingRejected", "Entry denied");
}   // namespace f4m_142a467d0

// @f4 0x142a46830
namespace f4m_142a46830 {
// src: PC_PDB_2019 0x142a46830: sHackingTriesReset. One definition, two functions: its dynamic initializer 0x142a46830 and its atexit
// destructor 0x142baeb30.
SettingT<GameSettingCollection> sHackingTriesReset("sHackingTriesReset", "Tries Reset");
}   // namespace f4m_142a46830

// @f4 0x142a46890
namespace f4m_142a46890 {
// src: PC_PDB_2019 0x142a46890: sHairColor0. One definition, two functions: its dynamic initializer 0x142a46890 and its atexit
// destructor 0x142baeb70.
SettingT<GameSettingCollection> sHairColor0("sHairColor0", "sHairColor0");
}   // namespace f4m_142a46890

// @f4 0x142a468f0
namespace f4m_142a468f0 {
// src: PC_PDB_2019 0x142a468f0: sHairColor10. One definition, two functions: its dynamic initializer 0x142a468f0 and its atexit
// destructor 0x142baebb0.
SettingT<GameSettingCollection> sHairColor10("sHairColor10", "sHairColor10");
}   // namespace f4m_142a468f0

// @f4 0x142a46950
namespace f4m_142a46950 {
// src: PC_PDB_2019 0x142a46950: sHairColor11. One definition, two functions: its dynamic initializer 0x142a46950 and its atexit
// destructor 0x142baebf0.
SettingT<GameSettingCollection> sHairColor11("sHairColor11", "sHairColor11");
}   // namespace f4m_142a46950

// @f4 0x142a469b0
namespace f4m_142a469b0 {
// src: PC_PDB_2019 0x142a469b0: sHairColor12. One definition, two functions: its dynamic initializer 0x142a469b0 and its atexit
// destructor 0x142baec30.
SettingT<GameSettingCollection> sHairColor12("sHairColor12", "sHairColor12");
}   // namespace f4m_142a469b0

// @f4 0x142a46a10
namespace f4m_142a46a10 {
// src: PC_PDB_2019 0x142a46a10: sHairColor13. One definition, two functions: its dynamic initializer 0x142a46a10 and its atexit
// destructor 0x142baec70.
SettingT<GameSettingCollection> sHairColor13("sHairColor13", "sHairColor13");
}   // namespace f4m_142a46a10

// @f4 0x142a46a70
namespace f4m_142a46a70 {
// src: PC_PDB_2019 0x142a46a70: sHairColor14. One definition, two functions: its dynamic initializer 0x142a46a70 and its atexit
// destructor 0x142baecb0.
SettingT<GameSettingCollection> sHairColor14("sHairColor14", "sHairColor14");
}   // namespace f4m_142a46a70

// @f4 0x142a46ad0
namespace f4m_142a46ad0 {
// src: PC_PDB_2019 0x142a46ad0: sHairColor15. One definition, two functions: its dynamic initializer 0x142a46ad0 and its atexit
// destructor 0x142baecf0.
SettingT<GameSettingCollection> sHairColor15("sHairColor15", "sHairColor15");
}   // namespace f4m_142a46ad0

// @f4 0x142a46b30
namespace f4m_142a46b30 {
// src: PC_PDB_2019 0x142a46b30: sHairColor1. One definition, two functions: its dynamic initializer 0x142a46b30 and its atexit
// destructor 0x142baed30.
SettingT<GameSettingCollection> sHairColor1("sHairColor1", "sHairColor1");
}   // namespace f4m_142a46b30

// @f4 0x142a46b90
namespace f4m_142a46b90 {
// src: PC_PDB_2019 0x142a46b90: sHairColor2. One definition, two functions: its dynamic initializer 0x142a46b90 and its atexit
// destructor 0x142baed70.
SettingT<GameSettingCollection> sHairColor2("sHairColor2", "sHairColor2");
}   // namespace f4m_142a46b90

// @f4 0x142a46bf0
namespace f4m_142a46bf0 {
// src: PC_PDB_2019 0x142a46bf0: sHairColor3. One definition, two functions: its dynamic initializer 0x142a46bf0 and its atexit
// destructor 0x142baedb0.
SettingT<GameSettingCollection> sHairColor3("sHairColor3", "sHairColor3");
}   // namespace f4m_142a46bf0

// @f4 0x142a46c50
namespace f4m_142a46c50 {
// src: PC_PDB_2019 0x142a46c50: sHairColor4. One definition, two functions: its dynamic initializer 0x142a46c50 and its atexit
// destructor 0x142baedf0.
SettingT<GameSettingCollection> sHairColor4("sHairColor4", "sHairColor4");
}   // namespace f4m_142a46c50

// @f4 0x142a46cb0
namespace f4m_142a46cb0 {
// src: PC_PDB_2019 0x142a46cb0: sHairColor5. One definition, two functions: its dynamic initializer 0x142a46cb0 and its atexit
// destructor 0x142baee30.
SettingT<GameSettingCollection> sHairColor5("sHairColor5", "sHairColor5");
}   // namespace f4m_142a46cb0

// @f4 0x142a46d10
namespace f4m_142a46d10 {
// src: PC_PDB_2019 0x142a46d10: sHairColor6. One definition, two functions: its dynamic initializer 0x142a46d10 and its atexit
// destructor 0x142baee70.
SettingT<GameSettingCollection> sHairColor6("sHairColor6", "sHairColor6");
}   // namespace f4m_142a46d10

// @f4 0x142a46d70
namespace f4m_142a46d70 {
// src: PC_PDB_2019 0x142a46d70: sHairColor7. One definition, two functions: its dynamic initializer 0x142a46d70 and its atexit
// destructor 0x142baeeb0.
SettingT<GameSettingCollection> sHairColor7("sHairColor7", "sHairColor7");
}   // namespace f4m_142a46d70

// @f4 0x142a46dd0
namespace f4m_142a46dd0 {
// src: PC_PDB_2019 0x142a46dd0: sHairColor8. One definition, two functions: its dynamic initializer 0x142a46dd0 and its atexit
// destructor 0x142baeef0.
SettingT<GameSettingCollection> sHairColor8("sHairColor8", "sHairColor8");
}   // namespace f4m_142a46dd0

// @f4 0x142a46e30
namespace f4m_142a46e30 {
// src: PC_PDB_2019 0x142a46e30: sHairColor9. One definition, two functions: its dynamic initializer 0x142a46e30 and its atexit
// destructor 0x142baef30.
SettingT<GameSettingCollection> sHairColor9("sHairColor9", "sHairColor9");
}   // namespace f4m_142a46e30

// @f4 0x142a46e90
namespace f4m_142a46e90 {
// src: PC_PDB_2019 0x142a46e90: sHarvest. One definition, two functions: its dynamic initializer 0x142a46e90 and its atexit
// destructor 0x142baef70.
SettingT<GameSettingCollection> sHarvest("sHarvest", "Harvest");
}   // namespace f4m_142a46e90

// @f4 0x142a46ef0
namespace f4m_142a46ef0 {
// src: PC_PDB_2019 0x142a46ef0: sHealth. One definition, two functions: its dynamic initializer 0x142a46ef0 and its atexit
// destructor 0x142baefb0.
SettingT<GameSettingCollection> sHealth("sHealth", "HP");
}   // namespace f4m_142a46ef0

// @f4 0x142a46f50
namespace f4m_142a46f50 {
// src: PC_PDB_2019 0x142a46f50: sHeavyArmorNoJump. One definition, two functions: its dynamic initializer 0x142a46f50 and its atexit
// destructor 0x142baeff0.
SettingT<GameSettingCollection> sHeavyArmorNoJump("sHeavyArmorNoJump", "Your heavy armor prevents you from jumping.");
}   // namespace f4m_142a46f50

// @f4 0x142a46fb0
namespace f4m_142a46fb0 {
// src: PC_PDB_2019 0x142a46fb0: sHeavyArmorSink. One definition, two functions: its dynamic initializer 0x142a46fb0 and its atexit
// destructor 0x142baf030.
SettingT<GameSettingCollection> sHeavyArmorSink("sHeavyArmorSink", "Your heavy armor is causing you to sink.");
}   // namespace f4m_142a46fb0
