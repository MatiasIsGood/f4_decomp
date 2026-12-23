// src/f4staging/f4blk_142b30000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142b38110
namespace f4m_142b38110 {
// src: PC_PDB_2019 0x142b38110: bPreloadIntroSequence. One definition, two functions: its dynamic initializer 0x142b38110 and its atexit
// destructor 0x142c01c40.
SettingT<INISettingCollection> bPreloadIntroSequence("bPreloadIntroSequence:General", true);
}   // namespace f4m_142b38110

// @f4 0x142b38170
namespace f4m_142b38170 {
// src: PC_PDB_2019 0x142b38170: iIntroSequencePriority. One definition, two functions: its dynamic initializer 0x142b38170 and its atexit
// destructor 0x142c01c80.
SettingT<INISettingCollection> iIntroSequencePriority("iIntroSequencePriority:General", 3);
}   // namespace f4m_142b38170

// @f4 0x142b381d0
namespace f4m_142b381d0 {
// src: PC_PDB_2019 0x142b381d0: iPreloadSizeLimit. One definition, two functions: its dynamic initializer 0x142b381d0 and its atexit
// destructor 0x142c01cc0.
SettingT<INISettingCollection> iPreloadSizeLimit("iPreloadSizeLimit:General", 419430400);
}   // namespace f4m_142b381d0

// @f4 0x142b38230
namespace f4m_142b38230 {
// src: PC_PDB_2019 0x142b38230: iPreloadSizeLimitDefault. One definition, two functions: its dynamic initializer 0x142b38230 and its atexit
// destructor 0x142c01d00.
SettingT<INISettingCollection> iPreloadSizeLimitDefault("iPreloadSizeLimitDefault:General", 26214400);
}   // namespace f4m_142b38230

// @f4 0x142b38320
namespace f4m_142b38320 {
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

void FUN_142b38320()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142b38320

// @f4 0x142b38ce0
namespace f4m_142b38ce0 {
// src: PC_PDB_2019 0x142b38ce0: iFindMaxSpeedMinIterationCountSC. One definition, two functions: its dynamic initializer 0x142b38ce0 and its atexit
// destructor 0x142c02060.
SettingT<INISettingCollection> iFindMaxSpeedMinIterationCountSC("iFindMaxSpeedMinIterationCount:Pathfinding", 10);
}   // namespace f4m_142b38ce0

// @f4 0x142b38d80
namespace f4m_142b38d80 {
// src: PC_PDB_2019 0x142b38d80: bBackgroundPathing. One definition, two functions: its dynamic initializer 0x142b38d80 and its atexit
// destructor 0x142c020a0.
SettingT<INISettingCollection> bBackgroundPathing("bBackgroundPathing:Pathfinding", true);
}   // namespace f4m_142b38d80

// @f4 0x142b38de0
namespace f4m_142b38de0 {
// src: PC_PDB_2019 0x142b38de0: bDisableUnloadedPathsSC. One definition, two functions: its dynamic initializer 0x142b38de0 and its atexit
// destructor 0x142c020e0.
SettingT<INISettingCollection> bDisableUnloadedPathsSC("bDisableUnloadedPaths:Pathfinding", false);
}   // namespace f4m_142b38de0

// @f4 0x142b38f10
namespace f4m_142b38f10 {
// src: PC_PDB_2019 0x142b38f10: iMaxQueuedPathingRequests. One definition, two functions: its dynamic initializer 0x142b38f10 and its atexit
// destructor 0x142c02160.
SettingT<INISettingCollection> iMaxQueuedPathingRequests("iMaxQueuedPathingRequests:Pathfinding", 50);
}   // namespace f4m_142b38f10
