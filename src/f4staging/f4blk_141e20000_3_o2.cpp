// src/f4staging/f4blk_141e20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141e230e0
namespace f4m_141e230e0 {
struct CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};

extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);
static const unsigned long MEM_COMMIT = 0x1000;
static const unsigned long PAGE_READWRITE = 0x04;

class HeapBlock
{
public:
    bool IsFree() const { return (uiMemSize >> 62) & 1; }
    uint64_t GetSize() const { return uiMemSize & 0x1fffffffffffffffULL; }
    void Init(uint64_t auiSize);

    uint64_t uiMemSize;
    HeapBlock* pPrevious;
    uint64_t FreeOrUsed;
    HeapBlock* pNextFree;
};

class HeapBlockFreeHead;

class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
};

struct BSCriticalSection
{
    CRITICAL_SECTION CriticalSection;
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap
{
public:
    struct Row;
    struct MegaBlockPage;

private:
    HeapBlock* ExtendUsedSpace(uint64_t ainBytes);
    void RemoveFreeBlock(HeapBlock* apBlock, uint64_t auiSize);
    bool TryCommitPages(HeapBlock* apBlock);

public:
    BSCriticalSection Lock;
    Row* pRowA;
    uint16_t* pSmallRowIndexA;
    uint16_t* pLargeRowIndexA;
    HeapBlock** pListA;
    HeapBlockFreeHead** pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    void* pMemoryRoot;
    char* pAllocBase;
    char* pBlockStart;
    char* pAllocEnd;
    char* pCommitEnd;
    char* pBlockPageCommit;
    char* pAddressSpaceEnd;
    MegaBlockPage* pMegaBlockPageList;
    MegaBlockPage* pCurrMegaBlockPageAlloc;
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;
    int iTotalAllocated;
    int iTotalFreeBlocks;
    int iTotalBlocks;
    bool bAllowDecommits;
};

extern BSFixedString DAT_146577398;

// src: PC_PDB_2019 0x141e230e0
HeapBlock* bhkThreadMemorySource::ExtendUsedSpace(uint64_t ainBytes)
{
    char* start;
    bool bReuseLast;
    if (pLastBlock && pLastBlock->IsFree()) {
        start = reinterpret_cast<char*>(pLastBlock);
        bReuseLast = true;
    } else {
        start = pAllocEnd;
        bReuseLast = false;
    }
    char* pOldCommitEnd = pCommitEnd;
    char* pNewEnd = start + sizeof(HeapBlock) + ainBytes;
    HeapBlock* pBlock = reinterpret_cast<HeapBlock*>(start);
    HeapBlock* result;

    if (pNewEnd <= pBlockPageCommit) {
        if (pNewEnd <= pOldCommitEnd) {
            pAllocEnd = pNewEnd;
            result = pBlock;
        } else {
            char* pNewCommitEnd = pOldCommitEnd + (((int)(pNewEnd - pOldCommitEnd) + 0x3FFFF) & 0xFFFFFFFFFFFC0000);
            if (pNewCommitEnd > pAddressSpaceEnd) {
                result = nullptr;
                goto done;
            }
            DAT_146577398.QString();
            if (!VirtualAlloc(pOldCommitEnd, pNewCommitEnd - pOldCommitEnd, MEM_COMMIT, PAGE_READWRITE)) {
                result = nullptr;
                goto done;
            }
            // Q14: Keep pNewEnd live across the result assignment so VC11
            // reuses the register that held pNewCommitEnd for the return pointer.
            pCommitEnd = pNewCommitEnd;
            result = pBlock;
            pAllocEnd = pNewEnd;
        }
    } else {
        result = nullptr;
    }

    if (result) {
        if (pFirstBlock == nullptr) {
            pFirstBlock = pBlock;
        }
        if (bReuseLast) {
            if (TryCommitPages(pBlock)) {
                RemoveFreeBlock(pBlock, pBlock->GetSize());
                pBlock->uiMemSize = ainBytes | (pBlock->uiMemSize & 0xE000000000000000);
            } else {
                result = nullptr;
            }
        } else {
            pBlock->Init(ainBytes);
            pBlock->pPrevious = pLastBlock;
            ++iTotalBlocks;
            pLastBlock = pBlock;
        }
    }
done:
    return result;
}
}   // namespace f4m_141e230e0

// @f4 0x141e23290
namespace f4m_141e23290 {
// The header of a block of memory; the payload starts 0x20 bytes in.
struct Block {
    union {
        uint64_t header;
        uint32_t size;
    };
};

struct Heap;
Block* FUN_141e22e20(Heap* heap) throw();
bool FUN_141e22f10(Heap* heap, Block* block, size_t size, uint32_t alignment) throw();
Block* FUN_141e230e0(Heap* heap, size_t size) throw();

struct Heap {
    void* FUN_141e23290(size_t size, uint32_t* granted) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint32_t unkC0;
    uint32_t used;
};

// Gets a block that fits the request, marks it taken, and returns its payload; null when none could be had.
void* Heap::FUN_141e23290(size_t size, uint32_t* granted) throw()
{
    Block* block = FUN_141e22e20(this);
    if (!block || !FUN_141e22f10(this, block, size, 0x40)) {
        block = FUN_141e230e0(this, size);
    }
    void* result;
    if (block) {
        block->header &= 0xBFFFFFFFFFFFFFFFULL;
        uint32_t blockSize = block->size;
        *granted = blockSize;
        used += blockSize;
        result = reinterpret_cast<uint8_t*>(block) + 0x20;
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_141e23290

// @f4 0x141e23330
namespace f4m_141e23330 {
class bhkThreadMemorySource
{
public:
    struct BlockPage
    {
        BlockPage* pPrev;              // 00
        BlockPage* pNext;              // 08
        void* pFreeList;               // 10
        unsigned short usTotalBlocks;  // 18
        unsigned short usFreeBlocks;   // 1A
    };

    struct Row
    {
        BlockPage* pPageList;  // 00
        BlockPage* pCurrPage;  // 08
        int iFreeBlocks;       // 10
        int iUsedBlocks;       // 14
        int iTotalBytes;       // 18
        int iBlockSize;        // 1C
    };

private:
    BlockPage* AllocBlockPage(char*& arpOutBuffer, bool abAddPages);
    void* BaseRowBlockAllocate(Row& arRow, int& arOutBytes, bool abAddPages);
};

static __forceinline void AddPageToRow(bhkThreadMemorySource::Row& arRow, bhkThreadMemorySource::BlockPage* apPage)
{
    if (arRow.pPageList)
    {
        apPage->pNext = arRow.pPageList;
        apPage->pPrev = arRow.pPageList->pPrev;
        arRow.pPageList->pPrev->pNext = apPage;
        arRow.pPageList->pPrev = apPage;
    }
    else
    {
        apPage->pNext = apPage;
        apPage->pPrev = apPage;
        arRow.pPageList = apPage;
    }
}

static __forceinline void BuildFreeList(bhkThreadMemorySource::Row& arRow, bhkThreadMemorySource::BlockPage* apPage, char* apBuffer)
{
    void* pFree = 0;
    unsigned short usCount = 0;
    int iRemaining = 0x2000;
    while (iRemaining >= arRow.iBlockSize)
    {
        *(void**)apBuffer = pFree;
        pFree = apBuffer;
        iRemaining -= arRow.iBlockSize;
        apBuffer += arRow.iBlockSize;
        ++usCount;
    }
    apPage->pFreeList = pFree;
    apPage->usFreeBlocks = usCount;
    apPage->usTotalBlocks = usCount;
    arRow.pCurrPage = apPage;
    arRow.pPageList = apPage;
    arRow.iFreeBlocks += usCount;
}

// src: PC_PDB_2019 0x141e23330
void* bhkThreadMemorySource::BaseRowBlockAllocate(Row& arRow, int& arOutBytes, bool abAddPages)
{
    void* pResult = 0;
    BlockPage* pPage;
    if (arRow.iFreeBlocks != 0)
    {
        pPage = arRow.pCurrPage;
        if (!pPage)
        {
            BlockPage* pHead = arRow.pPageList;
            pPage = pHead;
            for (BlockPage* pIter = pHead->pNext; pIter != pHead; pIter = pIter->pNext)
            {
                if (pIter->usFreeBlocks == 0)
                    break;
                if (pIter->usFreeBlocks < pPage->usFreeBlocks
                    || (pIter->usFreeBlocks == pPage->usFreeBlocks && pIter > pPage))
                    pPage = pIter;
            }
        }
    }
    else
    {
        char* pbuffer = 0;
        pPage = AllocBlockPage(pbuffer, abAddPages);
        if (pPage)
        {
            arRow.iTotalBytes += 0x2000;
            if (arRow.pPageList)
            {
                pPage->pNext = arRow.pPageList;
                pPage->pPrev = arRow.pPageList->pPrev;
                arRow.pPageList->pPrev->pNext = pPage;
                arRow.pPageList->pPrev = pPage;
            }
            else
            {
                pPage->pPrev = pPage;
                pPage->pNext = pPage;
            }
            BuildFreeList(arRow, pPage, pbuffer);
        }
    }
    if (pPage)
    {
        pResult = pPage->pFreeList;
        pPage->pFreeList = *(void**)pResult;
        --pPage->usFreeBlocks;
        --arRow.iFreeBlocks;
        ++arRow.iUsedBlocks;
        arOutBytes = arRow.iBlockSize;
        if (pPage->usFreeBlocks == 0)
        {
            BlockPage* pNext = pPage->pNext;
            if (pNext == pPage)
            {
                arRow.pPageList = 0;
                arRow.pCurrPage = 0;
            }
            else
            {
                if (pPage == arRow.pCurrPage)
                    arRow.pCurrPage = 0;
                if (pPage == arRow.pPageList)
                    arRow.pPageList = pNext;
                pNext->pPrev = pPage->pPrev;
                pPage->pPrev->pNext = pNext;
            }
            pPage->pNext = 0;
            pPage->pPrev = 0;
            AddPageToRow(arRow, pPage);
        }
        else
        {
            arRow.pCurrPage = pPage;
        }
    }
    return pResult;
}
}   // namespace f4m_141e23330

// @f4 0x141e23540
namespace f4m_141e23540 {
struct Row_141e23540
{
    uint8_t unk00[0x20];                 
};

struct Block_141e23540
{
    uint64_t flags;                      
    uint8_t unk08[0x10];                 
    Block_141e23540* next;               
};

struct Source_141e23540
{
    uint8_t unk00[0x38];                 
    Row_141e23540* rows;                 
    uint16_t* rowIndices;                
    uint16_t* sizeIndices;               
    Block_141e23540** buckets;           
    uint8_t unk58[0x6c];                 
    int32_t totalSize;                   
};

void* FUN_141e23330(Source_141e23540* source, Row_141e23540& row, int& alignment, bool reuse);
bool FUN_141e22f10(Source_141e23540* source, Block_141e23540* block, uint64_t size, int flags);
void* FUN_141e23290(Source_141e23540* source, uint64_t size, int& alignment);

void* FUN_141e23540(Source_141e23540* source, uint64_t size, int& alignment)
{
    int rowCount = (int)((size + 15) >> 4);
    void* result = 0;

    if (rowCount < 41)
    {
        result = FUN_141e23330(source, source->rows[source->rowIndices[rowCount]], alignment, false);
        if (result != 0)
            return result;

        Block_141e23540* block = 0;
        int i = rowCount;
        do
        {
            block = source->buckets[i++];
            while (block != 0 && (block->flags & 0x2000000000000000ull) != 0)
                block = block->next;
            if (block != 0)
                break;
        } while (i < 41);

        if (block != 0 && FUN_141e22f10(source, block, size, 64))
        {
            block->flags &= 0xbfffffffffffffffull;
            int32_t amount = (int32_t)block->flags;
            alignment = amount;
            source->totalSize += amount;
            result = (uint8_t*)block + 0x20;
        }
        else
        {
            result = FUN_141e23330(source, source->rows[source->rowIndices[rowCount]], alignment, true);
        }
    }
    else
    {
        int bucketIndex = (int)((size - 1) >> 10);
        if (bucketIndex < 8)
        {
            if ((uint32_t)size == 0x400 || (uint32_t)size == 0x800 || (uint32_t)size == 0x1000 || (uint32_t)size == 0x2000)
                result = FUN_141e23330(source, source->rows[source->sizeIndices[bucketIndex]], alignment, false);
            else
                result = FUN_141e23290(source, size, alignment);
        }
    }

    if (result == 0)
        result = FUN_141e23290(source, size, alignment);
    return result;
}
}   // namespace f4m_141e23540

// @f4 0x141e236b0
namespace f4m_141e236b0 {
struct BSCriticalSection {
    void* CriticalSection;
};

struct HeapBlock;

struct hkMemoryAllocator {
    void* vtable;
};
struct IMemoryHeap {
    void* vtable;
};

struct bhkThreadMemorySource : hkMemoryAllocator, IMemoryHeap {
    BSCriticalSection Lock;
};

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

extern "C" HeapBlock* __fastcall FUN_141e23540(bhkThreadMemorySource* thisPtr, unsigned __int64 alignedSize, int* arOutBytes);

struct CriticalSectionGuard {
    BSCriticalSection* section;
    explicit CriticalSectionGuard(BSCriticalSection* p) : section(p) { EnterCriticalSection(&p->CriticalSection); }
};

HeapBlock* __fastcall FUN_141e236b0(bhkThreadMemorySource* thisPtr, unsigned __int64 ainBytes, int* arOutBytes) {
    CriticalSectionGuard guard(&thisPtr->Lock);
    HeapBlock* result = FUN_141e23540(thisPtr, (ainBytes + 15) & 0xFFFFFFFFFFFFFFF0ULL, arOutBytes);
    HeapBlock* v8 = result;
    if (guard.section != nullptr) {
        LeaveCriticalSection(&guard.section->CriticalSection);
        return v8;
    }
    return result;
}
}   // namespace f4m_141e236b0

// @f4 0x141e23720
namespace f4m_141e23720 {
extern "C" void FUN_141e23a60(void* self, void* block, int64_t size);
extern "C" void* FUN_141e23b80(void* self, void* block);
extern "C" void FUN_141e23fc0(void* self);
extern "C" void* DAT_142c17408;

typedef int (__stdcall *VirtualFreeFn)(void*, size_t, uint32_t);

struct Cls_141e23720 {
    uint8_t unk00[0xc4];
    uint32_t unk_c4;
    uint8_t unk_c8[8];
    uint8_t unk_d0;
};

extern "C" void FUN_141e23720(Cls_141e23720* self, uint8_t* block)
{
    uint8_t* header = block - 0x20;
    int64_t size = *reinterpret_cast<int32_t*>(header);
    *reinterpret_cast<uint64_t*>(header) |= 0x4000000000000000ULL;
    FUN_141e23a60(self, header, size);
    self->unk_c4 -= static_cast<uint32_t>(size);
    if (self->unk_d0 != 0) {
        uint8_t* base = static_cast<uint8_t*>(FUN_141e23b80(self, header));
        uint64_t start = *reinterpret_cast<uint64_t*>(base) & 0x1fffffffffffffffULL;
        uint64_t end = reinterpret_cast<uint64_t>(base + 0x4003f) & 0xfffffffffffc0000ULL;
        start += 0x20;
        start += reinterpret_cast<uint64_t>(base);
        start &= 0xfffffffffffc0000ULL;
        if (end < start) {
            uint64_t regionSize = start - end;
            reinterpret_cast<VirtualFreeFn>(DAT_142c17408)(reinterpret_cast<void*>(end), static_cast<size_t>(regionSize), 0x4000);
            *reinterpret_cast<uint64_t*>(base) |= 0x2000000000000000ULL;
        }
    } else {
        FUN_141e23b80(self, header);
    }
    FUN_141e23fc0(self);
}
}   // namespace f4m_141e23720

// @f4 0x141e237e0
namespace f4m_141e237e0 {
class bhkThreadMemorySource;
class bhkThreadMemorySource {
public:
    struct BlockPage;
    struct MegaBlockPage;
    struct Row;
private:
    void BaseRowBlockFree(bhkThreadMemorySource::Row & arRow, void * apPtr);
    void FreeBlockPage(bhkThreadMemorySource::BlockPage *, bhkThreadMemorySource::MegaBlockPage *);
};

// src: PC_PDB_2019 0x141e237e0
void bhkThreadMemorySource::BaseRowBlockFree(bhkThreadMemorySource::Row & arRow, void * apPtr)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arRow;
    uint8_t * a2 = (uint8_t *)apPtr;
    uint16_t v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;

    v4 = (uint8_t *)(((int64_t)a2 - *(int64_t *)(self + 0x78) & 0xffffffffffe00000U) + *(int64_t *)(self + 0x78));
    v3 = (uint8_t *)(v4 + ((((int64_t)a2 - (int64_t)v4) >> 0xd) + 0xff00) * 0x20);
    *(uint64_t *)a2 = *(uint64_t *)(v3 + 0x10);
    *(short *)(v3 + 0x1a) = *(short *)(v3 + 0x1a) + 1;
    *(uint8_t **)(v3 + 0x10) = a2;
    *(int *)(a1 + 0x10) = *(int *)(a1 + 0x10) + 1;
    *(int *)(a1 + 0x14) = *(int *)(a1 + 0x14) + -1;
    if ((*(uint16_t *)(v3 + 0x1a) == *(uint16_t *)(v3 + 0x18)) && (0 < (int)(*(int *)(a1 + 0x10) - (uint32_t)*(uint16_t *)(v3 + 0x18)))) {
        v2 = *(uint8_t **)(v3 + 8);
        if (v2 == v3) {
            *(uint64_t *)a1 = 0;
            *(uint64_t *)(a1 + 8) = 0;
        }
        else {
            if (v3 == *(uint8_t **)(a1 + 8)) {
                *(uint64_t *)(a1 + 8) = 0;
            }
            if (v3 == *(uint8_t **)a1) {
                *(uint8_t **)a1 = v2;
            }
            *(uint64_t *)v2 = *(uint64_t *)v3;
            *(uint8_t **)(*(int64_t *)v3 + 8) = v2;
        }
        v1 = *(uint16_t *)(v3 + 0x18);
        *(uint64_t *)(v3 + 8) = 0;
        *(uint64_t *)v3 = 0;
        *(int *)(a1 + 0x18) = *(int *)(a1 + 0x18) + -0x2000;
        *(uint32_t *)(a1 + 0x10) = *(int *)(a1 + 0x10) - (uint32_t)v1;
        ((bhkThreadMemorySource *)((uint8_t *)self))->FreeBlockPage((bhkThreadMemorySource::BlockPage *)(v3), (bhkThreadMemorySource::MegaBlockPage *)(v4));
        return;
    }
    if (*(uint16_t *)(v3 + 0x1a) == 1) {
        v2 = *(uint8_t **)(v3 + 8);
        if (v2 == v3) {
            *(uint64_t *)a1 = 0;
            *(uint64_t *)(a1 + 8) = 0;
        }
        else {
            if (v3 == *(uint8_t **)(a1 + 8)) {
                *(uint64_t *)(a1 + 8) = 0;
            }
            if (v3 == *(uint8_t **)a1) {
                *(uint8_t **)a1 = v2;
            }
            *(uint64_t *)v2 = *(uint64_t *)v3;
            *(uint8_t **)(*(int64_t *)v3 + 8) = v2;
        }
        *(uint64_t *)(v3 + 8) = 0;
        *(uint64_t *)v3 = 0;
        if (*(int64_t *)a1 != 0) {
            *(int64_t *)(v3 + 8) = *(int64_t *)a1;
            *(uint64_t *)v3 = **(uint64_t **)a1;
            *(uint8_t **)(**(int64_t **)a1 + 8) = v3;
            **(uint64_t **)a1 = (uint64_t)(v3);
        }
        else {
            *(uint8_t **)v3 = v3;
            *(uint8_t **)(v3 + 8) = v3;
        }
        *(uint8_t **)a1 = v3;
        if (*(int64_t *)(a1 + 8) == 0) {
            *(uint8_t **)(a1 + 8) = v3;
        }
    }
    return;
}
}   // namespace f4m_141e237e0

// @f4 0x141e23920
namespace f4m_141e23920 {
struct AllocMgr {
    uint8_t unk00[0x38];
    uint8_t* base38;
    uint16_t* table40;
    uint16_t* table48;
    uint8_t unk50[0x98 - 0x50];
    uint64_t lo98;
    uint64_t hoa0;
};

extern void* FUN_141e23720(AllocMgr* mgr, uint64_t ptr, uint64_t sz);
extern void* FUN_141e237e0(AllocMgr* mgr, void* bin, uint64_t ptr);

void* free_block(AllocMgr* mgr, uint64_t ptr, uint64_t sz) {
    if (ptr < mgr->lo98 || ptr >= mgr->hoa0) {
        return FUN_141e23720(mgr, ptr, sz);
    }
    int32_t idx = (int32_t)((sz + 0xf) >> 4);
    if (idx < 0x29) {
        return FUN_141e237e0(mgr, mgr->base38 + ((uint64_t)mgr->table40[idx] << 5), ptr);
    }
    return FUN_141e237e0(mgr, mgr->base38 + ((uint64_t)mgr->table48[(int32_t)((sz - 1) >> 10)] << 5), ptr);
}
}   // namespace f4m_141e23920

// @f4 0x141e23a60
namespace f4m_141e23a60 {
struct FreeNode_141e23a60
{
    char pad00[0x10];
    FreeNode_141e23a60* prev;       // 0x10
    FreeNode_141e23a60* next;       // 0x18
};

struct FreeBucket_141e23a60;

void FUN_141b1f650(FreeBucket_141e23a60* bucket, FreeNode_141e23a60* node);

struct FreeBucket_141e23a60
{
    char pad00[0x10];
};

struct FreeLists_141e23a60
{
    char pad00[0x50];
    FreeNode_141e23a60** small;     // 0x50
    FreeBucket_141e23a60* large;    // 0x58
    char pad60[0x68];
    int32_t count;                  // 0xc8

    void FUN_141e23a60(FreeNode_141e23a60* node, uint64_t size);
};

void FreeLists_141e23a60::FUN_141e23a60(FreeNode_141e23a60* node, uint64_t size)
{
    node->next = 0;
    node->prev = 0;
    int units = (int)((size + 15) >> 4);
    if (units < 41)
    {
        FreeNode_141e23a60* head = small[units];
        if (head)
        {
            node->next = head;
            node->prev = head->prev;
            if (node->prev)
                node->prev->next = node;
            head->prev = node;
        }
        small[units] = node;
    }
    else
    {
        unsigned long index = 0;
        _BitScanReverse(&index, (unsigned long)((size + 1023) >> 10));
        FUN_141b1f650((FreeBucket_141e23a60*)((char*)large + (int64_t)(int)index * 8), node);
    }
    ++count;
}
}   // namespace f4m_141e23a60

// @f4 0x141e23b00
namespace f4m_141e23b00 {
struct Block_141e23b00
{
    char pad00[0x10];
    Block_141e23b00* prev;      // 0x10
    Block_141e23b00* next;      // 0x18
};

void FUN_141b1f780(Block_141e23b00* block);

class Pool_141e23b00
{
public:
    void FUN_141e23b00(Block_141e23b00* block, int size);

    char pad00[0x50];
    Block_141e23b00** buckets;  // 0x50
    char pad58[0xc8 - 0x58];
    int count;                  // 0xc8
};

void Pool_141e23b00::FUN_141e23b00(Block_141e23b00* block, int size)
{
    int bucket = (int)((uint64_t)((int64_t)size + 15) >> 4);
    if (bucket < 41)
    {
        Block_141e23b00** head = &buckets[bucket];
        if (*head == block)
            *head = block->next;
        Block_141e23b00* prev = block->prev;
        Block_141e23b00* next = block->next;
        if (prev)
            prev->next = next;
        if (next)
            next->prev = prev;
        block->prev = 0;
        block->next = 0;
    }
    else
    {
        FUN_141b1f780(block);
    }
    --count;
}
}   // namespace f4m_141e23b00

// @f4 0x141e23b80
namespace f4m_141e23b80 {
static const uint64_t kBlockSizeMask = 0x1FFFFFFFFFFFFFFFull;
static const uint64_t kBlockSizeFlag = 0x2000000000000000ull;
static const uint64_t kBlockFlagBits = 0xE000000000000000ull;
static const int kSmallBinCount = 0x29;

struct HeapBlock
{
    uint64_t header;          // size in the low 61 bits, flags above
    HeapBlock* previous;      // block immediately before this one in memory
    HeapBlock* freePrevious;  // links within a free bin
    HeapBlock* freeNext;

    int GetSize() const { return (int)header; }
    bool IsFree() const { return ((header >> 62) & 1) != 0; }
    HeapBlock* GetNext() { return (HeapBlock*)((char*)this + (header & kBlockSizeMask) + sizeof(HeapBlock)); }
};

void FUN_141b1f780(HeapBlock* block);

struct BlockHeap
{
    char field_00[0x50];
    HeapBlock** smallBins;
    char field_58[0x10];
    HeapBlock* lastBlock;
    char field_70[0x18];
    HeapBlock* endOfLastBlock;
    char field_90[0x38];
    int freeBlockCount;
    int blockCount;

    void RemoveFreeBlock(HeapBlock* block, int size)
    {
        int bin = (int)(((size_t)size + 15) >> 4);
        if (bin < kSmallBinCount)
        {
            HeapBlock** slot = &smallBins[bin];
            if (*slot == block)
                *slot = block->freeNext;
            HeapBlock* before = block->freePrevious;
            HeapBlock* after = block->freeNext;
            if (before)
                before->freeNext = after;
            if (after)
                after->freePrevious = before;
            block->freePrevious = 0;
            block->freeNext = 0;
        }
        else
        {
            FUN_141b1f780(block);
        }
        --freeBlockCount;
    }
};

void FUN_141e23b00(BlockHeap* heap, HeapBlock* block, size_t size);
void FUN_141e23a60(BlockHeap* heap, HeapBlock* block, size_t size);

HeapBlock* FUN_141e23b80(BlockHeap* heap, HeapBlock* block)
{
    uint64_t header = block->header;
    HeapBlock* merged = block;
    HeapBlock* previous = block->previous;
    HeapBlock* next = block->GetNext();
    HeapBlock* lastBlock = heap->lastBlock;
    int originalSize = block->GetSize();
    uint64_t sizeFlag = header & kBlockSizeFlag;
    int size = originalSize;

    if (previous && previous->IsFree())
    {
        FUN_141e23b00(heap, block, originalSize);
        do
        {
            heap->RemoveFreeBlock(previous, previous->GetSize());
            --heap->blockCount;
            size += ((previous->GetSize() + 15) & ~15) + (int)sizeof(HeapBlock);
            sizeFlag |= previous->header & kBlockSizeFlag;
            if (merged == lastBlock)
                lastBlock = previous;
            else
                next->previous = previous;
            merged = previous;
            previous = previous->previous;
        } while (previous && previous->IsFree());
    }

    HeapBlock* following = next;
    if (following <= lastBlock && following->IsFree())
    {
        if (merged == block)
            FUN_141e23b00(heap, merged, originalSize);
        do
        {
            next = following->GetNext();
            heap->RemoveFreeBlock(following, following->GetSize());
            --heap->blockCount;
            size += ((following->GetSize() + 15) & ~15) + (int)sizeof(HeapBlock);
            sizeFlag |= following->header & kBlockSizeFlag;
            if (following == lastBlock)
                lastBlock = merged;
            else
                next->previous = merged;
            following = next;
        } while (following <= lastBlock && following->IsFree());
    }

    if (size > originalSize)
    {
        merged->header &= kBlockFlagBits;
        merged->header |= (sizeFlag & kBlockSizeFlag) | size;
        FUN_141e23a60(heap, merged, size);
        heap->lastBlock = lastBlock;
        heap->endOfLastBlock = lastBlock->GetNext();
    }
    return merged;
}
}   // namespace f4m_141e23b80

// @f4 0x141e23e30
namespace f4m_141e23e30 {
class HeapBlock  // src: PC_PDB_2019 0x141e23e30
{
public:
    unsigned __int64 uiMemSize;
    HeapBlock* pPrevious;
    union
    {
        HeapBlock* pPrevFree;
        unsigned __int64 uiUsedBits;
    } FreeOrUsed;
    HeapBlock* pNextFree;
};

class HeapBlockFreeHead : public HeapBlock  // src: PC_PDB_2019 0x141e23e30
{
public:
    unsigned __int64 uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;

    static void TreeRemove(HeapBlock* pBlock);
};

class bhkThreadMemorySource  // src: PC_PDB_2019 0x141e23e30
{
    char pad0[0x50];
    HeapBlock** pListA;
    char pad1[0x10];
    HeapBlock* pLastBlock;
    char pad2[0x58];
    int iTotalFreeBlocks;
    int iTotalBlocks;

    void MergeBlocksAdjacentToUpwards(HeapBlock* apBlock);
    void AddFreeBlock(HeapBlock* apBlock, unsigned __int64 uiMemSize);
    void RemoveFreeBlock(HeapBlock* apBlock, unsigned __int64 uiMemSize);
};

// bhkThreadMemorySource::MergeBlocksAdjacentToUpwards  // src: PC_PDB_2019 0x141e23e30
void bhkThreadMemorySource::MergeBlocksAdjacentToUpwards(HeapBlock* apBlock)
{
    int iMemSize;
    unsigned __int64 uiFlags;
    const HeapBlock* pConstBlock = apBlock;
    HeapBlock* pLastBlock = this->pLastBlock;
    HeapBlock* pBlock = (HeapBlock*)((char*)&((HeapBlockFreeHead*)apBlock)->uiParentPtrAndBlackBit
                                     + (pConstBlock->uiMemSize & 0x1FFFFFFFFFFFFFFFULL));
    if (pBlock > pLastBlock)
        return;
    if (((unsigned char)(pBlock->uiMemSize >> 62) & 1) == 0)
        return;

    iMemSize = (int)pConstBlock->uiMemSize;
    uiFlags = pConstBlock->uiMemSize & 0x2000000000000000ULL;
    unsigned __int64 uiSizeArg = (unsigned __int64)iMemSize;
    this->RemoveFreeBlock(apBlock, uiSizeArg);

    for (;;)
    {
        HeapBlock* pNextBlock = (HeapBlock*)((char*)pBlock
                                             + ((pBlock->uiMemSize & 0x1FFFFFFFFFFFFFFFULL) + 0x20));
        unsigned __int64 uiRow = ((unsigned __int64)((int)pBlock->uiMemSize + 15LL)) >> 4;
        if ((int)uiRow < 41)
        {
            HeapBlock** pSlot = &this->pListA[(int)uiRow];
            if (*pSlot == pBlock)
                *pSlot = pBlock->pNextFree;
            HeapBlock* pPrevFree = pBlock->FreeOrUsed.pPrevFree;
            HeapBlock* pNextFree = pBlock->pNextFree;
            if (pPrevFree != nullptr)
                pPrevFree->pNextFree = pNextFree;
            if (pNextFree != nullptr)
                pNextFree->FreeOrUsed.pPrevFree = pPrevFree;
            pBlock->FreeOrUsed.pPrevFree = nullptr;
            pBlock->pNextFree = nullptr;
        }
        else
        {
            HeapBlockFreeHead::TreeRemove(pBlock);
        }
        --this->iTotalFreeBlocks;
        --this->iTotalBlocks;
        iMemSize += (((unsigned int)pBlock->uiMemSize + 15u) & 0xFFFFFFF0u) + 32u;
        uiFlags |= pBlock->uiMemSize & 0x2000000000000000ULL;
        if (pBlock == pLastBlock)
            pLastBlock = apBlock;
        else
            pNextBlock->pPrevious = apBlock;
        pBlock = pNextBlock;
        if (pBlock > pLastBlock)
            break;
        if (((unsigned char)(pBlock->uiMemSize >> 62) & 1) == 0)
            break;
    }

    apBlock->uiMemSize &= 0xE000000000000000ULL;
    apBlock->uiMemSize |= (unsigned __int64)iMemSize | (uiFlags & 0x2000000000000000ULL);
    this->AddFreeBlock(apBlock, (unsigned __int64)iMemSize);
    this->pLastBlock = pLastBlock;
}
}   // namespace f4m_141e23e30

// @f4 0x141e23fc0
namespace f4m_141e23fc0 {
// src: PC_PDB_2019 0x141e23fc0 — bhkThreadMemorySource::CleanEndBlocks
typedef int BOOL;
typedef unsigned long DWORD;
typedef size_t SIZE_T;
typedef void* LPVOID;
extern "C" __declspec(dllimport) BOOL VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType);

class HeapBlock;

// src: shared symbol map 0x141b1f780 (HeapBlockFreeHead::TreeRemove)
void FUN_141b1f780(HeapBlock* block);

class HeapBlock {
public:
    union {
        int32_t size;
        uint64_t flags;
    };
    HeapBlock* pNextEnd;
    HeapBlock* pPrev;
    HeapBlock* pNext;
};

struct BhkAllocatorBase { void* vftable; };
struct BhkHeapBase { void* vftable; };

// src: PC_PDB_2019 0x141e23fc0
class bhkThreadMemorySource : public BhkAllocatorBase, public BhkHeapBase {
public:
private:
    void CleanEndBlocks();
    unsigned char pad0[0x40];
    HeapBlock** pListA;
    void* pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    unsigned char pad1[0x18];
    char* pAllocEnd;
    char* pCommitEnd;
    char* pAllocBase;
    unsigned char pad2[0x28];
    int iTotalFreeBlocks;
    int iTotalBlocks;
    bool bAllowDecommits;
};

void bhkThreadMemorySource::CleanEndBlocks()
{
    HeapBlock* block = pLastBlock;
    char* allocEnd = pAllocEnd;

    while (block) {
        if ((int)((block->flags >> 62) & 1) == 0)
            break;

        const int index = (int)(((uint64_t)block->size + 15) >> 4);
        if (index < 41) {
            if (pListA[index] == block)
                pListA[index] = block->pNext;
            HeapBlock* prev = block->pPrev;
            HeapBlock* next = block->pNext;
            if (prev)
                prev->pNext = next;
            if (next)
                next->pPrev = prev;
            block->pPrev = 0;
            block->pNext = 0;
        } else {
            FUN_141b1f780(block);
        }

        --iTotalFreeBlocks;
        --iTotalBlocks;
        allocEnd = (char*)block;
        block = block->pNextEnd;
    }

    if (!block)
        pFirstBlock = 0;

    if (bAllowDecommits) {
        char* limit = (pCommitEnd <= pAllocBase) ? pCommitEnd : pAllocBase;
        int amount = ((int)limit - (int)allocEnd) & 0xFFFC0000;
        if (amount) {
            limit -= amount;
            VirtualFree(limit, amount, 0x4000);
            pCommitEnd = limit;
        }
    }

    pLastBlock = block;
    pAllocEnd = allocEnd;
}
}   // namespace f4m_141e23fc0
