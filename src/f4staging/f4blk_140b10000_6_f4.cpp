// src/f4staging/f4blk_140b10000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b16ed0
namespace f4m_140b16ed0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    void* pData;
};

class TESBoundObject;

namespace ExamineConfirmMenu {

class InitData
{
public:
    virtual ~InitData() {}

    BSFixedString sConfirmText;
    BSFixedStringCS sItemName;
    int eType;
};

class __declspec(novtable) InitDataScrap : public InitData
{
public:
    virtual ~InitDataScrap();

    BSFixedStringCS ScrapSourceName;
    BSTArray<TESBoundObject*> ScrapResultsA;
};

// src: PC_PDB_2019 0x140b16ed0
InitDataScrap::~InitDataScrap()
{
}

}
}   // namespace f4m_140b16ed0
