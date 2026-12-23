// src/f4staging/f4blk_142ae0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142aed2e0
namespace f4m_142aed2e0 {
// src: PC_PDB_2019 0x142aed2e0: bGamepadEnable_G. One definition, two functions: its dynamic initializer 0x142aed2e0 and its atexit
// destructor 0x142bfd730.
SettingT<INIPrefSettingCollection> bGamepadEnable_G("bGamepadEnable:General", true);
}   // namespace f4m_142aed2e0

// @f4 0x142aed340
namespace f4m_142aed340 {
// src: PC_PDB_2019 0x142aed340: bUseDebugGamepad. One definition, two functions: its dynamic initializer 0x142aed340 and its atexit
// destructor 0x142bfd770.
SettingT<INISettingCollection> bUseDebugGamepad("bUseDebugGamepad:General", false);
}   // namespace f4m_142aed340

// @f4 0x142aed3a0
namespace f4m_142aed3a0 {
// src: PC_PDB_2019 0x142aed3a0: iGamepadLight_PipboyLightB. One definition, two functions: its dynamic initializer 0x142aed3a0 and its atexit
// destructor 0x142bfd7b0.
SettingT<INISettingCollection> iGamepadLight_PipboyLightB("uiPipboyLightB:GamepadLight", 0u);
}   // namespace f4m_142aed3a0

// @f4 0x142aed400
namespace f4m_142aed400 {
// src: PC_PDB_2019 0x142aed400: iGamepadLight_PipboyLightG. One definition, two functions: its dynamic initializer 0x142aed400 and its atexit
// destructor 0x142bfd7f0.
SettingT<INISettingCollection> iGamepadLight_PipboyLightG("uiPipboyLightG:GamepadLight", 255u);
}   // namespace f4m_142aed400

// @f4 0x142aed460
namespace f4m_142aed460 {
// src: PC_PDB_2019 0x142aed460: iGamepadLight_PipboyLightR. One definition, two functions: its dynamic initializer 0x142aed460 and its atexit
// destructor 0x142bfd830.
SettingT<INISettingCollection> iGamepadLight_PipboyLightR("uiPipboyLightR:GamepadLight", 0u);
}   // namespace f4m_142aed460

// @f4 0x142aed4c0
namespace f4m_142aed4c0 {
// src: PC_PDB_2019 0x142aed4c0: iGamepadLight_PowerArmorB. One definition, two functions: its dynamic initializer 0x142aed4c0 and its atexit
// destructor 0x142bfd870.
SettingT<INISettingCollection> iGamepadLight_PowerArmorB("uiPowerArmorB:GamepadLight", 0u);
}   // namespace f4m_142aed4c0

// @f4 0x142aed520
namespace f4m_142aed520 {
// src: PC_PDB_2019 0x142aed520: iGamepadLight_PowerArmorG. One definition, two functions: its dynamic initializer 0x142aed520 and its atexit
// destructor 0x142bfd8b0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorG("uiPowerArmorG:GamepadLight", 173u);
}   // namespace f4m_142aed520

// @f4 0x142aed580
namespace f4m_142aed580 {
// src: PC_PDB_2019 0x142aed580: iGamepadLight_PowerArmorLightB. One definition, two functions: its dynamic initializer 0x142aed580 and its atexit
// destructor 0x142bfd8f0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightB("uiPowerArmorLightB:GamepadLight", 255u);
}   // namespace f4m_142aed580

// @f4 0x142aed5e0
namespace f4m_142aed5e0 {
// src: PC_PDB_2019 0x142aed5e0: iGamepadLight_PowerArmorLightG. One definition, two functions: its dynamic initializer 0x142aed5e0 and its atexit
// destructor 0x142bfd930.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightG("uiPowerArmorLightG:GamepadLight", 255u);
}   // namespace f4m_142aed5e0

// @f4 0x142aed640
namespace f4m_142aed640 {
// src: PC_PDB_2019 0x142aed640: iGamepadLight_PowerArmorLightR. One definition, two functions: its dynamic initializer 0x142aed640 and its atexit
// destructor 0x142bfd970.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightR("uiPowerArmorLightR:GamepadLight", 255u);
}   // namespace f4m_142aed640

// @f4 0x142aed6a0
namespace f4m_142aed6a0 {
// src: PC_PDB_2019 0x142aed6a0: iGamepadLight_PowerArmorR. One definition, two functions: its dynamic initializer 0x142aed6a0 and its atexit
// destructor 0x142bfd9b0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorR("uiPowerArmorR:GamepadLight", 255u);
}   // namespace f4m_142aed6a0

// @f4 0x142aed7d0
namespace f4m_142aed7d0 {
// src: PC_PDB_2019 0x142aed7d0: fLThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed7d0 and its atexit
// destructor 0x142bfda50.
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
}   // namespace f4m_142aed7d0

// @f4 0x142aed840
namespace f4m_142aed840 {
// src: PC_PDB_2019 0x142aed840: fLThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed840 and its atexit
// destructor 0x142bfda90.
SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);
}   // namespace f4m_142aed840

// @f4 0x142aed8b0
namespace f4m_142aed8b0 {
// src: PC_PDB_2019 0x142aed8b0: fRThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed8b0 and its atexit
// destructor 0x142bfdad0.
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);
}   // namespace f4m_142aed8b0

// @f4 0x142aedae0
namespace f4m_142aedae0 {
// src: PC_PDB_2019 0x142aedae0: uRepeatsUntilShort. One definition, two functions: its dynamic initializer 0x142aedae0 and its atexit
// destructor 0x142bfdc10.
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);
}   // namespace f4m_142aedae0

// @f4 0x142aedb40
namespace f4m_142aedb40 {
// src: PC_PDB_2019 0x142aedb40: bBackgroundMouse_G. One definition, two functions: its dynamic initializer 0x142aedb40 and its atexit
// destructor 0x142bfdc50.
SettingT<INISettingCollection> bBackgroundMouse_G("bBackgroundMouse:Controls", false);
}   // namespace f4m_142aedb40

// @f4 0x142aede60
namespace f4m_142aede60 {
// The imported constructor of std::locale::id (msvcp110), declared out of line so the call goes through the import.
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 aVal = 0);
            unsigned __int64 _Id;
        };
    };
}

// Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code. Name unknown.
extern std::locale::id DAT_145a73898;

void FUN_142aede60()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142aede60
