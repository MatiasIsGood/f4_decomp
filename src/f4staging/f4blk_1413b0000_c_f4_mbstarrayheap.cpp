// src/f4staging/f4blk_1413b0000_c_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1413bc030
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1413bc030 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one st_Debug_EnableDetection passes to this ForEachActorKnowledge instance: it clears the
// detection state of every actor knowledge.
// src: PDB 1.10.155 (function name; class, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0);
// the game's code inlines it.// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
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
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (member, operator->)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (ClearDetectionState); a private stand-in until include/ has it
class ActorKnowledge
{
public:
    void ClearDetectionState();
};

// src: PDB 1.10.155 (LockForRead, UnlockRead; the size); a private stand-in until include/ has it
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (Lock and Unlock): the read-lock policy of the shared BSAutoLock; the parameter name is ours
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class HighProcessData;

// src: PDB 1.10.155 (pHigh, QKnowledgeLock, QKnowledgeArray, the member template ForEachActorKnowledge with its
// parameter); a private stand-in until include/ has it
class AIProcess
{
public:
    // AIProcess::QKnowledgeLock (src: PDB 1.10.155): the shared map does not name it
    BSReadWriteLock& FUN_140e4ba40();
    // AIProcess::QKnowledgeArray (src: PDB 1.10.155): the shared map does not name it
    BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>& FUN_140e4ba60();

    template <class KnowledgeFunctor>
    void ForEachActorKnowledge(KnowledgeFunctor& arFunctor);

    uint8_t unknown000[0x10];
    HighProcessData* pHigh;  // 10
    uint8_t unknown018[0xD0];
};

// src: PDB 1.10.155 (the closure (no captures), its call operator with the parameter arpKnowledge; the first parameter
// is unnamed in the PDB; the closure's name is ours): st_Debug_EnableDetection's lambda, after the game's own copy of
// its call operator (0x1413b9750)
struct DetectionStateClearer
{
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge>& arpKnowledge) const
    {
        arpKnowledge->ClearDetectionState();
        return BSContainer::Continue;
    }
};

// The instance is written as its explicit specialization; the body is the template's: while the process has its
// high-level data, every actor knowledge is passed to the functor under the knowledge lock (read).
template <>
void AIProcess::ForEachActorKnowledge<DetectionStateClearer>(DetectionStateClearer& arFunctor)
{
    if (pHigh)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(FUN_140e4ba40());
        FUN_140e4ba60().ForEach([&arFunctor](const BSTTuple<unsigned int, NiPointer<ActorKnowledge> >& arTuple)
                                    -> BSContainer::ForEachResult { return arFunctor(arTuple.First, arTuple.Second); });
    }
}
}   // namespace f4m_1413bc030
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
