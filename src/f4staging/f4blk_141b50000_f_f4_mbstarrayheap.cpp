// src/f4staging/f4blk_141b50000_f_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141b5f8e0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_141b5f8e0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x141b5f8e0

// Private stand-ins until include/ has the types.

class Archive;

// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex and the two Insert member
// templates with their parameters); the inline members with their bodies as the template defines them; an empty array
// gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    template <class Param>
    bool Insert(unsigned int aiIndex, Param aP0);

    template <class Param>
    BSTArrayIterator<T> Insert(BSTArrayIterator<T> aWhere, Param aP0);
};

// src: PDB 1.10.155
template <>
template <>
BSTArrayIterator<NiPointer<Archive> > BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Insert<Archive*>(
    BSTArrayIterator<NiPointer<Archive> > aWhere, Archive* aP0)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    if (!Insert<Archive*>(uiIndex, aP0))
        return end();
    return BSTArrayIterator<NiPointer<Archive> >(static_cast<NiPointer<Archive>*>(QBuffer()) + uiIndex);
}
}   // namespace f4m_141b5f8e0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
