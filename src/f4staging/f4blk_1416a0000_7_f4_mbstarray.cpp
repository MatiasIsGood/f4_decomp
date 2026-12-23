// src/f4staging/f4blk_1416a0000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x1416a7a30
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1416a7a30 {
#define BSTARRAY_SPECIAL_MEMBERS

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile long iLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);

    BSStringPool::Entry* pData;
};

namespace BSResource {
    // A loaded resource: the low 16 bits of the word at +8 count its handles; the word at +0xa is set while it is
    // tracked.
    class EntryBase {
    public:
        virtual void Vf00();
        virtual void Vf08();
        virtual void Vf10();
        virtual void OnLastHandleReleased();

        union {
            volatile long iCountAndFlags;
            struct {
                uint16_t usCount;
                uint16_t usTracked;
            };
        };
    };

    inline void AcquireHandle(EntryBase* apEntry)
    {
        if (apEntry && apEntry->usTracked) {
            long iOld;
            long iNew;
            do {
                iOld = apEntry->iCountAndFlags;
                iNew = (((iOld + 1) ^ iOld) & 0xffff) ^ iOld;
            } while (_InterlockedCompareExchange(&apEntry->iCountAndFlags, iNew, iOld) != iOld);
        }
    }

    inline void ReleaseHandle(EntryBase* apEntry)
    {
        if (apEntry && apEntry->usTracked) {
            long iOld;
            long iNew;
            do {
                iOld = apEntry->iCountAndFlags;
                iNew = (((iOld - 1) ^ iOld) & 0xffff) ^ iOld;
            } while (_InterlockedCompareExchange(&apEntry->iCountAndFlags, iNew, iOld) != iOld);
            if (!static_cast<uint16_t>(iNew))
                apEntry->OnLastHandleReleased();
        }
    }
}

struct IdleHandle {
    IdleHandle(IdleHandle& arOther) { void* p = arOther.pEntry; arOther.pEntry = 0; pEntry = p; }

    void* pEntry;
};

struct DataHandle {
    DataHandle() : pData(0) {}

    BSResource::EntryBase* pData;
};

struct LoadedIdle {
    LoadedIdle(const BSFixedString& arName, IdleHandle& arHandle, uint64_t auiAnimGraph)
        : kName(arName), kHandle(arHandle), uiIndex(0xffffffff), uiAnimGraph(auiAnimGraph)
    {
    }

    BSFixedString kName;
    IdleHandle kHandle;
    DataHandle kData;
    uint64_t uiIndex;
    uint64_t uiAnimGraph;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }
};

extern BSTArray<LoadedIdle> DAT_145b02f38;
extern BSReadWriteLock DAT_145b02f50;

// src: PC_PDB_2019 0x1416a7a30
unsigned int FUN_1416a7a30(const BSFixedString& arAnimationName, const IdleHandle& arIdleHandle, unsigned __int64 auiAnimGraph)
{
    MemoryContextScope kContext(0x73);
    BSAutoWriteLock kLock(DAT_145b02f50);

    uint32_t uiFound = 0xffffffff;
    for (uint32_t i = 0; uiFound == 0xffffffff; ++i) {
        if (i >= DAT_145b02f38.size)
            break;
        LoadedIdle* pData = DAT_145b02f38.GetData();
        if (pData[i].kHandle.pEntry == arIdleHandle.pEntry && auiAnimGraph == pData[i].uiAnimGraph)
            uiFound = i;
    }

    uint32_t uiIndex;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&DAT_145b02f38);
        uiIndex = DAT_145b02f38.AddUninitialized(kFunctor, DAT_145b02f38.capacity, sizeof(LoadedIdle));
    }
    if (uiIndex != 0xffffffff) {
        LoadedIdle* pNew = &DAT_145b02f38.GetData()[uiIndex];
        if (pNew)
            new (pNew) LoadedIdle(arAnimationName, const_cast<IdleHandle&>(arIdleHandle), auiAnimGraph);
    }

    if (uiFound != 0xffffffff) {
        LoadedIdle& rSource = DAT_145b02f38.GetData()[uiFound];
        LoadedIdle& rDest = DAT_145b02f38.GetData()[uiIndex];
        BSResource::AcquireHandle(rSource.kData.pData);
        BSResource::ReleaseHandle(rDest.kData.pData);
        rDest.kData.pData = rSource.kData.pData;
    }
    return uiIndex;
}
}   // namespace f4m_1416a7a30
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
