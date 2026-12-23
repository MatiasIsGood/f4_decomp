// src/f4staging/f4blk_142ac0000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ace570
namespace f4m_142ace570 {
// src: PC_PDB_2019 0x142ace570: fFavoritesGamepadDelay. One definition, two functions: its dynamic initializer 0x142ace570 and its atexit
// destructor 0x142bf5090.
SettingT<INISettingCollection> fFavoritesGamepadDelay("fFavoritesGamepadDelay:Controls", 0.3f);
}   // namespace f4m_142ace570

// @f4 0x142ace5e0
namespace f4m_142ace5e0 {
// src: PC_PDB_2019 0x142ace5e0: fKeyboardRepeatDelay_G. One definition, two functions: its dynamic initializer 0x142ace5e0 and its atexit
// destructor 0x142bf50d0.
SettingT<INISettingCollection> fKeyboardRepeatDelay_G("fKeyboardRepeatDelay:Controls", 0.3f);
}   // namespace f4m_142ace5e0

// @f4 0x142ace650
namespace f4m_142ace650 {
// src: PC_PDB_2019 0x142ace650: fKeyboardRepeatRate_G. One definition, two functions: its dynamic initializer 0x142ace650 and its atexit
// destructor 0x142bf5110.
SettingT<INISettingCollection> fKeyboardRepeatRate_G("fKeyboardRepeatRate:Controls", 0.05f);
}   // namespace f4m_142ace650

// @f4 0x142ace700
namespace f4m_142ace700 {
// src: PC_PDB_2019 0x142ace700: fPermitPipboyInvocationTimer. One definition, two functions: its dynamic initializer 0x142ace700 and its atexit
// destructor 0x142bf5150.
SettingT<INISettingCollection> fPermitPipboyInvocationTimer("fPipboyZoomDelay:Controls", 0.18f);
}   // namespace f4m_142ace700

// @f4 0x142ace770
namespace f4m_142ace770 {
// src: PC_PDB_2019 0x142ace770: fPipboyLightDelay. One definition, two functions: its dynamic initializer 0x142ace770 and its atexit
// destructor 0x142bf5190.
SettingT<INISettingCollection> fPipboyLightDelay("fPipboyLightDelay:Controls", 0.3f);
}   // namespace f4m_142ace770
