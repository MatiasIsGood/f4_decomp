// BSScrapArray.h: the scrap-heap allocator of BSScrapArray<T> = BSTArray<T, BSScrapArrayAllocator> (header wave 1,
// 1 Dec 2026; standards Q5: use it, do not redefine it). Layout from PC_PDB_2019 (24 bytes: the scrap heap, the buffer
// and its capacity; the PDB calls them pScrapHeap, pBuffer and uiAllocSize). Field names follow BSTArrayHeapAllocator's
// in BSTArray.h and the form 565 matched functions already used.
#pragma once
#include "BSTArray.h"

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
// 2 Dec 2026 (RedWatchWanderer's W015; PC_PDB_2019 lists 8 members, the same set as BSTArrayHeapAllocator's): the
// destructor, the non-const QBuffer and QAllocSize, inline as the image's kept copies show. The constructor that zeroes
// the three fields is opt-in, as BSTArray.h's are: the tree's units that store the fields by hand change with it, so
// write #define BSSCRAPARRAY_SPECIAL_MEMBERS before the first #include (the verifier then files the function in a staging
// unit of its own that defines it too).
class BSScrapArrayAllocator {
public:
#if defined(BSSCRAPARRAY_SPECIAL_MEMBERS)
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}                                              // 0x140013d30
#endif
    ~BSScrapArrayAllocator() {}                                                                             // 0x140013f20
    void* QBuffer() { return data; }                                                                        // 0x140011fd0
    uint32_t QAllocSize() const { return capacity; }                                                        // 0x140011fc0
    bool Allocate(uint32_t count, uint32_t itemSize);                                                      // 0x141b112d0
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);   // 0x141b11360
    void Deallocate();                                                                                      // 0x141b114b0
    const void* QBuffer() const;                                                                            // 0x140036310

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
