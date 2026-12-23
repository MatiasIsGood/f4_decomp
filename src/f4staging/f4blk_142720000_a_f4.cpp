// src/f4staging/f4blk_142720000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14272ada0
namespace f4m_14272ada0 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

// The scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

extern "C" void FUN_141b10fc0(BSTArrayBase* apBase);  // BSTArrayBase::~BSTArrayBase

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        T* pItems = static_cast<T*>(pBuffer);
        if (pItems)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                pItems[i].~T();
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace BSScript
{
    namespace UnlinkedTypes
    {
        struct PropertyGroupInfo
        {
            ~PropertyGroupInfo();

            BSFixedString sObjName;                     // 0x00
            BSFixedString sGroupName;                   // 0x08
            BSFixedString sDocString;                   // 0x10
            uint32_t uiUserFlags;                       // 0x18
            BSScrapArray<BSFixedString> PropertyNamesA; // 0x20
        };
    }
}

// src: PC_PDB_2019 0x14272ada0
BSScript::UnlinkedTypes::PropertyGroupInfo::~PropertyGroupInfo()
{
}
}   // namespace f4m_14272ada0
