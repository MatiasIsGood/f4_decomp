// src/f4staging/f4blk_140e60000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e66180
namespace f4m_140e66180 {
// ForEachResult, IteratorAt and the handle check below are reasoned names (ConditionalRemove, Remove, RemoveAt,
// RemoveFast, DestructItems, begin, end and ClearDetectionState are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Reference count at +0x08; slot 1 of the vtable frees the object when the count reaches zero.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }
    NiPointer(const NiPointer& aRhs) : pObject(aRhs.pObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// One slot of the handle manager's table (bit 26 = in use, bits 21-25 = age). Field names are guesses.
struct HandleEntry
{
    uint32_t uiBits;
    NiRefObject* pObject;   // the upper bits of its reference count hold its handle index
};

extern HandleEntry DAT_1438cd030[];   // handle manager entries

// The handle manager's inline check that a handle still names a live object (name is a guess).
static inline bool IsHandleValid(const uint32_t& auiHandle)
{
    const uint32_t uiIndex = auiHandle & 0x1fffff;
    const HandleEntry& kEntry = DAT_1438cd030[uiIndex];
    if ((kEntry.uiBits & (1 << 26)) == 0 || ((auiHandle ^ kEntry.uiBits) & 0x3e00000) != 0)
        return false;
    return (static_cast<uint32_t>(kEntry.pObject->refCount) >> 11) == uiIndex;
}

// A 4-byte time value copied by value (the copy goes through memory in the game's code); name is a guess.
struct TimeStamp
{
    float fTime;
};

// The object ActorKnowledge+0x28 points to (ClearDetectionState releases it). Names are guesses.
class DetectionState : public NiRefObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    TimeStamp kTimeStamp;   // compared with the current time; name is a guess
};

// Only the members this function uses; field names are guesses.
class ActorKnowledge : public NiRefObject
{
public:
    void ClearDetectionState();

    uint32_t uiUnknown10;               // meaning unknown
    uint32_t hTarget;                   // a handle, checked for validity; name is a guess
    uint64_t uiUnknown18;               // meaning unknown
    uint64_t uiUnknown20;               // meaning unknown
    NiPointer<DetectionState> spDetectionState;   // ClearDetectionState releases and clears it
};

extern float DAT_145ac7a08;   // current time (guess)
extern float DAT_143719c68;   // time-out (guess)

// The engine's array template. Its iterator (BSTArrayIterator in the symbols) has a copy constructor (the game's
// out-of-line BSTArray functions take it by reference) and a destructor.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(const iterator& aRhs) : pEntry(aRhs.pEntry) {}
        ~iterator() {}
        // Guess: the assignment operator is assumed to test for self-assignment.
        iterator& operator=(const iterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { if (size == 0) return iterator(0); return iterator(GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

private:
    // Matches the game's out-of-line DestructItems (0x140e6c410).
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }
public:
    // Destroys the entries and fills their place with the last ones (the game's copy is at 0x140e6da70).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

typedef BSTTuple<uint32_t, NiPointer<ActorKnowledge> > KnowledgeEntry;

// Stands in for the caller's lambda (its type has no source name, its name here is a guess): it removes the entries
// whose handle is no longer valid, and clears the detection state of the others when it has timed out.
struct RemoveInvalidKnowledge
{
    BSContainer::ForEachResult operator()(KnowledgeEntry& arEntry, bool& abRemove) const
    {
        ActorKnowledge* pKnowledge = arEntry.second;
        if (!IsHandleValid(pKnowledge->hTarget))
        {
            abRemove = true;
            return BSContainer::Continue;
        }
        NiPointer<DetectionState> spState(pKnowledge->spDetectionState);
        if (spState)
        {
            TimeStamp kStamp = spState->kTimeStamp;
            if (DAT_145ac7a08 - kStamp.fTime > DAT_143719c68)
                pKnowledge->ClearDetectionState();
        }
        abRemove = false;
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140e66180
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(*curr, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<KnowledgeEntry, BSTArrayHeapAllocator>::ConditionalRemove<RemoveInvalidKnowledge>(const RemoveInvalidKnowledge& aFunctor, bool abRemoveFast);
}   // namespace f4m_140e66180
