// src/f4staging/f4blk_142a30000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a301f0
namespace f4m_142a301f0 {
// src: PC_PDB_2019 0x142a301f0: fObjectHitWeaponReach. One definition, two functions: its dynamic initializer 0x142a301f0 and its atexit
// destructor 0x142ba1e30.
SettingT<GameSettingCollection> fObjectHitWeaponReach("fObjectHitWeaponReach", 150.0f);
}   // namespace f4m_142a301f0

// @f4 0x142a30260
namespace f4m_142a30260 {
// src: PC_PDB_2019 0x142a30260: fOutOfBreathActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a30260 and its atexit
// destructor 0x142ba1e70.
SettingT<GameSettingCollection> fOutOfBreathActionPointsRegenDelay("fOutOfBreathActionPointsRegenDelay", 2.0f);
}   // namespace f4m_142a30260

// @f4 0x142a302d0
namespace f4m_142a302d0 {
// src: PC_PDB_2019 0x142a302d0: fPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a302d0 and its atexit
// destructor 0x142ba1eb0.
SettingT<GameSettingCollection> fPCBaseHealthMult("fPCBaseHealthMult", 2.0f);
}   // namespace f4m_142a302d0

// @f4 0x142a303b0
namespace f4m_142a303b0 {
// src: PC_PDB_2019 0x142a303b0: fPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a303b0 and its atexit
// destructor 0x142ba1f30.
SettingT<GameSettingCollection> fPCHealthLevelBonus("fPCHealthLevelBonus", 5.0f);
}   // namespace f4m_142a303b0

// @f4 0x142a30490
namespace f4m_142a30490 {
// src: PC_PDB_2019 0x142a30490: fPartialPickAverage. One definition, two functions: its dynamic initializer 0x142a30490 and its atexit
// destructor 0x142ba1fb0.
SettingT<GameSettingCollection> fPartialPickAverage("fPartialPickAverage", 26.0f);
}   // namespace f4m_142a30490

// @f4 0x142a30500
namespace f4m_142a30500 {
// src: PC_PDB_2019 0x142a30500: fPartialPickEasy. One definition, two functions: its dynamic initializer 0x142a30500 and its atexit
// destructor 0x142ba1ff0.
SettingT<GameSettingCollection> fPartialPickEasy("fPartialPickEasy", 26.0f);
}   // namespace f4m_142a30500

// @f4 0x142a308f0
namespace f4m_142a308f0 {
// src: PC_PDB_2019 0x142a308f0: fPerkHeavyArmorMasterSpeedMult. One definition, two functions: its dynamic initializer 0x142a308f0 and its atexit
// destructor 0x142ba2230.
SettingT<GameSettingCollection> fPerkHeavyArmorMasterSpeedMult("fPerkHeavyArmorMasterSpeedMult", 0.0f);
}   // namespace f4m_142a308f0

// @f4 0x142a30dc0
namespace f4m_142a30dc0 {
// src: PC_PDB_2019 0x142a30dc0: fPersAdmireResp. One definition, two functions: its dynamic initializer 0x142a30dc0 and its atexit
// destructor 0x142ba24f0.
SettingT<GameSettingCollection> fPersAdmireResp("fPersAdmireResp", 2.0f);
}   // namespace f4m_142a30dc0

// @f4 0x142a30e30
namespace f4m_142a30e30 {
// src: PC_PDB_2019 0x142a30e30: fPersAdmireStre. One definition, two functions: its dynamic initializer 0x142a30e30 and its atexit
// destructor 0x142ba2530.
SettingT<GameSettingCollection> fPersAdmireStre("fPersAdmireStre", 1.0f);
}   // namespace f4m_142a30e30

// @f4 0x142a30ea0
namespace f4m_142a30ea0 {
// src: PC_PDB_2019 0x142a30ea0: fPersAdmireWillp. One definition, two functions: its dynamic initializer 0x142a30ea0 and its atexit
// destructor 0x142ba2570.
SettingT<GameSettingCollection> fPersAdmireWillp("fPersAdmireWillp", -2.0f);
}   // namespace f4m_142a30ea0

// @f4 0x142a30f10
namespace f4m_142a30f10 {
// src: PC_PDB_2019 0x142a30f10: fPersBoastAggr. One definition, two functions: its dynamic initializer 0x142a30f10 and its atexit
// destructor 0x142ba25b0.
SettingT<GameSettingCollection> fPersBoastAggr("fPersBoastAggr", 10.0f);
}   // namespace f4m_142a30f10

// @f4 0x142a30ff0
namespace f4m_142a30ff0 {
// src: PC_PDB_2019 0x142a30ff0: fPersBoastEner. One definition, two functions: its dynamic initializer 0x142a30ff0 and its atexit
// destructor 0x142ba2630.
SettingT<GameSettingCollection> fPersBoastEner("fPersBoastEner", -1.0f);
}   // namespace f4m_142a30ff0
