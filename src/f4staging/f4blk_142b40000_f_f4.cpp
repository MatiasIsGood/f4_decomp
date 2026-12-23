// src/f4staging/f4blk_142b40000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142b4f420
namespace f4m_142b4f420 {
// src: PC_PDB_2019 0x142b4f420: bDoRadialBlur. One definition, two functions: its dynamic initializer 0x142b4f420 and its atexit
// destructor 0x142c0b570.
SettingT<INISettingCollection> bDoRadialBlur("bDoRadialBlur:Imagespace", true);
}   // namespace f4m_142b4f420

// @f4 0x142b4f480
namespace f4m_142b4f480 {
// src: PC_PDB_2019 0x142b4f480: iRadialBlurLevel. One definition, two functions: its dynamic initializer 0x142b4f480 and its atexit
// destructor 0x142c0b5b0.
SettingT<INISettingCollection> iRadialBlurLevel("iRadialBlurLevel:Imagespace", 0);
}   // namespace f4m_142b4f480

// @f4 0x142b4f540
namespace f4m_142b4f540 {
// src: PC_PDB_2019 0x142b4f540: bAllowResourceReloading. One definition, two functions: its dynamic initializer 0x142b4f540 and its atexit
// destructor 0x142c0b610.
SettingT<INISettingCollection> bAllowResourceReloading("bAllowResourceReloading:General", true);
}   // namespace f4m_142b4f540

// @f4 0x142b4f6f0
namespace f4m_142b4f6f0 {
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

void FUN_142b4f6f0()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142b4f6f0

// @f4 0x142b4f970
namespace f4m_142b4f970 {
// src: PC_PDB_2019 0x142b4f970: bCompileOnRender. One definition, two functions: its dynamic initializer 0x142b4f970 and its atexit
// destructor 0x142c0b730.
SettingT<INISettingCollection> bCompileOnRender("bCompileOnRender:Display", true);
}   // namespace f4m_142b4f970

// @f4 0x142b4f9d0
namespace f4m_142b4f9d0 {
// src: PC_PDB_2019 0x142b4f9d0: bSimpleLightingMode. One definition, two functions: its dynamic initializer 0x142b4f9d0 and its atexit
// destructor 0x142c0b770.
SettingT<INISettingCollection> bSimpleLightingMode("bSimpleLighting:Display", false);
}   // namespace f4m_142b4f9d0

// @f4 0x142b4fa90
namespace f4m_142b4fa90 {
// src: PC_PDB_2019 0x142b4fa90: uiOrthoShadowFilter. One definition, two functions: its dynamic initializer 0x142b4fa90 and its atexit
// destructor 0x142c0b7d0.
SettingT<INIPrefSettingCollection> uiOrthoShadowFilter("uiOrthoShadowFilter:Display", 3u);
}   // namespace f4m_142b4fa90

// @f4 0x142b4faf0
namespace f4m_142b4faf0 {
// src: PC_PDB_2019 0x142b4faf0: uiShadowFilter. One definition, two functions: its dynamic initializer 0x142b4faf0 and its atexit
// destructor 0x142c0b810.
SettingT<INIPrefSettingCollection> uiShadowFilter("uiShadowFilter:Display", 3u);
}   // namespace f4m_142b4faf0

// @f4 0x142b4ff70
namespace f4m_142b4ff70 {
// src: PC_PDB_2019 0x142b4ff70: bDoDepthOfField. One definition, two functions: its dynamic initializer 0x142b4ff70 and its atexit
// destructor 0x142c0b9f0.
SettingT<INIPrefSettingCollection> bDoDepthOfField("bDoDepthOfField:Imagespace", true);
}   // namespace f4m_142b4ff70
