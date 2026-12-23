// src/f4staging/f4blk_140f90000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f9d570
namespace f4m_140f9d570 {
// src: PDB 1.10.155 (function name, parameter names; class, member and method names, iterator and array layouts)

class bhkPhysicsSystem;
class NiAVObject;

// Private stand-ins until include/ has the types.

namespace
{
// src: PDB 1.10.155 (the size, 0x58)
struct ContactListenerData
{
    uint8_t unknown000[0x58];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aOther) const { return pCurrent != aOther.pCurrent; }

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

    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

    BSTArrayIterator operator+(unsigned int aIndex) const
    {
        return BSTArrayIterator(const_cast<T*>(this->pCurrent) + aIndex);
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and GetIndex with
// their parameters); an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void FUN_140fa0120(unsigned int aiIndex, unsigned int aiHowMany);  // Remove (src: PDB 1.10.155)
    void FUN_140fa0370(unsigned int aiIndex, unsigned int aiHowMany);  // RemoveFast (src: PDB 1.10.155)
};

struct BSTScrapSetNode
{
    bhkPhysicsSystem* values[6];
    BSTScrapSetNode* children[7];
    unsigned int count;
    uint32_t unknown06c;
};

// The nested functor the scrap set walk calls for each physics system (src: PDB 1.10.155 for its
// out-of-line call operator at the placeholder address, and for the captures its construction stores)
struct ScrapSetWalkFunctor
{
    bool& releasedRagdoll;
    bool& bshouldDelete;
    ContactListenerData& data;
    NiAVObject* ap3d;

    int FUN_140f9ceb0(bhkPhysicsSystem* apPhysicsSystem);  // its call operator (src: PDB 1.10.155)
};

int FUN_140f9de30(BSTScrapSetNode* apNode, ScrapSetWalkFunctor*& aFunctor);  // IterateNode (src: PDB 1.10.155)

struct BSTScrapSet
{
    void ForEach(ScrapSetWalkFunctor& aFunctor) const
    {
        ScrapSetWalkFunctor* pFunctor = &aFunctor;
        BSTScrapSetNode* node = pRootNode;
        if (node == 0 || node->count == 0)
            return;

        unsigned int count = node->count;
        BSTScrapSetNode** entry = node->children;
        bhkPhysicsSystem** value = node->values;
        do
        {
            if (*entry != 0 && FUN_140f9de30(*entry, pFunctor) != 1)
                return;
            if (pFunctor->FUN_140f9ceb0(*value) != 1)
                return;
            ++entry;
            ++value;
        }
        while (--count != 0);

        if (*entry != 0)
            FUN_140f9de30(*entry, pFunctor);
    }

    uint8_t unknown000[0x10];
    BSTScrapSetNode* pRootNode;
};

// src: PDB 1.10.155 (the captures, in offset order)
struct ReleaseRagdollFunctor
{
    bool& releasedRagdoll;
    BSTScrapSet& physicsSystemSet;
    NiAVObject* ap3d;

    bool operator()(ContactListenerData& aData, bool& bshouldDelete) const
    {
        ScrapSetWalkFunctor functor = { releasedRagdoll, bshouldDelete, aData, ap3d };
        physicsSystemSet.ForEach(functor);
        return !bshouldDelete;
    }
};

// src: PC_PDB_2019 0x140f9d570
void FUN_140f9d570(BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>* apArray,
                   const ReleaseRagdollFunctor& aFunctor,
                   bool abRemoveFast)
{
    BSTArrayIterator<ContactListenerData> it = apArray->begin();
    int bContinue = 1;  // Q14: holds the functor's continuation result, kept for the bytes (the PDB lists no such local); 566 B with it, 493 B without
    while (it != apArray->end() && bContinue == 1)
    {
        bool bshouldDelete = false;
        bContinue = aFunctor(*it, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
            {
                unsigned int index = apArray->GetIndex(it);  // Q14: holds the element index for the removal call and the iterator reset, kept for the bytes (the PDB lists no such local); 566 B with both index locals, 631 B with the index inlined
                apArray->FUN_140fa0370(index, 1);
                if (apArray->QEmpty())
                    it = apArray->end();
                else
                    it = apArray->begin() + index;
            }
            else
            {
                unsigned int index = apArray->GetIndex(it);  // Q14: holds the element index for the removal call and the iterator reset, kept for the bytes (the PDB lists no such local); 566 B with both index locals, 631 B with the index inlined
                apArray->FUN_140fa0120(index, 1);
                if (apArray->QEmpty())
                    it = apArray->end();
                else
                    it = apArray->begin() + index;
            }
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_140f9d570
