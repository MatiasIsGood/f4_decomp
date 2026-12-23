// src/f4staging/f4blk_142ae0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142aee240
namespace f4m_142aee240 {
class BSThread
{
public:
    BSThread();
    virtual ~BSThread();

    uint8_t data[0x48];
};

struct _FUN_141b52830
{
    _FUN_141b52830();

    uint8_t data[0x20];
};

namespace BSJobs
{
    class JobThread : public BSThread
    {
    public:
        struct Link
        {
            uint32_t uiNext;
            uint32_t uiValue;
        };

        JobThread() :
            uiA50(0),
            uiA58(0),
            uiA60(0),
            uiA68(0),
            uiA6C(0xFFFFFFFF),
            uiA70(0),
            bA74(false)
        {
            for (uint32_t i = 0; i < 63; ++i)
            {
                Links[i].uiNext = i + 1;  // Q14: store order picks the loop pointer anchor
                Links[i].uiValue = 0xFFFFFFFF;
            }
            *reinterpret_cast<uint64_t*>(&Links[63]) = 0xFFFFFFFFFFFFFFFFull;
        }
        virtual ~JobThread();

        _FUN_141b52830 Entries[64];
        Link Links[64];
        uint64_t uiA50;
        uint64_t uiA58;
        uint64_t uiA60;
        uint32_t uiA68;
        uint32_t uiA6C;
        uint32_t uiA70;
        volatile bool bA74;  // Q14: volatile places the byte store

        static JobThread ThreadA[32];
    };
}

// src: PC_PDB_2019 0x142aee240
BSJobs::JobThread BSJobs::JobThread::ThreadA[32];
}   // namespace f4m_142aee240

// @f4 0x142aee3b0
namespace f4m_142aee3b0 {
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

void FUN_142aee3b0()
{
    new (&DAT_145a73890) std::locale::id(0);
}
}   // namespace f4m_142aee3b0

// @f4 0x142aee3c0
namespace f4m_142aee3c0 {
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

void FUN_142aee3c0()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142aee3c0

// @f4 0x142aeebc0
namespace f4m_142aeebc0 {
// src: PC_PDB_2019 0x142aeebc0: bUseFlattenedBoneTree. One definition, two functions: its dynamic initializer 0x142aeebc0 and its atexit
// destructor 0x142bfdff0.
SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);
}   // namespace f4m_142aeebc0
