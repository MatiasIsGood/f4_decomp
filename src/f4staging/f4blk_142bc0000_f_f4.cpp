// src/f4staging/f4blk_142bc0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bcf1d0
namespace f4m_142bcf1d0 {
// src: PC_PDB_2019 0x142a88420: fGamepadCursorSpeedPipboy_G. One definition, two functions: its dynamic initializer 0x142a88420 and its atexit
// destructor 0x142bcf1d0.
SettingT<INISettingCollection> fGamepadCursorSpeedPipboy_G("fGamepadCursorSpeed:Pipboy", 500.0f);
}   // namespace f4m_142bcf1d0

// @f4 0x142bcf210
namespace f4m_142bcf210 {
// src: PC_PDB_2019 0x142a884b0: fPipboyDeadZone. One definition, two functions: its dynamic initializer 0x142a884b0 and its atexit
// destructor 0x142bcf210.
SettingT<INISettingCollection> fPipboyDeadZone("fPipboyDeadZone:Interface", 0.85f);
}   // namespace f4m_142bcf210

// @f4 0x142bcf250
namespace f4m_142bcf250 {
// src: PC_PDB_2019 0x142a88520: fPipboyItemRotateSpeed. One definition, two functions: its dynamic initializer 0x142a88520 and its atexit
// destructor 0x142bcf250.
SettingT<INISettingCollection> fPipboyItemRotateSpeed("fPipboyItemRotateSpeed", 0.5f);
}   // namespace f4m_142bcf250

// @f4 0x142bcf290
namespace f4m_142bcf290 {
// src: PC_PDB_2019 0x142a88610: iPipboyColorB. One definition, two functions: its dynamic initializer 0x142a88610 and its atexit
// destructor 0x142bcf290.
SettingT<INISettingCollection> iPipboyColorB("iPipboyColorB", 23);
}   // namespace f4m_142bcf290

// @f4 0x142bcf2d0
namespace f4m_142bcf2d0 {
// src: PC_PDB_2019 0x142a88670: iPipboyColorG. One definition, two functions: its dynamic initializer 0x142a88670 and its atexit
// destructor 0x142bcf2d0.
SettingT<INISettingCollection> iPipboyColorG("iPipboyColorG", 255);
}   // namespace f4m_142bcf2d0

// @f4 0x142bcf310
namespace f4m_142bcf310 {
// src: PC_PDB_2019 0x142a886d0: iPipboyColorR. One definition, two functions: its dynamic initializer 0x142a886d0 and its atexit
// destructor 0x142bcf310.
SettingT<INISettingCollection> iPipboyColorR("iPipboyColorR", 20);
}   // namespace f4m_142bcf310

// @f4 0x142bcfad0
namespace f4m_142bcfad0 {
// src: PC_PDB_2019 0x142a89e10: uPlayBinkMenuSkipWindow. One definition, two functions: its dynamic initializer 0x142a89e10 and its atexit
// destructor 0x142bcfad0.
SettingT<INISettingCollection> uPlayBinkMenuSkipWindow("uPlayBinkMenuSkipWindow:Interface", 3000u);
}   // namespace f4m_142bcfad0

// @f4 0x142bcfc40
namespace f4m_142bcfc40 {
// src: PC_PDB_2019 0x142a8a180: fPrompt_DurationSecs. One definition, two functions: its dynamic initializer 0x142a8a180 and its atexit
// destructor 0x142bcfc40.
SettingT<INISettingCollection> fPrompt_DurationSecs("fPrompt_DurationSecs:Interface", 20.0f);
}   // namespace f4m_142bcfc40

// @f4 0x142bcfc80
namespace f4m_142bcfc80 {
// src: PC_PDB_2019 0x142a8a1f0: fPrompt_HoldDownSecs. One definition, two functions: its dynamic initializer 0x142a8a1f0 and its atexit
// destructor 0x142bcfc80.
SettingT<INISettingCollection> fPrompt_HoldDownSecs("fPrompt_HoldDownSecs:Interface", 0.3f);
}   // namespace f4m_142bcfc80
