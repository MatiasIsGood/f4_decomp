// src/f4staging/f4blk_141b10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include "BSNonReentrantSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141b180c0
namespace f4m_141b180c0 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);

enum
{
    MEM_COMMIT = 0x1000,
    PAGE_READWRITE = 0x04,
};

namespace CompactingStore
{
    struct FreeBlock;
    struct BlockHeader;

    // The handle record of one stored allocation; free records are chained through the same slot.
    struct StoreBlock
    {
        union
        {
            void* pAddress;
            StoreBlock* pNext;
        };
        volatile unsigned int uiAccessFlags;
    };

    struct BSNonReentrantSpinLock
    {
        volatile long iLock;
    };

    class Store
    {
    public:
        StoreBlock* NewStoreBlock();


        void* pVTable;
        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[66];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
    };

    // src: PC_PDB_2019 0x141b180c0
    // Takes a block record from the free list, or carves one from the record area that grows down from the
    // top of the store, committing another 64 KB page of it when it runs out.
    StoreBlock* Store::NewStoreBlock()
    {
        StoreBlock* pBlock = pFreeStoreBlockList;
        if (pBlock)
        {
            pFreeStoreBlockList = pBlock->pNext;
        }
        else if (pNextStoreBlock > pStoreBlockMin)
        {
            pBlock = pNextStoreBlock;
            pNextStoreBlock = pBlock - 1;
        }
        else
        {
            char* pCommit = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStoreBlockMin) - 0x10000) & 0xFFFF0000u);
            if (pCommit >= pAllocEnd && VirtualAlloc(pCommit, 0x10000, MEM_COMMIT, PAGE_READWRITE))
            {
                pStoreBlockMin -= pStoreBlockMin - reinterpret_cast<StoreBlock*>(pCommit);
                pBlock = pNextStoreBlock;
                pNextStoreBlock = pBlock - 1;
            }
        }
        if (pBlock)
            pBlock->pNext = 0;
        return pBlock;
    }
}
}   // namespace f4m_141b180c0

// @f4 0x141b181b0
namespace f4m_141b181b0 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, unsigned long type, unsigned long protect);

namespace CompactingStore {

struct BlockHeader
{
    uint64_t uiSizeAndFlags;        // 0x00
};

struct FreeBlock : BlockHeader
{
    FreeBlock* pLeft;               // 0x08
    FreeBlock* pRight;              // 0x10
};

struct StoreBlock;

class Store
{
public:
    FreeBlock* AddPages(uint64_t auiAmount);

    virtual void Slot0();
    char pad08[8];
    void* pAllocBase;               // 0x10
    void* pAllocEndMin;             // 0x18
    void* pAllocEnd;                // 0x20
    void* pStoreEnd;                // 0x28
    BlockHeader* pLastBlock;        // 0x30
    char pad38[0x258 - 0x38];
    StoreBlock* pStoreBlockMin;     // 0x258
    char pad260[0x288 - 0x260];
    uint64_t uiFree;                // 0x288

private:
    void RemoveFreeBlock(BlockHeader* apBlock, uint64_t auiSize);
};

// src: PC_PDB_2019 0x141b181b0
FreeBlock* Store::AddPages(uint64_t auiAmount)
{
    FreeBlock* result = 0;
    BlockHeader* last = pLastBlock;
    bool lastIsFree = last && !(last->uiSizeAndFlags & 1);
    char* allocEnd = (char*)pAllocEnd;
    char* start = lastIsFree ? (char*)last : allocEnd;
    uint64_t limit = (uint64_t)pStoreBlockMin & 0xffff0000;
    char* newEnd = (char*)(((uint64_t)(start + auiAmount + 0x10017)) & 0xffff0000);
    uint64_t size = newEnd - allocEnd;
    if ((uint64_t)newEnd <= limit)
    {
        if (VirtualAlloc(allocEnd, size, 0x1000, 4))
        {
            BlockHeader* block = (BlockHeader*)start;
            if (lastIsFree)
                RemoveFreeBlock(block, block->uiSizeAndFlags);
            else
                pLastBlock = block;
            pAllocEnd = newEnd;
            block->uiSizeAndFlags = (uint32_t)(newEnd - start);
            result = (FreeBlock*)block;
            uiFree += size;
        }
    }
    return result;
}

}
}   // namespace f4m_141b181b0

// @f4 0x141b18290
namespace f4m_141b18290 {
struct BlockHeader_141b18290
{
    union {
        uint32_t size;                        
        uint64_t aligned;                     
    };
    BlockHeader_141b18290* prev;              
    BlockHeader_141b18290* next;              
};

struct Handle_141b18290
{
    uint8_t* userData;                        
    uint32_t marker;                          
    uint32_t unk0c;                           
};

struct Manager_141b18290
{
    uint64_t unk00;                           
    uint64_t unk08;                           
    uint64_t unk10;                           
    uint64_t unk18;                           
    uint64_t unk20;                           
    uint64_t unk28;                           
    uint64_t unk30;                           
    BlockHeader_141b18290* freeLists[66];     
    BlockHeader_141b18290* overflowList;      
    uint64_t unk250;                          
    uint64_t unk258;                          
    uint64_t unk260;                          
    Handle_141b18290* pendingHead;            
    uint64_t unk270;                          
    uint64_t availableBytes;                  
    uint32_t activeCount;                     
    uint32_t unk284;                          
    uint64_t allocatedBytes;                  
    uint32_t freeCount;                       
    uint32_t lastCounter;                     
};

void FUN_141b187a0(Manager_141b18290* manager);
void FUN_141b17fe0(Manager_141b18290* manager);

void FUN_141b18290(Manager_141b18290* manager, void* unused1, void* unused2, Handle_141b18290* handle)
{
    if (!handle)
        return;

    uint8_t* userData = handle->userData;
    BlockHeader_141b18290* header = (BlockHeader_141b18290*)((uint64_t*)userData - 2);
    uint32_t size = header->size & 0xfffffffc;
    uint32_t units = (uint32_t)(((uint64_t)size + 7) / 8);
    header->aligned = size;
    manager->allocatedBytes += size;
    uint32_t index = units - 1;

    BlockHeader_141b18290** bucket;
    if (index < 66)
        bucket = &manager->freeLists[index];
    else
        bucket = &manager->overflowList;

    if (*bucket) {
        header->next = *bucket;
        header->prev = (*bucket)->prev;
        (*bucket)->prev->next = header;
        (*bucket)->prev = header;
    } else {
        header->prev = header;
        header->next = header;
    }
    *bucket = header;

    ++manager->freeCount;
    manager->availableBytes -= size;
    --manager->activeCount;
    FUN_141b187a0(manager);
    FUN_141b17fe0(manager);

    handle->marker = 0xffffffff;
    handle->userData = (uint8_t*)manager->pendingHead;
    manager->pendingHead = handle;
    manager->lastCounter = 0;
}
}   // namespace f4m_141b18290

// @f4 0x141b18380
namespace f4m_141b18380 {
// src: reasoned
namespace CompactingStore {
struct FreeBlock {
    unsigned __int64 uiSize;
    FreeBlock* pPrev;
    FreeBlock* pNext;
};
struct BlockHeader { unsigned __int64 uiSize; };
class Store {
public:
    char pad0[56];
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    char pad1[56];
    unsigned int uiNumFreeBlocks;
    void RemoveFreeBlock(BlockHeader* apFreeBlock, unsigned __int64 auiSize);
};
}

void CompactingStore::Store::RemoveFreeBlock(BlockHeader* apFreeBlock, unsigned __int64 auiSize) {
    FreeBlock* pBlock = (FreeBlock*)apFreeBlock;
    unsigned int idx = (unsigned int)((auiSize + 7) >> 3) - 1;
    FreeBlock** ppHead;
    if (idx < 66)
        ppHead = &pSmallFreeA[idx];
    else
        ppHead = &pCurrentFree;
    if (pBlock->pNext == pBlock) {
        *ppHead = 0;
    } else {
        pBlock->pNext->pPrev = pBlock->pPrev;
        pBlock->pPrev->pNext = pBlock->pNext;
        if (*ppHead == pBlock)
            *ppHead = pBlock->pNext;
        pBlock->pNext = (FreeBlock*)0xdecafbad;
        pBlock->pPrev = (FreeBlock*)0xdecafbad;
    }
    --uiNumFreeBlocks;
    if (pBlock == pNextMerge)
        pNextMerge = pCurrentFree;
}
}   // namespace f4m_141b18380

// @f4 0x141b18410
namespace f4m_141b18410 {
struct FreeNode {
    void* unk0;
    FreeNode* prev;
    FreeNode* next;
};

struct FreeBins {
    char unk0[0x38];
    FreeNode* bins[0x42];
    FreeNode* largeBin;
    char unk250[0x40];
    unsigned int count;
};

void __fastcall fn_141b18410(FreeBins* self, FreeNode* node, unsigned long long size) {
    unsigned long long idx = (size + 7) >> 3;
    unsigned int b = (unsigned int)idx - 1;
    FreeNode** headPtr = (b < 0x42) ? &self->bins[b] : &self->largeBin;
    FreeNode* head = *headPtr;
    if (head) {
        node->next = head;
        node->prev = (*headPtr)->prev;
        (*headPtr)->prev->next = node;
        (*headPtr)->prev = node;
        *headPtr = node;
        ++self->count;
    } else {
        node->prev = node;
        node->next = node;
        *headPtr = node;
        ++self->count;
    }
}
}   // namespace f4m_141b18410

// @f4 0x141b18620
namespace f4m_141b18620 {
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

void FUN_141b18490(void* store);

struct Store_141b18620 {
    char unk000[0x298];
    unsigned long tlsIndex;  // 298
};

// src: Windows import (TlsSetValue); FUN_141b18490, then clears this thread slot. Name unknown.
int FUN_141b18620(Store_141b18620* store)
{
    FUN_141b18490(store);
    return TlsSetValue(store->tlsIndex, 0);
}
}   // namespace f4m_141b18620

// @f4 0x141b18670
namespace f4m_141b18670 {
namespace CompactingStore
{
    struct FreeBlock
    {
        unsigned __int64 uiSize;
        FreeBlock* pLeft;
        FreeBlock* pRight;
    };

    class Store
    {
    public:
        FreeBlock* GetBestScoredBlockFromList(
            FreeBlock* apList,
            unsigned int auiSize,
            unsigned int auiAlignment,
            unsigned int auiAlignPadMask,
            unsigned int auiAlignMask,
            unsigned __int64& aruiResultAddr,
            unsigned __int64& aruiEndAddr,
            unsigned __int64& aruiTrailerAddr,
            unsigned __int64& aruiLeaderSize,
            unsigned __int64& aruiBlockToUseSize);
    };
}

// src: PC_PDB_2019 0x141b18670
CompactingStore::FreeBlock* CompactingStore::Store::GetBestScoredBlockFromList(
    CompactingStore::FreeBlock* apList,
    unsigned int auiSize,
    unsigned int auiAlignment,
    unsigned int auiAlignPadMask,
    unsigned int auiAlignMask,
    unsigned __int64& aruiResultAddr,
    unsigned __int64& aruiEndAddr,
    unsigned __int64& aruiTrailerAddr,
    unsigned __int64& aruiLeaderSize,
    unsigned __int64& aruiBlockToUseSize)
{
    FreeBlock* best = 0;

    if (apList != 0)
    {
        unsigned __int64 bestStart = 0, bestLeader = 0, bestAligned = 0, bestEnd = 0, bestScore = 0;
        unsigned int score = auiSize;
        unsigned __int64 maxScore = 0xffffffff;

        FreeBlock* node = apList;
        do
        {
            unsigned __int64 start = node->uiSize;
            unsigned int aligned = ((unsigned int)node + (auiAlignPadMask + 0x10)) & auiAlignMask;
            unsigned __int64 blockEnd = start + (unsigned __int64)node;
            aligned -= 0x10;
            unsigned __int64 leader = (unsigned __int64)aligned - (unsigned __int64)node;
            if (leader - 1 <= 0x17)
            {
                aligned += auiAlignment;
                leader += auiAlignment;
            }
            score += aligned;
            if (score <= blockEnd && (leader - score + blockEnd) < maxScore)
            {
                best = node;
                bestStart = start;
                bestLeader = leader;
                bestAligned = aligned;
                bestEnd = blockEnd;
                bestScore = score;
            }
            node = node->pRight;
            score = auiSize;
        } while (node != apList);

        aruiBlockToUseSize = bestStart;
        aruiLeaderSize = bestLeader;
        aruiResultAddr = bestAligned;
        aruiEndAddr = bestEnd;
        aruiTrailerAddr = bestScore;
    }

    return best;
}
}   // namespace f4m_141b18670

// @f4 0x141b187a0
namespace f4m_141b187a0 {
namespace CompactingStore {
struct BlockHeader;
struct StoreBlock;
struct FreeBlock {
    size_t uiSize;
    FreeBlock* pPrev;
    FreeBlock* pNext;

    FreeBlock* Advance(size_t count) {
        return reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(this) + count);
    }
};
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase();
};
class Store : public IMemoryStoreBase {
    void* Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    FreeBlock* pAllocEnd;
    void* pStoreEnd;
    FreeBlock* pLastBlock;
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    StoreBlock* pStoreBlockMin;
    StoreBlock* pNextStoreBlock;
    StoreBlock* pFreeStoreBlockList;
    unsigned CurrentThread;
    unsigned __int64 uiAllocated;
    unsigned uiNumAllocatedBlocks;
    unsigned __int64 uiFree;
    unsigned uiNumFreeBlocks;

    __forceinline FreeBlock*& FreeList(size_t length) {
        unsigned index = unsigned((length + 7) / 8) - 1;
        return index < 66 ? pSmallFreeA[index] : pCurrentFree;
    }
    __forceinline void RemoveFree(FreeBlock* block, size_t length) {
        FreeBlock*& head = FreeList(length);
        if (block->pNext == block)
            head = 0;
        else {
            block->pNext->pPrev = block->pPrev;
            block->pPrev->pNext = block->pNext;
            if (head == block)
                head = block->pNext;
            block->pPrev = block->pNext = reinterpret_cast<FreeBlock*>(0xdecafbadU);
        }
        if (block == pNextMerge)
            pNextMerge = pCurrentFree;
        --uiNumFreeBlocks;
    }
    __forceinline void AddFree(FreeBlock* block, size_t length) {
        FreeBlock*& head = FreeList(length);
        if (head) {
            block->pNext = head;
            block->pPrev = head->pPrev;
            head->pPrev->pNext = block;
            head->pPrev = block;
        } else {
            block->pNext = block->pPrev = block;
        }
        head = block;
        ++uiNumFreeBlocks;
    }
    size_t MergeFrom(FreeBlock* apFreeBlock);
};

// src: PC_PDB_2019 0x141b187a0
size_t Store::MergeFrom(FreeBlock* apFreeBlock)
{
    size_t size = apFreeBlock->uiSize;
    FreeBlock* last = apFreeBlock;
    FreeBlock* adjacent = apFreeBlock->Advance(size);
    size_t length;
    if (adjacent < pAllocEnd && !((length = adjacent->uiSize) & 1)) {
        RemoveFree(apFreeBlock, size);
        do {
            last = adjacent;
            RemoveFree(adjacent, length);
            size += length;
            adjacent = adjacent->Advance(length);
        } while (adjacent < pAllocEnd && !((length = adjacent->uiSize) & 1));
        apFreeBlock->uiSize = size;
        AddFree(apFreeBlock, size);
    }
    if (last == pLastBlock)
        pLastBlock = apFreeBlock;
    return size;
}
}
}   // namespace f4m_141b187a0

// @f4 0x141b18980
namespace f4m_141b18980 {
class IMemoryStoreBase
{
public:
    virtual ~IMemoryStoreBase();
};

namespace CompactingStore
{
struct BlockHeader
{
    uint64_t uiUnknown00;  // meaning unknown
};

struct FreeBlock : public BlockHeader
{
    FreeBlock* pLeft;
    FreeBlock* pRight;
};

// the block's owner, held through the handle: the data pointer, then flags
// (bits 23..30 alignment mask, bit 31 locked while the data moves)
struct StoreBlock
{
    void* pUnknown00;  // meaning unknown
    unsigned int uiUnknown08;  // meaning unknown
};

// Allocated block header (reasoned name), followed by its payload.
struct AllocatedBlock : public BlockHeader
{
    StoreBlock* pUnknown08;  // meaning unknown
};

// kept in the last qword of a block flagged 2
class MoveCallback
{
public:
    virtual void UnknownVirtual00(void* apDest, void* apSource, uint64_t auiSize);
};

// @f4-second-body 0x141b19660
inline void ExecuteMove(void* apDest, void* apSource, uint64_t auiHeader)
{
    size_t uiDataSize = (auiHeader & ~3u) - sizeof(AllocatedBlock);
    if (auiHeader & 2)
    {
        size_t uiMoveSize = uiDataSize - sizeof(MoveCallback*);
        MoveCallback* pCallback = *(MoveCallback**)((char*)apSource + uiMoveSize);
        pCallback->UnknownVirtual00(apDest, apSource, uiMoveSize);
        *(MoveCallback**)((char*)apDest + uiMoveSize) = pCallback;
    }
    else
    {
        memmove_s(apDest, uiDataSize, apSource, uiDataSize);
    }
}

// src: PC_PDB_2019 (CompactingStore::Store)
class Store : public IMemoryStoreBase
{
private:
    // @f4-second-body 0x141b18380
    void RemoveFreeBlock(BlockHeader* apBlock, uint64_t auiSize)
    {
        FreeBlock* pBlock = static_cast<FreeBlock*>(apBlock);
        unsigned int uiIndex = (unsigned int)((auiSize + 7) >> 3) - 1;
        FreeBlock*& rpList = uiIndex < 66 ? pSmallFreeA[uiIndex] : pCurrentFree;
        if (pBlock->pRight == pBlock)
        {
            rpList = 0;
        }
        else
        {
            pBlock->pRight->pLeft = pBlock->pLeft;
            pBlock->pLeft->pRight = pBlock->pRight;
            if (rpList == pBlock)
                rpList = pBlock->pRight;
            pBlock->pRight = (FreeBlock*)0xdecafbad;
            pBlock->pLeft = (FreeBlock*)0xdecafbad;
        }
        if (apBlock == pNextMerge)
            pNextMerge = pCurrentFree;
        --uiNumFreeBlocks;
    }

    // @f4-second-body 0x141b18410
    void InsertFreeBlock(BlockHeader* apBlock, uint64_t auiSize)
    {
        FreeBlock* pBlock = static_cast<FreeBlock*>(apBlock);
        unsigned int uiIndex = (unsigned int)((auiSize + 7) >> 3) - 1;
        FreeBlock*& rpList = uiIndex < 66 ? pSmallFreeA[uiIndex] : pCurrentFree;
        if (rpList)
        {
            pBlock->pRight = rpList;
            pBlock->pLeft = rpList->pLeft;
            rpList->pLeft->pRight = pBlock;
            rpList->pLeft = pBlock;
            rpList = pBlock;
            ++uiNumFreeBlocks;
        }
        else
        {
            pBlock->pLeft = pBlock;
            pBlock->pRight = pBlock;
            rpList = pBlock;
            ++uiNumFreeBlocks;
        }
    }

    uint64_t PushFree(FreeBlock*& arpFreeBlock, bool abAllowAlignPad);

public:
    BSNonReentrantSpinLock Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    void* pAllocEnd;
    void* pStoreEnd;
    BlockHeader* pLastBlock;
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    StoreBlock* pStoreBlockMin;
    StoreBlock* pNextStoreBlock;
    StoreBlock* pFreeStoreBlockList;
    unsigned int CurrentThread;
    uint64_t uiAllocated;
    unsigned int uiNumAllocatedBlocks;
    uint64_t uiFree;
    unsigned int uiNumFreeBlocks;
};

// src: PC_PDB_2019 0x141b18980
uint64_t Store::PushFree(FreeBlock*& arpFreeBlock, bool abAllowAlignPad)
{
    FreeBlock* pBlock = arpFreeBlock;
    uint64_t uiSize = pBlock->uiUnknown00;
    unsigned int uiPasses = abAllowAlignPad + 1;
    uint64_t uiHeader = 0;
    bool bAlignPad = false;
    for (;;)
    {
        BlockHeader* pNext = (BlockHeader*)((char*)pBlock + uiSize);
        bool bContinue;
        if (pNext < pAllocEnd)
        {
            do
            {
                bContinue = false;
                uiHeader = pNext->uiUnknown00;
                if (uiHeader & 1)
                {
                    StoreBlock* pStoreBlock = static_cast<AllocatedBlock*>(pNext)->pUnknown08;
                    uint64_t uiRemaining = uiSize;
                    unsigned int uiFlags = pStoreBlock->uiUnknown08 & 0x7f800000;
                    unsigned int uiAlignMask = uiFlags >> 23;
                    unsigned int uiAlign = uiAlignMask + 1;
                    AllocatedBlock* pNewHeader = (AllocatedBlock*)(((uint64_t)pBlock + sizeof(AllocatedBlock) + uiAlignMask) & (0 - uiAlign)) - 1;
                    uint64_t uiNewSize = (char*)pNewHeader - (char*)pBlock;
                    bool bFits;
                    if (bAlignPad)
                    {
                        if (uiNewSize == 0)
                        {
                            bFits = true;
                        }
                        else
                        {
                            if (uiNewSize < sizeof(FreeBlock))
                            {
                                uiNewSize += uiAlign;
                                pNewHeader = (AllocatedBlock*)((char*)pNewHeader + uiAlign);
                            }
                            uiRemaining -= uiNewSize;
                            bFits = uiRemaining <= uiSize && uiRemaining >= sizeof(FreeBlock);
                        }
                    }
                    else
                    {
                        bFits = uiNewSize == 0;
                    }
                    if (bFits && _InterlockedCompareExchange((long*)&pStoreBlock->uiUnknown08, uiFlags | 0x80000000, uiFlags) == (long)uiFlags)
                    {
                        FreeBlock* pNewBlock = 0;
                        char* pNewData = (char*)pNewHeader + sizeof(AllocatedBlock);
                        RemoveFreeBlock(pBlock, uiSize);
                        if (uiNewSize)
                        {
                            pBlock->uiUnknown00 = uiNewSize;
                            InsertFreeBlock(pBlock, uiNewSize);
                            pNewBlock = pBlock;
                            uiSize = uiRemaining;
                        }
                        _mm_mfence();
                        ExecuteMove(pNewData, static_cast<AllocatedBlock*>(pNext) + 1, uiHeader);
                        uint64_t uiBlockSize = uiHeader & ~3u;
                        pNewHeader->pUnknown08 = pStoreBlock;
                        pNewHeader->uiUnknown00 = uiHeader;
                        pStoreBlock->pUnknown00 = pNewData;
                        pBlock = (FreeBlock*)((char*)pNewHeader + uiBlockSize);
                        pBlock->uiUnknown00 = uiSize;
                        InsertFreeBlock(pBlock, uiSize);
                        _mm_mfence();
                        pStoreBlock->uiUnknown08 = uiFlags;
                        if (pNext == pLastBlock)
                            pLastBlock = pBlock;
                        if (uiNewSize > uiSize)
                        {
                            pBlock = pNewBlock;
                            pNext = pNewHeader;
                        }
                        else
                        {
                            bContinue = true;
                            pNext = (BlockHeader*)((char*)pBlock + uiSize);
                            uiHeader = 0;
                        }
                    }
                }
            } while (pNext < pAllocEnd && bContinue);
        }
        if (--uiPasses == 0 || !(uiHeader & 1))
            break;
        bAlignPad = true;
    }
    arpFreeBlock = pBlock;
    return uiHeader;
}
} // namespace CompactingStore
}   // namespace f4m_141b18980

// @f4 0x141b18cd0
namespace f4m_141b18cd0 {
namespace CompactingStore
{
    const unsigned int BLOCK_ALLOCATED = 1;
    const unsigned int BLOCK_HAS_MOVER = 2;
    const unsigned int BLOCK_SIZE_MASK = 0xFFFFFFFC;
    const unsigned int ACCESS_ALIGN_MASK = 0x7F800000;
    const unsigned int ACCESS_ALIGN_SHIFT = 23;
    const unsigned int ACCESS_LOCKED = 0x80000000;

    struct StoreBlock
    {
        void* pAddress;
        volatile unsigned int uiAccessFlags;
    };

    struct BlockHeader
    {
        unsigned __int64 uiSize;
    };

    struct AllocatedBlock : public BlockHeader
    {
        StoreBlock* pOwner;
    };

    struct FreeBlock : public BlockHeader
    {
        FreeBlock* pLeft;
        FreeBlock* pRight;
    };

    class Mover
    {
    public:
        virtual void Move(void* apDest, const void* apSource, unsigned __int64 auiSize) = 0;
    };

    class Store
    {
    public:
        unsigned __int64 UpdateFree(FreeBlock*& arpFreeBlock);

    private:
        void RemoveFreeBlock(BlockHeader* apBlock, unsigned __int64 auiSize);
        void InsertFreeBlock(BlockHeader* apBlock, unsigned __int64 auiSize);
        unsigned __int64 PushFree(FreeBlock*& arpFreeBlock, bool abMerge);

        void* pVTable;
        void* Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
    };

    static __forceinline BlockHeader* NextBlock(BlockHeader* apBlock, unsigned __int64 auiHeader)
    {
        return reinterpret_cast<BlockHeader*>(reinterpret_cast<char*>(apBlock) + (auiHeader & BLOCK_SIZE_MASK));
    }

    // src: PC_PDB_2019 0x141b18cd0
    unsigned __int64 Store::UpdateFree(FreeBlock*& arpFreeBlock)
    {
        FreeBlock* pFree = arpFreeBlock;
        unsigned int uiFreeSize = static_cast<unsigned int>(pFree->uiSize & BLOCK_SIZE_MASK);
        BlockHeader* pNext = reinterpret_cast<BlockHeader*>(reinterpret_cast<char*>(pFree) + uiFreeSize);
        BlockHeader* pBlock = NextBlock(pNext, pNext->uiSize);
        BlockHeader* pFound = 0;
        unsigned __int64 uiFoundSize = 0;

        if (pBlock < pAllocEnd)
        {
            do
            {
                unsigned __int64 uiHeader = pBlock->uiSize;
                if (uiHeader & BLOCK_ALLOCATED)
                {
                    StoreBlock* pOwner = static_cast<AllocatedBlock*>(pBlock)->pOwner;
                    unsigned int uiAccess = pOwner->uiAccessFlags & ACCESS_ALIGN_MASK;
                    unsigned int uiAlign = uiAccess >> ACCESS_ALIGN_SHIFT;
                    AllocatedBlock* pMoved = reinterpret_cast<AllocatedBlock*>(
                        ((reinterpret_cast<unsigned __int64>(reinterpret_cast<AllocatedBlock*>(pFree) + 1) + uiAlign) &
                         (0xFFFFFFFF - uiAlign)) -
                        sizeof(AllocatedBlock));
                    if (pMoved == static_cast<BlockHeader*>(pFree))
                    {
                        unsigned int uiRemaining = uiFreeSize - (static_cast<unsigned int>(uiHeader) & BLOCK_SIZE_MASK);
                        if (uiRemaining <= uiFreeSize && (uiRemaining == 0 || uiRemaining >= sizeof(FreeBlock)) &&
                            static_cast<unsigned int>(_InterlockedCompareExchange(
                                reinterpret_cast<long*>(const_cast<unsigned int*>(&pOwner->uiAccessFlags)),
                                static_cast<long>(uiAccess | ACCESS_LOCKED), static_cast<long>(uiAccess))) == uiAccess)
                        {
                            void* pDest = pMoved + 1;
                            RemoveFreeBlock(pFree, uiFreeSize);
                            uiFreeSize = uiRemaining;
                            _mm_mfence();

                            unsigned __int64 uiBlockSize = uiHeader & BLOCK_SIZE_MASK;
                            unsigned __int64 uiDataSize = uiBlockSize - sizeof(AllocatedBlock);
                            if (uiHeader & BLOCK_HAS_MOVER)
                            {
                                unsigned __int64 uiMoveSize = uiDataSize - sizeof(Mover*);
                                void* pSource = static_cast<AllocatedBlock*>(pBlock) + 1;
                                Mover* pMover = *reinterpret_cast<Mover**>(static_cast<char*>(pSource) + uiMoveSize);
                                pMover->Move(pDest, pSource, uiMoveSize);
                                *reinterpret_cast<Mover**>(static_cast<char*>(pDest) + uiMoveSize) = pMover;
                            }
                            else
                            {
                                memmove_s(pDest, uiDataSize, static_cast<AllocatedBlock*>(pBlock) + 1, uiDataSize);
                            }
                            pMoved->uiSize = uiHeader;
                            pMoved->pOwner = pOwner;
                            pOwner->pAddress = pDest;

                            pBlock->uiSize = uiBlockSize;
                            InsertFreeBlock(pBlock, uiBlockSize);
                            _mm_mfence();
                            pOwner->uiAccessFlags = uiAccess;

                            if (uiRemaining)
                            {
                                pFree = reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(pMoved) + uiBlockSize);
                                pFree->uiSize = uiRemaining;
                                InsertFreeBlock(pFree, uiRemaining);
                                FreeBlock* ppushFree = pFree;
                                unsigned __int64 uiPushSize = PushFree(ppushFree, false);
                                if (ppushFree != pFree)
                                {
                                    pFound = ppushFree;
                                    uiFoundSize = uiPushSize;
                                    pFree = 0;
                                }
                            }
                            else
                            {
                                pFree = 0;
                            }
                            if (pBlock < pFound)
                            {
                                pFound = pBlock;
                                uiFoundSize = uiBlockSize;
                            }
                        }
                    }
                }
                else if (!pFound)
                {
                    pFound = pBlock;
                    uiFoundSize = uiHeader;
                }
                pBlock = NextBlock(pBlock, uiHeader);
            } while (pFree && pBlock < pAllocEnd);

            if (!uiFreeSize)
            {
                while (!pFound && pBlock < pAllocEnd)
                {
                    unsigned __int64 uiHeader = pBlock->uiSize;
                    if (!(uiHeader & BLOCK_ALLOCATED))
                    {
                        pFound = pBlock;
                        uiFoundSize = uiHeader;
                    }
                    else
                    {
                        pBlock = NextBlock(pBlock, uiHeader);
                    }
                }
            }
        }
        arpFreeBlock = static_cast<FreeBlock*>(pFound);
        return uiFoundSize;
    }
}
}   // namespace f4m_141b18cd0

// @f4 0x141b18f80
namespace f4m_141b18f80 {
struct HeapBlock {
    size_t size;
    HeapBlock *previous;
    HeapBlock *next;

    HeapBlock *advance(size_t count) {
        return reinterpret_cast<HeapBlock *>(reinterpret_cast<char *>(this) + count);
    }
};
struct CompactHeap {
    void *heapInfo[4];
    HeapBlock *end;
    void *storage;
    HeapBlock *last;
    HeapBlock *bins[66];
    HeapBlock *large;
    HeapBlock *cursor;
    size_t stats[7];
    unsigned freeCount;

    HeapBlock *&bin(size_t length) {
        unsigned index = unsigned((length + 7) / 8) - 1;
        return index < 66 ? bins[index] : large;
    }
    void remove(HeapBlock *block, size_t length) {
        HeapBlock *&head = bin(length);
        if (block->next == block)
            head = 0;
        else {
            block->next->previous = block->previous;
            block->previous->next = block->next;
            if (head == block)
                head = block->next;
            block->previous = block->next = reinterpret_cast<HeapBlock *>(0xdecafbadU);
        }
        if (block == cursor)
            cursor = large;
        --freeCount;
    }
    void insert(HeapBlock *block, size_t length) {
        HeapBlock *&head = bin(length);
        if (head) {
            block->next = head;
            block->previous = head->previous;
            head->previous->next = block;
            head->previous = block;
        } else {
            block->next = block->previous = block;
        }
        head = block;
        ++freeCount;
    }
    size_t coalesce(HeapBlock *block, HeapBlock *&last) {
        size_t size = block->size;
        last = block;
        HeapBlock *adjacent = block->advance(size);
        size_t length;
        if (adjacent < end && !((length = adjacent->size) & 1)) {
            remove(block, size);
            do {
                last = adjacent;
                remove(adjacent, length);
                size += length;
                adjacent = adjacent->advance(length);
            } while (adjacent < end && !((length = adjacent->size) & 1));
            block->size = size;
            insert(block, size);
        }
        return size;
    }
};

HeapBlock *FUN_141b18f80(CompactHeap *heap, HeapBlock *&head, HeapBlock *limit) {
    HeapBlock *result = limit;
    HeapBlock *start = head;
    HeapBlock *block = start;
    while (block) {
        if (block < limit)
            result = block;
        const size_t originalSize = block->size;
        HeapBlock *nextInBin = block->next;
        HeapBlock *last;
        size_t size = heap->coalesce(block, last);
        if (last == heap->last)
            heap->last = block;
        if (size > originalSize) {
            start = block = head;
        } else {
            if (nextInBin == start)
                break;
            block = nextInBin;
        }
    }
    return result;
}
}   // namespace f4m_141b18f80
