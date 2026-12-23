// src/f4staging/f4blk_142530000_1_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142531a00
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142531a00 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after the addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142531a00 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the copy constructor and its parameter; the size, 0x30, with the alignment of its pointer
// members); a private stand-in until include/ has it
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLoc);

private:
    uint64_t unknown000[0x6];
};

// src: PDB 1.10.155 (members, the copy constructor and its parameter, with the body of the game's own copy
// 0x1425317e0); a private stand-in until include/ has it
class MovementAvoidBoxQuery
{
public:
    MovementAvoidBoxQuery(const MovementAvoidBoxQuery& arAvoidBoxQuery)
        : Location(arAvoidBoxQuery.Location),
          fRadius(arAvoidBoxQuery.fRadius),
          fHeightOffset(arAvoidBoxQuery.fHeightOffset),
          fZAngle(arAvoidBoxQuery.fZAngle)
    {
    }

private:
    BSPathingLocation Location;
    float fRadius;
    float fHeightOffset;
    float fZAngle;
};

class MovementAvoidBoxResultSignal;

// src: PDB 1.10.155 (members, the copy constructor and its parameter, with the body of the game's own copy
// 0x142531710); a private stand-in until include/ has it
class MovementAvoidBoxOperation
{
public:
    MovementAvoidBoxOperation(const MovementAvoidBoxOperation& arOperation)
        : iSenderID(arOperation.iSenderID),
          Query(arOperation.Query),
          pResult(arOperation.pResult)
    {
    }

private:
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize and Add with its parameter); the
// inline member with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(const T& aValue);

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element. A slot is added at the end (growing the
// block when it is full) and a copy of the given operation is built in it; the slot's index is returned, or
// 0xFFFFFFFF when nothing could be added.
template <>
unsigned int BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::Add(const MovementAvoidBoxOperation& aValue)
{
    unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(),
                                          sizeof(MovementAvoidBoxOperation));
    if (index != 0xFFFFFFFF)
        ConstructItems<const MovementAvoidBoxOperation&>(index, 1, aValue);
    return index;
}
}   // namespace f4m_142531a00
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
