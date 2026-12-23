// src/f4staging/f4blk_140dd0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140dd4880
namespace f4m_140dd4880 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (AITimeStamp, 4 bytes)
class AITimeStamp
{
public:
    explicit AITimeStamp(float afTime) : fTime(afTime) {}

    float fTime;
};

enum FIGHT_REACTION
{
    FIGHT_REACTION_UNCACHED = 4,
};

// src: PC_PDB_2019 (ActorKnowledge: the cached fight reaction at 0x18 and its time at 0x1c; names assumed)
class ActorKnowledge
{
public:
    // Forgets the cached fight reaction.
    void ClearCachedFightReaction()
    {
        eCachedFightReaction = FIGHT_REACTION_UNCACHED;
        CachedFightReactionTime = AITimeStamp(-3.402823466e+38F);
    }

    char cData[0x18];
    FIGHT_REACTION eCachedFightReaction;
    AITimeStamp CachedFightReactionTime;
};

class Actor;

// An actor's knowledge entry of its process.
struct KnowledgeEntry
{
    unsigned int hActor;
    ActorKnowledge* pKnowledge;
};

enum PROCESS_LEVEL
{
    PROCESS_LEVEL_HIGH = 0,
};

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    PROCESS_LEVEL GetProcessLevel() const { return static_cast<PROCESS_LEVEL>(ucProcessLevel); }

    void ForceDetectionUpdate();
    ActorKnowledge* GetActorKnowledge(Actor* apActor) const;
    BSReadWriteLock* FUN_140e4ba40() const;                       // AIProcess::QKnowledgeArray (its lock)
    const BSTArray<KnowledgeEntry>* FUN_140e4ba60() const;        // AIProcess::QKnowledgeArray

    template <class F>
    void ForEachActorKnowledge(F& arFunctor);

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
    char cData[0xdf - 0x18];
    unsigned char ucProcessLevel;
};

// Forgets the cached fight reaction of each knowledge entry.  src: PC_PDB_2019 (ClearKnowledgeCachedFightReactionFunctor)
class ClearKnowledgeCachedFightReactionFunctor
{
public:
    void operator()(const KnowledgeEntry& arEntry)
    {
        arEntry.pKnowledge->ClearCachedFightReaction();
    }
};

// Runs the functor on each of the process's actor knowledge entries, under the knowledge lock.
// src: PC_PDB_2019 0x140dd4880
template <class F>
void AIProcess::ForEachActorKnowledge(F& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock kLock(*FUN_140e4ba40());
        const BSTArray<KnowledgeEntry>* pKnowledge = FUN_140e4ba60();
        for (BSTArray<KnowledgeEntry>::const_iterator it = pKnowledge->begin(), itEnd = pKnowledge->end(); it != itEnd; ++it)
            arFunctor(*it);
    }
}

template void AIProcess::ForEachActorKnowledge<ClearKnowledgeCachedFightReactionFunctor>(ClearKnowledgeCachedFightReactionFunctor& arFunctor);
}   // namespace f4m_140dd4880

// @f4 0x140dd4b90
namespace f4m_140dd4b90 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_140dc6a50(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140dd4b90(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_140dc6a50(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140dd4b90

// @f4 0x140dd4f80
namespace f4m_140dd4f80 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_140821250(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140dd4f80(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_140821250(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140dd4f80
