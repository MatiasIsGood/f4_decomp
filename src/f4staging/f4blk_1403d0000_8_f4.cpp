// src/f4staging/f4blk_1403d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403d8db0
namespace f4m_1403d8db0 {
// src: PC_PDB_2019 0x1403d8db0

class NiAVObject;
class BSTriShape;
class ScrapHeap;

template<class T>
class NiPointer;

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void Deallocate(void* apBlock) const;
};

template<class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T Items[N];
        Page* pNext;
    };

    ~BSTObjectArena();

    inline void FreeHeadPage(bool abFreeMemory)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = pNext->Items;
        }
        if (abFreeMemory) {
            Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNext;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

struct ChunkQueue_1403d49f0 {
    uint64_t pad0[8];
    ~ChunkQueue_1403d49f0();
};

struct CollectedObjectData {
    BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32> triShapes;
    BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> objects;
    ChunkQueue_1403d49f0 leafAnimNodes;
};

void FUN_1403d8db0(BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>* arena, bool abFreeMemory)
{
    while (arena->Size != 0) {
        arena->pCurrHeadPos->~CollectedObjectData();
        arena->pCurrHeadPos += 1;
        if (arena->pCurrHeadPos >= arena->pHead->Items + 64) {
            arena->FreeHeadPage(abFreeMemory);
        }
        --arena->Size;
    }
    while (arena->pHead != 0) {
        arena->FreeHeadPage(abFreeMemory);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    if (abFreeMemory) {
        while (arena->pAvail != 0) {
            BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>::Page* pNext = arena->pAvail->pNext;
            arena->Deallocate(arena->pAvail);
            arena->pAvail = pNext;
        }
    }
}
}   // namespace f4m_1403d8db0
