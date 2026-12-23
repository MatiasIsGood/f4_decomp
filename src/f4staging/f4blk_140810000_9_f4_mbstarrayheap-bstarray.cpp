// src/f4staging/f4blk_140810000_9_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140819b80
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140819b80 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140819b80 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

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

// src: PDB 1.10.155 (members, QBuffer with the body of the game's own copy 0x1402bf7f0); a private stand-in until
// include/ has it
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }

    void* pBuffer;
    unsigned int iAllocSize;
};

// src: PDB 1.10.155 (the nested allocator and its base); the nested class is defined out of class, as the lint
// otherwise compares its bare name with another shared header's (L0660)
template <unsigned int ByteAlignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

template <unsigned int ByteAlignment>
class BSTAlignedHeapArrayAllocator<ByteAlignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor, Clear and DestructItems with
// their parameters); the destructor and Clear with their bodies as the template defines them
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

private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <class Event>
class BSTEventSource;
class BSTransformDeltaEvent;

// src: PDB 1.10.155 (the members with destructors; the transforms, the reference handle and the state after the
// animation name are not used here); the destructor is the compiler's; a private stand-in until include/ has it
struct CharacterData
{
    uint8_t unknown000[0x100];
    BSFixedString sEventName;
    uint8_t unknown108[0x8];
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> DeltaTransformSourceA;
    BSFixedString AnimationName;
    uint8_t unknown130[0x20];
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Destroys the given run of
// items in place.
template <>
void BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int aiStartIndex,
                                                                                         unsigned int aiCount)
{
    CharacterData* item = static_cast<CharacterData*>(QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
    {
        item->~CharacterData();
        ++item;
    }
}
}   // namespace f4m_140819b80
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
