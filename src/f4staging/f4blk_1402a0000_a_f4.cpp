// src/f4staging/f4blk_1402a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1402aa110
namespace f4m_1402aa110 {
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

void FUN_141b0f450(MemoryManager* apManager, unsigned int* apFence);

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pData;
};

class BGSLocalizedString : public BSFixedStringCS
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class T>
    struct ArrayElementDeleter
    {
        ForEachResult operator()(T* apThing);
    };
}

namespace BGSCharacterTint
{
    class Template
    {
    public:
        class Entry;

        class Group
        {
        public:
            static void operator delete(void* apMemory)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(apMemory, false);
            }

            BGSLocalizedString Name;
            unsigned int ID;
            unsigned int ChargenIndex;
            BSTArray<Entry*> EntriesA;
        };
    };
}

// src: PC_PDB_2019 0x1402aa110
template <>
BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group>::operator()(BGSCharacterTint::Template::Group* apThing)
{
    delete apThing;
    return kContinue;
}
}   // namespace f4m_1402aa110
