// src/f4staging/f4blk_142a80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8d240
namespace f4m_142a8d240 {
// src: PC_PDB_2019 0x142a8d240: uVATSMouseLimbPickEdgeSwitch. One definition, two functions: its dynamic initializer 0x142a8d240 and its atexit
// destructor 0x142bd19c0.
SettingT<INISettingCollection> uVATSMouseLimbPickEdgeSwitch("uVATSMouseLimbPickEdgeSwitch:Interface", 20u);
}   // namespace f4m_142a8d240

// @f4 0x142a8d2a0
namespace f4m_142a8d2a0 {
// src: PC_PDB_2019 0x142a8d2a0: uVATSNumAutoMeleeHits. One definition, two functions: its dynamic initializer 0x142a8d2a0 and its atexit
// destructor 0x142bd1a00.
SettingT<INISettingCollection> uVATSNumAutoMeleeHits("uVATSNumAutoMeleeHits:VATS", 7u);
}   // namespace f4m_142a8d2a0

// @f4 0x142a8d300
namespace f4m_142a8d300 {
// src: PC_PDB_2019 0x142a8d300: uVATSNumAutoShots. One definition, two functions: its dynamic initializer 0x142a8d300 and its atexit
// destructor 0x142bd1a40.
SettingT<INISettingCollection> uVATSNumAutoShots("uVATSNumAutoShots:VATS", 3u);
}   // namespace f4m_142a8d300

// @f4 0x142a8d360
namespace f4m_142a8d360 {
// src: PC_PDB_2019 0x142a8d360: uVATSNumLongBurstShots. One definition, two functions: its dynamic initializer 0x142a8d360 and its atexit
// destructor 0x142bd1a80.
SettingT<INISettingCollection> uVATSNumLongBurstShots("uVATSNumLongBurstShots:VATS", 10u);
}   // namespace f4m_142a8d360

// @f4 0x142a8dad0
namespace f4m_142a8dad0 {
// src: PC_PDB_2019 0x142a8dad0: uModConsumptionSoundTime. One definition, two functions: its dynamic initializer 0x142a8dad0 and its atexit
// destructor 0x142bd1d50.
SettingT<INISettingCollection> uModConsumptionSoundTime("uModConsumptionSoundTime:Interface", 250u);
}   // namespace f4m_142a8dad0

// @f4 0x142a8dcd0
namespace f4m_142a8dcd0 {
// src: PC_PDB_2019 0x142a8dcd0: bWorkshopAutoSaveOnExit. One definition, two functions: its dynamic initializer 0x142a8dcd0 and its atexit
// destructor 0x142bd1e70.
SettingT<INISettingCollection> bWorkshopAutoSaveOnExit("bWorkshopAutoSaveOnExit:Workshop", false);
}   // namespace f4m_142a8dcd0
