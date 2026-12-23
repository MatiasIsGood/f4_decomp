// src/f4staging/f4blk_142af0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142af5280
namespace f4m_142af5280 {
// src: PC_PDB_2019 0x142af5280: bAutoViewDistance. One definition, two functions: its dynamic initializer 0x142af5280 and its atexit
// destructor 0x142bfe9a0.
SettingT<INISettingCollection> bAutoViewDistance("bAutoViewDistance:Display", false);
}   // namespace f4m_142af5280

// @f4 0x142af52e0
namespace f4m_142af52e0 {
// src: PC_PDB_2019 0x142af52e0: iAutoViewHiFrameRate. One definition, two functions: its dynamic initializer 0x142af52e0 and its atexit
// destructor 0x142bfe9e0.
SettingT<INISettingCollection> iAutoViewHiFrameRate("iAutoViewHiFrameRate:Display", 40);
}   // namespace f4m_142af52e0

// @f4 0x142af5340
namespace f4m_142af5340 {
// src: PC_PDB_2019 0x142af5340: iAutoViewLowFrameRate. One definition, two functions: its dynamic initializer 0x142af5340 and its atexit
// destructor 0x142bfea20.
SettingT<INISettingCollection> iAutoViewLowFrameRate("iAutoViewLowFrameRate:Display", 20);
}   // namespace f4m_142af5340

// @f4 0x142af53a0
namespace f4m_142af53a0 {
// src: PC_PDB_2019 0x142af53a0: iAutoViewMinDistance. One definition, two functions: its dynamic initializer 0x142af53a0 and its atexit
// destructor 0x142bfea60.
SettingT<INISettingCollection> iAutoViewMinDistance("iAutoViewMinDistance:Display", 2000);
}   // namespace f4m_142af53a0

// @f4 0x142af5580
namespace f4m_142af5580 {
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
extern std::locale::id DAT_145a73890;

void FUN_142af5580()
{
    new (&DAT_145a73890) std::locale::id(0);
}
}   // namespace f4m_142af5580

// @f4 0x142af5590
namespace f4m_142af5590 {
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

void FUN_142af5590()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142af5590
