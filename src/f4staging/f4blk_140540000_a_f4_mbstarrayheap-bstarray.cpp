// src/f4staging/f4blk_140540000_a_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14054afd0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14054afd0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14054afd0 (function name)
// src: PDB 1.10.155 (class, base, member and method names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.


namespace BSStringPool
{
struct Entry;
}

// src: PDB 1.10.155 (member, the destructor)
class BSFixedString
{
public:
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor and Clear with its parameter);
// both with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (member, the destructor)
struct BSIntrusiveRefCounted
{
    ~BSIntrusiveRefCounted() {}

    unsigned int uiRefCount;
};

namespace BSScript
{
// src: PDB 1.10.155 (base, members, the destructor); a private stand-in until include/ has it
class PropertyGroupInfo : public BSIntrusiveRefCounted
{
public:
    ~PropertyGroupInfo();

private:
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint8_t unknown018[0x8];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
};
}

// The group's names are released by their own destructors: every property name and the array's block, then the
// documentation string and the group's name.
BSScript::PropertyGroupInfo::~PropertyGroupInfo()
{
}
}   // namespace f4m_14054afd0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
