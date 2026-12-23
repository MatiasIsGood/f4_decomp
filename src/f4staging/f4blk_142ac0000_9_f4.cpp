// src/f4staging/f4blk_142ac0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac9280
namespace f4m_142ac9280 {
// src: PC_PDB_2019 0x142ac9280: fUIPowerArmorGeometry_TranslateY. One definition, two functions: its dynamic initializer 0x142ac9280 and its atexit
// destructor 0x142bf2110.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY("fUIPowerArmorGeometry_TranslateY:Interface", 350.0f);
}   // namespace f4m_142ac9280

// @f4 0x142ac9450
namespace f4m_142ac9450 {
// src: PC_PDB_2019 0x142ac9450: iFavoritesDisplayTime. One definition, two functions: its dynamic initializer 0x142ac9450 and its atexit
// destructor 0x142bf21d0.
SettingT<GameSettingCollection> iFavoritesDisplayTime("iFavoritesDisplayTime:Interface", 3000);
}   // namespace f4m_142ac9450

// @f4 0x142ac94b0
namespace f4m_142ac94b0 {
// src: PC_PDB_2019 0x142ac94b0: iHUDColorAltWarningB. One definition, two functions: its dynamic initializer 0x142ac94b0 and its atexit
// destructor 0x142bf2210.
SettingT<INISettingCollection> iHUDColorAltWarningB("iHUDColorAltWarningB:Interface", 0);
}   // namespace f4m_142ac94b0

// @f4 0x142ac9510
namespace f4m_142ac9510 {
// src: PC_PDB_2019 0x142ac9510: iHUDColorAltWarningG. One definition, two functions: its dynamic initializer 0x142ac9510 and its atexit
// destructor 0x142bf2250.
SettingT<INISettingCollection> iHUDColorAltWarningG("iHUDColorAltWarningG:Interface", 242);
}   // namespace f4m_142ac9510

// @f4 0x142ac9720
namespace f4m_142ac9720 {
// src: PC_PDB_2019 0x142ac9720: iHUDColorWarningB. One definition, two functions: its dynamic initializer 0x142ac9720 and its atexit
// destructor 0x142bf2390.
SettingT<INISettingCollection> iHUDColorWarningB("iHUDColorWarningB:Interface", 55);
}   // namespace f4m_142ac9720

// @f4 0x142ac9780
namespace f4m_142ac9780 {
// src: PC_PDB_2019 0x142ac9780: iHUDColorWarningG. One definition, two functions: its dynamic initializer 0x142ac9780 and its atexit
// destructor 0x142bf23d0.
SettingT<INISettingCollection> iHUDColorWarningG("iHUDColorWarningG:Interface", 86);
}   // namespace f4m_142ac9780

// @f4 0x142ac9840
namespace f4m_142ac9840 {
// src: PC_PDB_2019 0x142ac9840: iHUDElementDisplayTime. One definition, two functions: its dynamic initializer 0x142ac9840 and its atexit
// destructor 0x142bf2450.
SettingT<GameSettingCollection> iHUDElementDisplayTime("iHUDElementDisplayTime", 5000);
}   // namespace f4m_142ac9840

// @f4 0x142ac9c80
namespace f4m_142ac9c80 {
// src: PC_PDB_2019 0x142ac9c80: sPowerArmorGeometryNif. One definition, two functions: its dynamic initializer 0x142ac9c80 and its atexit
// destructor 0x142bf24d0.
SettingT<INISettingCollection> sPowerArmorGeometryNif("sPowerArmorGeometryNif:Interface", "Interface/Objects/PADashDials01.nif");
}   // namespace f4m_142ac9c80

// @f4 0x142ac9ce0
namespace f4m_142ac9ce0 {
// src: PC_PDB_2019 0x142ac9ce0: uLocationTextThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142ac9ce0 and its atexit
// destructor 0x142bf2510.
SettingT<INISettingCollection> uLocationTextThrottleTimeMS("uLocationTextThrottleTimeMS:Interface", 30000u);
}   // namespace f4m_142ac9ce0

// @f4 0x142ac9d40
namespace f4m_142ac9d40 {
// src: PC_PDB_2019 0x142ac9d40: uPAEmergencyLIghtBlinkTimer. One definition, two functions: its dynamic initializer 0x142ac9d40 and its atexit
// destructor 0x142bf2550.
SettingT<INISettingCollection> uPAEmergencyLIghtBlinkTimer("uPAEmergencyLIghtBlinkTimer", 1000u);
}   // namespace f4m_142ac9d40

// @f4 0x142ac9f40
namespace f4m_142ac9f40 {
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
}   // namespace f4m_142ac9f40

// @f4 0x142ac9fc0
namespace f4m_142ac9fc0 {
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
}   // namespace f4m_142ac9fc0
