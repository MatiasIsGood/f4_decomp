// src/f4staging/f4blk_140300000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"

// @f4 0x14030dc10
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14030dc10 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray() { Clear(); }

    void Clear(bool abFreeMemory = true)
    {
        if (this->data)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    // Calls the functor on each item until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& aFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
        if (size)
        {
            for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            {
                eResult = aFunctor(*it);
                if (eResult != BSContainer::CONTINUE)
                    break;
            }
        }
        return eResult;
    }

    uint32_t QSize() const { return size; }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve = 0) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

class NiAVObject;
class bhkPhysicsSystem;

// src: reasoned layout (a physics system and the indices of its bodies to recalculate, 0x28 bytes)
struct SystemIndex
{
    bhkPhysicsSystem* pSystem;
    BSScrapArray<uint32_t> indexA;
};

// The visitor that collects the physics systems under a node (it captures the collection array).
struct lambda_2f1ad5b44122da25ca388a139a66bf5a
{
    lambda_2f1ad5b44122da25ca388a139a66bf5a(BSScrapArray<SystemIndex>& arArray) : systemindexA(arArray) {}
    BSScrapArray<SystemIndex>& systemindexA;
};

// The per-system step (it captures the objects and the success flag).
struct lambda_ac199c06a82302c7c874d33ff4278b85
{
    lambda_ac199c06a82302c7c874d33ff4278b85(bool& abSuccess, NiAVObject* const (&aObjects)[1]) : bsuccess(abSuccess), arObjects(aObjects) {}
    bool& bsuccess;
    NiAVObject* const (&arObjects)[1];

    BSContainer::ForEachResult FUN_14030d870(SystemIndex& arEntry) const;   // its operator() (no map name)
    BSContainer::ForEachResult operator()(SystemIndex& arEntry) const { return FUN_14030d870(arEntry); }
};

namespace BSVisit
{
// BSVisit::TraverseScenegraphNPCollision<lambda_2f1ad5b44122da25ca388a139a66bf5a> (no map name)
BSContainer::ForEachResult FUN_14030dd50(NiAVObject* apObject, const lambda_2f1ad5b44122da25ca388a139a66bf5a& arFunctor);
}

namespace bhkUtilFunctions
{
template <class T>
bool RecalcPhysicsSystem(const T& arObjects);
}

// src: PC_PDB_2019 0x14030dc10
// Recalculates the physics systems found under the given objects; true when one of them was recalculated.
template <class T>
bool bhkUtilFunctions::RecalcPhysicsSystem(const T& arObjects)
{
    bool bsuccess = false;
    BSScrapArray<SystemIndex> systemindexA(8);
    for (auto pObject : arObjects)
        BSVisit::FUN_14030dd50(pObject, lambda_2f1ad5b44122da25ca388a139a66bf5a(systemindexA));
    // Q14: the size test is written here, before the step functor is built (the game stores its captures after the test)
    if (systemindexA.QSize())
        systemindexA.ForEach(lambda_ac199c06a82302c7c874d33ff4278b85(bsuccess, arObjects));
    return bsuccess;
}


template bool bhkUtilFunctions::RecalcPhysicsSystem<NiAVObject* [1]>(NiAVObject* const (&)[1]);
}   // namespace f4m_14030dc10
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
