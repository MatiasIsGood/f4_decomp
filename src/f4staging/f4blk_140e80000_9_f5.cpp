// src/f4staging/f4blk_140e80000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140e89d40
namespace f4m_140e89d40 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The commanded actor's AI state; only the priority the search compares is named.
struct CommandedActorState
{
    char cPad00[0x78];
    float fPriority;   // 0x78
};

// src: PC_PDB_2019 (CommandedActorData, 16 bytes: the actor's handle, then its state)
struct CommandedActorData
{
    unsigned int hCommandedActor;      // 0x00 BSPointerHandle<Actor>
    CommandedActorState* pState;       // 0x08
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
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
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};
namespace
{
// Finds the commanded actor entry that matches the query (and stops there), else keeps the one with the highest priority.
// src: PC_PDB_2019 (`anonymous namespace'::SearchCommandedActorsFunctor)
class SearchCommandedActorsFunctor
{
public:
    BSContainer::ForEachResult operator()(CommandedActorData& arData)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arData.hCommandedActor == pQuery->hCommandedActor && arData.pState == pQuery->pState)
        {
            bFound = true;
            pBest = 0;
            eResult = BSContainer::kStop;
        }
        else if (!pBest || !arData.pState || (pBest->pState && arData.pState->fPriority > pBest->pState->fPriority))
        {
            pBest = &arData;
        }
        return eResult;
    }

    CommandedActorData* pBest;           // 0x00
    const CommandedActorData* pQuery;    // 0x08
    bool bFound;                         // 0x10
};
}

// src: PC_PDB_2019 0x140e89d40
template BSContainer::ForEachResult BSTArray<CommandedActorData, BSTArrayHeapAllocator>::ForEach<SearchCommandedActorsFunctor>(SearchCommandedActorsFunctor& arFunctor);
}   // namespace f4m_140e89d40
