// src/f4staging/f4blk_142b50000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b50630
namespace f4m_142b50630 {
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

void FUN_142b50630()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142b50630

// @f4 0x142b50850
namespace f4m_142b50850 {
// src: PC_PDB_2019 0x142b50850: iWarningMinimumDiskSpaceSize. One definition, two functions: its dynamic initializer 0x142b50850 and its atexit
// destructor 0x142c0bd60.
SettingT<INISettingCollection> iWarningMinimumDiskSpaceSize("iWarningMinimumDiskSpaceSize:SaveGame", 26214400);
}   // namespace f4m_142b50850
