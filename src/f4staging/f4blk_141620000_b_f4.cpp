// src/f4staging/f4blk_141620000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14162bbb0
namespace f4m_14162bbb0 {
// src: reasoned name unknown; kept as the placeholder.

class BSFixedString {
public:
    ~BSFixedString();
    void* pString;
};

class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

// The heap block of a scrap-heap array.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiCapacity;
};

void FUN_141b10fc0(BSTArrayBase* apArray);

// A scrap-heap array: frees its block when destroyed.
template <class T>
class ScrapArray14162bbb0 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~ScrapArray14162bbb0()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// Saved look-at modifier state: two arrays of saved values.
struct SavedLookAtData14162bbb0 {
    uint8_t unk00[0x10];
    ScrapArray14162bbb0<uint32_t> First;
    ScrapArray14162bbb0<uint32_t> Second;
};

// One slot: key, value and the chain link (null when the slot is empty).
struct Entry14162bbb0 {
    BSFixedString key;
    SavedLookAtData14162bbb0 value;
    Entry14162bbb0* pNext;
};

typedef void Visitor14162bbb0(const BSFixedString&, const SavedLookAtData14162bbb0&);

// A scatter table of saved look-at data on the scrap heap.
struct Table14162bbb0 {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    ScrapHeap* pHeap;
    Entry14162bbb0* pEntries;

    void FUN_14162bbb0(Visitor14162bbb0& arFunctor, bool abFreeMemory);
};

// Calls the functor on every entry and destroys it; optionally frees the entry block. The table ends up empty.
void Table14162bbb0::FUN_14162bbb0(Visitor14162bbb0& arFunctor, bool abFreeMemory)
{
    Entry14162bbb0* pEntry = pEntries;
    if (pEntry) {
        uint32_t uiCount = uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                arFunctor(pEntry->key, pEntry->value);
                pEntry->pNext = 0;
                pEntry->~Entry14162bbb0();
            }
            ++pEntry;
        }
        if (abFreeMemory) {
            pHeap->Deallocate(pEntries);
            uiSize = 0;
            pEntries = 0;
        }
    } else {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace f4m_14162bbb0
