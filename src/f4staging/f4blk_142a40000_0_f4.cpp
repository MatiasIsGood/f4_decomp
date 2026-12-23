// src/f4staging/f4blk_142a40000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a408f0
namespace f4m_142a408f0 {
// src: PC_PDB_2019 0x142a408f0: iAllowAlchemyDuringCombat. One definition, two functions: its dynamic initializer 0x142a408f0 and its atexit
// destructor 0x142baabb0.
SettingT<GameSettingCollection> iAllowAlchemyDuringCombat("iAllowAlchemyDuringCombat", 0);
}   // namespace f4m_142a408f0

// @f4 0x142a40950
namespace f4m_142a40950 {
// src: PC_PDB_2019 0x142a40950: iAllowRechargeDuringCombat. One definition, two functions: its dynamic initializer 0x142a40950 and its atexit
// destructor 0x142baabf0.
SettingT<GameSettingCollection> iAllowRechargeDuringCombat("iAllowRechargeDuringCombat", 1);
}   // namespace f4m_142a40950

// @f4 0x142a409b0
namespace f4m_142a409b0 {
// src: PC_PDB_2019 0x142a409b0: iAllowRepairDuringCombat. One definition, two functions: its dynamic initializer 0x142a409b0 and its atexit
// destructor 0x142baac30.
SettingT<GameSettingCollection> iAllowRepairDuringCombat("iAllowRepairDuringCombat", 0);
}   // namespace f4m_142a409b0

// @f4 0x142a40a10
namespace f4m_142a40a10 {
// src: PC_PDB_2019 0x142a40a10: iFeaturedItemMessageWaitTime. One definition, two functions: its dynamic initializer 0x142a40a10 and its atexit
// destructor 0x142baac70.
SettingT<GameSettingCollection> iFeaturedItemMessageWaitTime("iFeaturedItemMessageWaitTime", 1500);
}   // namespace f4m_142a40a10

// @f4 0x142a40a70
namespace f4m_142a40a70 {
// src: PC_PDB_2019 0x142a40a70: iFeaturedItemVaultboyDisplayTime. One definition, two functions: its dynamic initializer 0x142a40a70 and its atexit
// destructor 0x142baacb0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyDisplayTime("iFeaturedItemVaultboyDisplayTime", 4000);
}   // namespace f4m_142a40a70

// @f4 0x142a40ad0
namespace f4m_142a40ad0 {
// src: PC_PDB_2019 0x142a40ad0: iFeaturedItemVaultboyWaitTime. One definition, two functions: its dynamic initializer 0x142a40ad0 and its atexit
// destructor 0x142baacf0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime("iFeaturedItemVaultboyWaitTime", 500);
}   // namespace f4m_142a40ad0

// @f4 0x142a40b30
namespace f4m_142a40b30 {
// src: PC_PDB_2019 0x142a40b30: iHUDEnemyHealthSkullIconLevelDifference. One definition, two functions: its dynamic initializer 0x142a40b30 and its atexit
// destructor 0x142baad30.
SettingT<GameSettingCollection> iHUDEnemyHealthSkullIconLevelDifference("iHUDEnemyHealthSkullIconLevelDifference", 10);
}   // namespace f4m_142a40b30

// @f4 0x142a40b90
namespace f4m_142a40b90 {
// src: PC_PDB_2019 0x142a40b90: iHairColor00. One definition, two functions: its dynamic initializer 0x142a40b90 and its atexit
// destructor 0x142baad70.
SettingT<GameSettingCollection> iHairColor00("iHairColor00", 8289918);
}   // namespace f4m_142a40b90

// @f4 0x142a40bf0
namespace f4m_142a40bf0 {
// src: PC_PDB_2019 0x142a40bf0: iHairColor01. One definition, two functions: its dynamic initializer 0x142a40bf0 and its atexit
// destructor 0x142baadb0.
SettingT<GameSettingCollection> iHairColor01("iHairColor01", 3618617);
}   // namespace f4m_142a40bf0

// @f4 0x142a40c50
namespace f4m_142a40c50 {
// src: PC_PDB_2019 0x142a40c50: iHairColor02. One definition, two functions: its dynamic initializer 0x142a40c50 and its atexit
// destructor 0x142baadf0.
SettingT<GameSettingCollection> iHairColor02("iHairColor02", 2039585);
}   // namespace f4m_142a40c50

// @f4 0x142a40cb0
namespace f4m_142a40cb0 {
// src: PC_PDB_2019 0x142a40cb0: iHairColor03. One definition, two functions: its dynamic initializer 0x142a40cb0 and its atexit
// destructor 0x142baae30.
SettingT<GameSettingCollection> iHairColor03("iHairColor03", 4289146);
}   // namespace f4m_142a40cb0

// @f4 0x142a40d10
namespace f4m_142a40d10 {
// src: PC_PDB_2019 0x142a40d10: iHairColor04. One definition, two functions: its dynamic initializer 0x142a40d10 and its atexit
// destructor 0x142baae70.
SettingT<GameSettingCollection> iHairColor04("iHairColor04", 4680837);
}   // namespace f4m_142a40d10

// @f4 0x142a40d70
namespace f4m_142a40d70 {
// src: PC_PDB_2019 0x142a40d70: iHairColor05. One definition, two functions: its dynamic initializer 0x142a40d70 and its atexit
// destructor 0x142baaeb0.
SettingT<GameSettingCollection> iHairColor05("iHairColor05", 3557724);
}   // namespace f4m_142a40d70

// @f4 0x142a40dd0
namespace f4m_142a40dd0 {
// src: PC_PDB_2019 0x142a40dd0: iHairColor06. One definition, two functions: its dynamic initializer 0x142a40dd0 and its atexit
// destructor 0x142baaef0.
SettingT<GameSettingCollection> iHairColor06("iHairColor06", 3360589);
}   // namespace f4m_142a40dd0

// @f4 0x142a40e30
namespace f4m_142a40e30 {
// src: PC_PDB_2019 0x142a40e30: iHairColor07. One definition, two functions: its dynamic initializer 0x142a40e30 and its atexit
// destructor 0x142baaf30.
SettingT<GameSettingCollection> iHairColor07("iHairColor07", 2830157);
}   // namespace f4m_142a40e30

// @f4 0x142a40e90
namespace f4m_142a40e90 {
// src: PC_PDB_2019 0x142a40e90: iHairColor08. One definition, two functions: its dynamic initializer 0x142a40e90 and its atexit
// destructor 0x142baaf70.
SettingT<GameSettingCollection> iHairColor08("iHairColor08", 2965094);
}   // namespace f4m_142a40e90

// @f4 0x142a40ef0
namespace f4m_142a40ef0 {
// src: PC_PDB_2019 0x142a40ef0: iHairColor09. One definition, two functions: its dynamic initializer 0x142a40ef0 and its atexit
// destructor 0x142baafb0.
SettingT<GameSettingCollection> iHairColor09("iHairColor09", 4287105);
}   // namespace f4m_142a40ef0

// @f4 0x142a40f50
namespace f4m_142a40f50 {
// src: PC_PDB_2019 0x142a40f50: iHairColor10. One definition, two functions: its dynamic initializer 0x142a40f50 and its atexit
// destructor 0x142baaff0.
SettingT<GameSettingCollection> iHairColor10("iHairColor10", 1000298);
}   // namespace f4m_142a40f50

// @f4 0x142a40fb0
namespace f4m_142a40fb0 {
// src: PC_PDB_2019 0x142a40fb0: iHairColor11. One definition, two functions: its dynamic initializer 0x142a40fb0 and its atexit
// destructor 0x142bab030.
SettingT<GameSettingCollection> iHairColor11("iHairColor11", 1974080);
}   // namespace f4m_142a40fb0
