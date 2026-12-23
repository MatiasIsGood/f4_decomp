// src/f4staging/f4blk_142a80000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a830c0
namespace f4m_142a830c0 {
// src: PC_PDB_2019 0x142a830c0: fUIHUDGlass_TranslateX. One definition, two functions: its dynamic initializer 0x142a830c0 and its atexit
// destructor 0x142bcbd10.
SettingT<INISettingCollection> fUIHUDGlass_TranslateX("fUIHUDGlass_TranslateX:Interface", 0.0f);
}   // namespace f4m_142a830c0

// @f4 0x142a831a0
namespace f4m_142a831a0 {
// src: PC_PDB_2019 0x142a831a0: fUIHUDGlass_TranslateZ. One definition, two functions: its dynamic initializer 0x142a831a0 and its atexit
// destructor 0x142bcbd90.
SettingT<INISettingCollection> fUIHUDGlass_TranslateZ("fUIHUDGlass_TranslateZ:Interface", 0.0f);
}   // namespace f4m_142a831a0

// @f4 0x142a83890
namespace f4m_142a83890 {
// src: PC_PDB_2019 0x142a83890: fInspect3DScreenPositionX. One definition, two functions: its dynamic initializer 0x142a83890 and its atexit
// destructor 0x142bcc0c0.
SettingT<INISettingCollection> fInspect3DScreenPositionX("fInspect3DScreenPositionX:Interface", 0.5f);
}   // namespace f4m_142a83890

// @f4 0x142a83900
namespace f4m_142a83900 {
// src: PC_PDB_2019 0x142a83900: fInspect3DScreenPositionY. One definition, two functions: its dynamic initializer 0x142a83900 and its atexit
// destructor 0x142bcc100.
SettingT<INISettingCollection> fInspect3DScreenPositionY("fInspect3DScreenPositionY:Interface", 0.5f);
}   // namespace f4m_142a83900

// @f4 0x142a83970
namespace f4m_142a83970 {
// src: PC_PDB_2019 0x142a83970: fInspectItemScreenScale. One definition, two functions: its dynamic initializer 0x142a83970 and its atexit
// destructor 0x142bcc140.
SettingT<INISettingCollection> fInspectItemScreenScale("fInspectItemScreenScale:Interface", 1.5f);
}   // namespace f4m_142a83970

// @f4 0x142a839e0
namespace f4m_142a839e0 {
// src: PC_PDB_2019 0x142a839e0: fInspectModeMaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a839e0 and its atexit
// destructor 0x142bcc180.
SettingT<INISettingCollection> fInspectModeMaxZoomDistance("fInspectModeMaxZoomDistance:Interface", 42.5f);
}   // namespace f4m_142a839e0

// @f4 0x142a83a50
namespace f4m_142a83a50 {
// src: PC_PDB_2019 0x142a83a50: fInspectModeMinZoomDistance. One definition, two functions: its dynamic initializer 0x142a83a50 and its atexit
// destructor 0x142bcc1c0.
SettingT<INISettingCollection> fInspectModeMinZoomDistance("fInspectModeMinZoomDistance:Interface", -42.5f);
}   // namespace f4m_142a83a50

// @f4 0x142a83ac0
namespace f4m_142a83ac0 {
// src: PC_PDB_2019 0x142a83ac0: fInspectModePCControlsZoomMultiplier. One definition, two functions: its dynamic initializer 0x142a83ac0 and its atexit
// destructor 0x142bcc200.
SettingT<INISettingCollection> fInspectModePCControlsZoomMultiplier("fInspectModePCControlsZoomMultiplier:Interface", 3.0f);
}   // namespace f4m_142a83ac0

// @f4 0x142a83b30
namespace f4m_142a83b30 {
// src: PC_PDB_2019 0x142a83b30: fInspectModeThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a83b30 and its atexit
// destructor 0x142bcc240.
SettingT<INISettingCollection> fInspectModeThumbstickAxisMin("fInspectModeThumbstickAxisMin:Interface", 0.35f);
}   // namespace f4m_142a83b30

// @f4 0x142a83c10
namespace f4m_142a83c10 {
// src: PC_PDB_2019 0x142a83c10: fInspectModeTriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142a83c10 and its atexit
// destructor 0x142bcc2c0.
SettingT<INISettingCollection> fInspectModeTriggerRepeatRate("fInspectModeTriggerRepeatRate:Interface", 0.016666f);
}   // namespace f4m_142a83c10

// @f4 0x142a83c80
namespace f4m_142a83c80 {
// src: PC_PDB_2019 0x142a83c80: fInspectModeZoomDelta. One definition, two functions: its dynamic initializer 0x142a83c80 and its atexit
// destructor 0x142bcc300.
SettingT<INISettingCollection> fInspectModeZoomDelta("fInspectModeZoomDelta:Interface", 20.0f);
}   // namespace f4m_142a83c80
