// src/f4staging/f4blk_140ca0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ca9670
namespace f4m_140ca9670 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

class ScrapHeap;

// src: PC_PDB_2019 (class name and the bound members)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern char DAT_143788be8[];   // the scatter table's end-of-chain sentinel ("deadbeef")

// The engine's scatter-table hash map on the thread's scrap heap.  src: PC_PDB_2019 (class name).  Reasoned layout.
struct ScrapHashMap {
    // The scrap-heap allocator: the heap, then the entry block.  Reasoned layout.
    struct ScrapAllocator {
        ScrapAllocator() : pScrapHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()) {}

        ScrapHeap* pScrapHeap;
        void* pEntries;
    };

    ScrapHashMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(DAT_143788be8) { kAllocator.pEntries = nullptr; }

    unsigned __int64 uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    void* pSentinel;            // +0x18
    ScrapAllocator kAllocator;       // +0x20
};

// src: PC_PDB_2019 (class name; the lock calls are bound in the shared symbol map)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    volatile int iWriterThread;
    volatile int iLock;
};

// Holds a read lock for a scope.  src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

struct BGSInventoryItemArray;

// src: PC_PDB_2019 (class name).  Reasoned layout.
struct BGSInventoryList {
    char Unknown00[0x58];
    char kItems[0x20];             // +0x58  BSTArray<BGSInventoryItem>
    BSReadWriteLock kLock;         // +0x78
};

namespace {
    class ResistanceCollection;

    // The visitor handed to the inventory's ForEach: it captures the collection.  Reasoned name.
    struct CollectResistances {
        ResistanceCollection* pCollection;
    };
}

// BSTArray<BGSInventoryItem>::ForEach<lambda> (bound in the shared symbol map)
void FUN_140ca85e0(void* apItems, const CollectResistances& arVisitor);

// src: PC_PDB_2019 (class name).  Reasoned layout of the members read here.
class Actor {
public:
    char Unknown000[0xf8];
    BGSInventoryList* pInventoryList;   // +0xf8
    char Unknown100[0x200];
    void* pCurrentProcess;              // +0x300
};

namespace {

    // src: PC_PDB_2019 (class name)
    class ResistanceCollection {
    public:
        ResistanceCollection(const Actor* apTarget);

        ScrapHashMap kResistances;
    };

    // src: PC_PDB_2019 0x140ca9670
    ResistanceCollection::ResistanceCollection(const Actor* apTarget)
    {
        if (apTarget && apTarget->pCurrentProcess) {
            BGSInventoryList* pList = apTarget->pInventoryList;
            if (pList) {
                const CollectResistances kVisitor = { this };
                BSAutoReadLock kLocker(&pList->kLock);
                FUN_140ca85e0(pList->kItems, kVisitor);
            }
        }
    }

}  // namespace
}   // namespace f4m_140ca9670
