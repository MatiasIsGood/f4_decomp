// src/f4staging/f4blk_141e20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x141e22450
namespace f4m_141e22450 {
class bhkThreadMemorySource;

// src: RTTI (slot 8 of bhkThreadMemorySource's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141e22450(bhkThreadMemorySource* object)
{
}
}   // namespace f4m_141e22450

// @f4 0x141e22460
namespace f4m_141e22460 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();
uint32_t FUN_141b0e7d0(MemoryManager*, void*) throw();

class bhkThreadMemorySource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual uint32_t FUN_141e22460(void* ptr, uint32_t size);

    char pad08[0x70];
    char* begin;    // 0x78
    char pad80[0x20];
    char* end;      // 0xa0
};

uint32_t bhkThreadMemorySource::FUN_141e22460(void* ptr, uint32_t size)
{
    if ((char*)ptr >= begin && (char*)ptr < end)
        return (size + 15) & ~15u;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0e7d0(&DAT_1438cc980, ptr);
}
}   // namespace f4m_141e22460

// @f4 0x141e224c0
namespace f4m_141e224c0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct Manager_141e224c0;
struct Guard_141e224c0
{
    void* cs;
    Guard_141e224c0(void* c) throw() : cs(c) { EnterCriticalSection(cs); }
    ~Guard_141e224c0() throw() { if (cs) LeaveCriticalSection(cs); }
};
struct Entry_141e224c0
{
    uint64_t header;        // 0x00
    char pad08[0x18];
    struct Entry_141e224c0* Next() { Entry_141e224c0* after = this + 1; return (Entry_141e224c0*)((uint8_t*)after + (header & 0x1fffffffffffffffULL)); }
    bool IsMarked() const { return (header >> 62) & 1; }
};

void FUN_141e246f0(Manager_141e224c0* self, void* item) throw();
void FUN_141e23e30(Manager_141e224c0* self, Entry_141e224c0* entry) throw();
void FUN_141e23fc0(Manager_141e224c0* self) throw();

struct Manager_141e224c0
{
    char pad00[0x10];
    char lock[0x28];                // 0x10
    char* items;                    // 0x38
    char pad40[0x20];
    Entry_141e224c0* begin;         // 0x60
    Entry_141e224c0* end;           // 0x68
    char pad70[0x50];
    uint32_t itemCount;             // 0xc0

    void FUN_141e224c0();
};

void Manager_141e224c0::FUN_141e224c0()
{
    Guard_141e224c0 guard(lock);
    uint32_t count = itemCount;
    char* item = items;
    if (count)
    {
        do
        {
            FUN_141e246f0(this, item);
            --count;
            item += 0x20;
        } while (count);
    }
    for (Entry_141e224c0* e = begin; e != end; )
    {
        if (e->IsMarked())
            FUN_141e23e30(this, e);
        e = e->Next();
    }
    FUN_141e23fc0(this);
}
}   // namespace f4m_141e224c0

// @f4 0x141e22580
namespace f4m_141e22580 {
extern void* DAT_143863b98;

void* FUN_141e22580()
{
    return DAT_143863b98;
}
}   // namespace f4m_141e22580

// @f4 0x141e22590
namespace f4m_141e22590 {
class bhkThreadMemorySource;

unsigned int FUN_141e22590(const bhkThreadMemorySource*)
{
    return 0x40000u;
}
}   // namespace f4m_141e22590

// @f4 0x141e225a0
namespace f4m_141e225a0 {
uint64_t FUN_141e225a0(void *, const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint64_t *>(bytes - 0x20) &
         0x1fffffffffffffffULL;
}
}   // namespace f4m_141e225a0

// @f4 0x141e225c0
namespace f4m_141e225c0 {
extern uint64_t DAT_143863b90;

struct Source_141e225c0
{
    uint8_t unk00[0x70];
    int32_t field70;          
    uint8_t unk74[0x04];
    int32_t field78;          
    uint8_t unk7c[0x0c];
    int32_t field88;          
    uint8_t unk8c[0x04];
    int32_t field90;          
    uint8_t unk94[0x04];
    int32_t field98;          
    uint8_t unk9c[0x14];
    int32_t fieldb0;          
    uint8_t unkb4[0x08];
    int32_t fieldbc;          
    uint8_t unkc0[0x04];
    int32_t fieldc4;          
};

struct Result_141e225c0
{
    uint64_t field00;         
    uint64_t field08;         
    uint64_t field10;         
    uint64_t field18;         
    int32_t field20;          
    uint8_t unk24[0x04];
    uint64_t field28;         
};

void FUN_141e225c0(Source_141e225c0* src, Result_141e225c0* out)
{
    out->field00 = DAT_143863b90;
    out->field08 = (uint64_t)(uint32_t)src->fieldbc;
    out->field10 = (uint64_t)(uint32_t)(src->field98 - src->field90 - src->field70 + src->field88);
    out->field18 = (uint64_t)(uint32_t)src->fieldb0;
    out->field20 = (src->fieldc4 << 5) + src->field78 - src->field70 + 0xd8;
    out->field28 = (uint64_t)(uint32_t)(src->field88 - (src->fieldc4 << 5) - src->field70 - src->fieldbc);
}
}   // namespace f4m_141e225c0

// @f4 0x141e22640
namespace f4m_141e22640 {
struct CRITICAL_SECTION { uint8_t pad[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct AutoCriticalSection
{
    CRITICAL_SECTION* pSection;
    void Lock(CRITICAL_SECTION* apSection) { pSection = apSection; EnterCriticalSection(pSection); }
    void Unlock() { if (pSection) LeaveCriticalSection(pSection); }
};

struct HeapBlock
{
    union { uint64_t uiHeader; uint32_t uiSize; };
    uint8_t pad08[0x18];
};

class bhkThreadMemorySource;
extern "C" HeapBlock* FUN_141e22e20(bhkThreadMemorySource* apThis, int32_t aiSize);
extern "C" bool FUN_141e22f10(bhkThreadMemorySource* apThis, HeapBlock* apBlock, uint64_t aiSize, int32_t aiMinSplit);
extern "C" HeapBlock* FUN_141e230e0(bhkThreadMemorySource* apThis, uint64_t aiSize);

class BaseAllocator { public: virtual ~BaseAllocator(); };
class IMemoryStoreBase { public: virtual void* Allocate(uint64_t aiSize, uint32_t auiAlign) = 0; };

class bhkThreadMemorySource : public BaseAllocator, public IMemoryStoreBase
{
public:
    CRITICAL_SECTION kLock;
    uint8_t pad38[0x8C];
    uint32_t uiUsedSpace;
    virtual void* Allocate(uint64_t aiSize, uint32_t);
};

// src: PC_PDB_2019 0x141e22640
void* bhkThreadMemorySource::Allocate(uint64_t aiSize, uint32_t)
{
    AutoCriticalSection kLockGuard;
    kLockGuard.Lock(&kLock);
    bhkThreadMemorySource* pSelf = this;
    void* pResult = 0;
    HeapBlock* pBlock = FUN_141e22e20(pSelf, static_cast<int32_t>(aiSize));
    if (!pBlock || !FUN_141e22f10(pSelf, pBlock, aiSize, 0x40))
        pBlock = FUN_141e230e0(pSelf, aiSize);
    if (pBlock)
    {
        pBlock->uiHeader &= 0xBFFFFFFFFFFFFFFFULL;
        pSelf->uiUsedSpace += pBlock->uiSize;
        pResult = pBlock + 1;
    }
    kLockGuard.Unlock();
    return pResult;
}
}   // namespace f4m_141e22640

// @f4 0x141e22700
namespace f4m_141e22700 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section) throw();

struct CriticalSection_141e22700
{
    char data[0x28];
};

struct BSCriticalSection_141e22700
{
    explicit BSCriticalSection_141e22700(CriticalSection_141e22700* s) throw() : section(s) { EnterCriticalSection(section); }
    ~BSCriticalSection_141e22700() throw()
    {
        if (section)
            LeaveCriticalSection(section);
    }

    CriticalSection_141e22700* section;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class bhkThreadMemorySource;

class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    void FUN_141e22700(void* apMem);

    CriticalSection_141e22700 Lock;     // 0x10 of bhkThreadMemorySource
    char pad30[0xd8 - 0x38];
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap
{
public:
private:
    friend class IMemoryHeap;
    void BaseNonRowBlockFree(void* apMem) throw();
};

void IMemoryHeap::FUN_141e22700(void* apMem)
{
    bhkThreadMemorySource* self = (bhkThreadMemorySource*)((char*)this - 8);
    BSCriticalSection_141e22700 guard(&Lock);
    self->BaseNonRowBlockFree(apMem);
}
}   // namespace f4m_141e22700

// @f4 0x141e22760
namespace f4m_141e22760 {
class bhkThreadMemorySource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Owns(void* ptr);

    char pad08[0x68];
    char* begin;    // 0x70
    char pad78[0x20];
    char* end;      // 0x98
};

bool bhkThreadMemorySource::Owns(void* ptr)
{
    return (char*)ptr >= begin && (char*)ptr < end;
}
}   // namespace f4m_141e22760

// @f4 0x141e22780
namespace f4m_141e22780 {
extern "C" uint64_t FUN_141e22780(void* unk_rcx, uint64_t* unk_rdx_minus_0x20)
{
    uint64_t value = unk_rdx_minus_0x20[-4];
    uint64_t mask = 0x1fffffffffffffff;

    return value & mask;
}
}   // namespace f4m_141e22780

// @f4 0x141e227a0
namespace f4m_141e227a0 {
struct _RTL_CRITICAL_SECTION {
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

// src: PC_PDB_2019 0x141e227a0

struct HeapStats {
	const char* pHeapName;
	unsigned __int64 MemHeapSize;
	unsigned __int64 MemHeapCommitted;
	unsigned __int64 iMemAllocatedToBlocks;
	int iNumBlocks;
	int iNumFreeBlocks;
	unsigned __int64 iMemFreeInBlocks;
	unsigned __int64 iMemUsedInBlocks;
	unsigned __int64 iSmallestFreeBlock;
	unsigned __int64 iLargestFreeBlock;
	unsigned __int64 iHeapOverhead;
	unsigned __int64 iFreeListOverhead;
	unsigned __int64 iBlockOverhead;
	unsigned __int64 iTotalFree;
};

struct HeapBlock {
	unsigned __int64 uiMemSize;
	HeapBlock* pPrevious;
	HeapBlock* pFreeOrUsed;
	HeapBlock* pNextFree;

	unsigned __int64 GetSize() const { return uiMemSize & 0x1fffffffffffffffull; }
	HeapBlock* GetNext() { return (HeapBlock*)((char*)(this + 1) + GetSize()); }
	bool IsFree() const { return ((uiMemSize >> 62) & 1) != 0; }
	bool IsMega() const { return ((uiMemSize >> 61) & 1) != 0; }
};

struct BSCriticalSection {
	_RTL_CRITICAL_SECTION CriticalSection;
};

struct BSAutoLockCS {
	BSCriticalSection* m_lock;
	BSAutoLockCS(BSCriticalSection* aLock) : m_lock(aLock) { EnterCriticalSection(&m_lock->CriticalSection); }
	~BSAutoLockCS() { if (m_lock) LeaveCriticalSection(&m_lock->CriticalSection); }
};

extern const char* DAT_143863b88;

class bhkThreadMemorySource {
public:
	virtual void GetHeapStats(HeapStats* apStats, bool abFullBlockInfo);

	BSCriticalSection Lock;
	void* pRowA;
	void* pSmallRowIndexA;
	void* pLargeRowIndexA;
	void* pListA;
	void* pLargeFreeTreeA;
	HeapBlock* pFirstBlock;
	HeapBlock* pLastBlock;
	void* pMemoryRoot;
	char* pAllocBase;
	char* pBlockStart;
	char* pAllocEnd;
	char* pCommitEnd;
	char* pBlockPageCommit;
	char* pAddressSpaceEnd;
	void* pMegaBlockPageList;
	void* pCurrMegaBlockPageAlloc;
	int iAddressSpaceSize;
	int iTotalFreeBlockPages;
	unsigned int uiUsedRows;
	int iTotalAllocated;
	int iTotalFreeBlocks;
	int iTotalBlocks;
	bool bAllowDecommits;
};

void bhkThreadMemorySource::GetHeapStats(HeapStats* apStats, bool abFullBlockInfo)
{
	BSAutoLockCS kLock(&Lock);

	apStats->pHeapName = DAT_143863b88;
	apStats->MemHeapSize = iAddressSpaceSize;
	apStats->MemHeapCommitted = (unsigned __int64)(pAddressSpaceEnd - pBlockPageCommit) - (unsigned __int64)pAllocBase + (unsigned __int64)pCommitEnd;
	apStats->iMemAllocatedToBlocks = iTotalAllocated;
	apStats->iNumBlocks = iTotalBlocks;
	apStats->iNumFreeBlocks = iTotalFreeBlocks;
	apStats->iHeapOverhead = 0xd8;
	apStats->iFreeListOverhead = (unsigned __int64)(pBlockStart - pAllocBase);
	apStats->iBlockOverhead = iTotalBlocks * 32;
	HeapBlock* pBlock = pFirstBlock;
	apStats->iMemFreeInBlocks = (unsigned __int64)pCommitEnd - ((long long)(iTotalBlocks - iTotalFreeBlocks) << 5) - iTotalAllocated - (unsigned __int64)pBlockStart;
	apStats->iMemUsedInBlocks = ((long long)(iTotalBlocks - iTotalFreeBlocks) << 5) + iTotalAllocated;
	apStats->iSmallestFreeBlock = 0xfffffff;
	apStats->iLargestFreeBlock = 0;

	if (abFullBlockInfo) {
		apStats->iMemFreeInBlocks = 0;
		apStats->iMemUsedInBlocks = 0;
		if (pBlock) {
			do {
				unsigned __int64 size = pBlock->GetSize();
				if (pBlock->IsFree()) {
					apStats->iMemFreeInBlocks += size + 32;
					if (size < apStats->iSmallestFreeBlock)
						apStats->iSmallestFreeBlock = size;
					if (size > apStats->iLargestFreeBlock)
						apStats->iLargestFreeBlock = size;
					if (pBlock->IsMega())
						apStats->MemHeapCommitted -= (((unsigned int)size + 32 + (unsigned int)(size_t)pBlock) & 0xfffc0000) - (((unsigned int)(size_t)pBlock + 0x3ffff) & 0xfffc0000);
				} else {
					apStats->iMemUsedInBlocks += size + 32;
				}
				if (pBlock == pLastBlock)
					break;
				pBlock = pBlock->GetNext();
			} while (pBlock);
		}
		if (apStats->iNumFreeBlocks == 0)
			apStats->iSmallestFreeBlock = 0;
	}
	apStats->iTotalFree = apStats->iMemFreeInBlocks - apStats->iMemAllocatedToBlocks + apStats->MemHeapSize;
}
}   // namespace f4m_141e227a0

// @f4 0x141e22990
namespace f4m_141e22990 {
class bhkThreadMemorySource;

// src: RTTI (slot 13 of bhkThreadMemorySource's vtable); the function's name is not known. Answers whether a block of
// the given size is small enough (at most 0x200 bytes) for this source.
bool FUN_141e22990(bhkThreadMemorySource* object, size_t size)
{
    return size <= 0x200;
}
}   // namespace f4m_141e22990

// @f4 0x141e229b0
namespace f4m_141e229b0 {
uint64_t FUN_141e229b0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value2;
    *reinterpret_cast<uint16_t*>(arg1 + 0x1a) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x1a) + static_cast<uint16_t>(0xffff));
    return value1;
}
}   // namespace f4m_141e229b0

// @f4 0x141e229d0
namespace f4m_141e229d0 {
struct FreeList_141e229d0 {
    char unused0[0x10];
    void* head;
    char unused18[2];
    uint16_t count;
};

// Pushes a free block onto the list: links it to the old head, counts it and makes it the new head.
void FUN_141e229d0(FreeList_141e229d0* list, void** block)
{
    *block = list->head;
    ++list->count;
    list->head = block;
}
}   // namespace f4m_141e229d0

// @f4 0x141e229f0
namespace f4m_141e229f0 {
struct Node_141e229f0 {
    Node_141e229f0* next;
    Node_141e229f0* prev;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint16_t unk1a;
    uint32_t unk1c;
};

struct List_141e229f0 {
    Node_141e229f0* head;
    Node_141e229f0* tail;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void FUN_141e229f0(List_141e229f0* self, Node_141e229f0* node)
{
    Node_141e229f0* next = node->prev;
    if (next == node) {
        self->head = nullptr;
        self->tail = nullptr;
    } else {
        if (node == self->tail) {
            self->tail = nullptr;
        }
        if (node == self->head) {
            self->head = next;
        }
        Node_141e229f0* prev = node->next;
        next->next = prev;
        Node_141e229f0* prev2 = node->next;
        prev2->prev = next;
    }
    uint32_t size = node->unk18;
    node->prev = nullptr;
    node->next = nullptr;
    self->unk10 -= size;
    self->unk18 += 0xFFFFE000U;
}
}   // namespace f4m_141e229f0

// @f4 0x141e22a40
namespace f4m_141e22a40 {
struct FUN_141e22a40_Item {
    FUN_141e22a40_Item* next;
};

struct FUN_141e22a40_Block {
    FUN_141e22a40_Block* next;
    FUN_141e22a40_Block* prev;
    FUN_141e22a40_Item* freeItems;
    uint16_t itemCount;
    uint16_t freeCount;
};

struct FUN_141e22a40_Pool {
    FUN_141e22a40_Block* head;
    FUN_141e22a40_Block* current;
    uint32_t freeTotal;
    uint32_t pad;
    uint32_t totalBytes;
    int32_t itemSize;
};

// Links a fresh block into the pool's block ring and threads its memory into a list of free items.
void FUN_141e22a40(FUN_141e22a40_Pool* pool, FUN_141e22a40_Block* block, int bytes, FUN_141e22a40_Item* memory)
{
    pool->totalBytes += 0x2000;
    if (pool->head) {
        block->prev = pool->head;
        block->next = pool->head->next;
        pool->head->next->prev = block;
        pool->head->next = block;
    } else {
        block->next = block;
        block->prev = block;
    }
    FUN_141e22a40_Item* freeItems = 0;
    uint16_t count = 0;
    while (bytes >= pool->itemSize) {
        memory->next = freeItems;
        freeItems = memory;
        bytes -= pool->itemSize;
        memory = (FUN_141e22a40_Item*)((char*)memory + pool->itemSize);
        ++count;
    }
    block->freeItems = freeItems;
    block->freeCount = count;
    block->itemCount = count;
    pool->current = block;
    pool->freeTotal += count;
    pool->head = block;
}
}   // namespace f4m_141e22a40

// @f4 0x141e22bf0
namespace f4m_141e22bf0 {
struct HeapBlock;
struct HeapBlockFreeHead;

class bhkThreadMemorySource
{
    struct Row
    {
        HeapBlock* pFreeBlock;
        HeapBlock* pFirstBlock;
        HeapBlock* pLastBlock;
        unsigned int uiFreeBlocks;
        unsigned int uiBlockSize;
    };

    unsigned char allocatorBasesAndLock[0x38];
    Row* pRowA;
    unsigned short* pSmallRowIndexA;
    unsigned short* pLargeRowIndexA;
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
    unsigned char megaBlockPages[0x10];
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;

    void ConstructTables();

    void AddRow(unsigned int blockSize)
    {
        memset(pRowA + uiUsedRows, 0, sizeof(Row));
        pRowA[uiUsedRows].uiBlockSize = blockSize;
        ++uiUsedRows;
    }
};

// src: PC_PDB_2019 0x141e22bf0
void bhkThreadMemorySource::ConstructTables()
{
    const unsigned int smallCount = 41;
    const unsigned int largeCount = 8;
    pSmallRowIndexA = reinterpret_cast<unsigned short*>(pAllocBase);
    pLargeRowIndexA = pSmallRowIndexA + smallCount;
    char* cursor = reinterpret_cast<char*>(
        (reinterpret_cast<uintptr_t>(pLargeRowIndexA + largeCount) + 7) & ~uintptr_t(7));
    pRowA = reinterpret_cast<Row*>(cursor);

    unsigned int remaining = smallCount;
    unsigned int previousSmallRow = smallCount;
    for (; remaining != 0; --remaining)
    {
        const size_t smallIndex = size_t(remaining) - 1;
        size_t size = smallIndex << 4;
        size_t alignment;
        if (size > 512)
        {
            size = 640;
            alignment = 128;
        }
        else if (size == 512)
            alignment = 128;
        else if (size >= 256)
            alignment = 64;
        else
            alignment = size >= 64 ? 32 : 16;

        const size_t blockSize = (size - 1 + alignment) & ~(alignment - 1);
        const unsigned int row = static_cast<unsigned int>(blockSize >> 4);
        if (row != previousSmallRow)
        {
            AddRow(static_cast<unsigned int>(blockSize));
            cursor += sizeof(Row);
            previousSmallRow = row;
        }

        const unsigned short rowIndex = static_cast<unsigned short>(uiUsedRows) - 1;
        unsigned short* table = pSmallRowIndexA;
        table[smallIndex] = rowIndex;
    }

    remaining = largeCount;
    unsigned int previousLargeRow = largeCount;
    for (; remaining != 0; --remaining)
    {
        const size_t size = size_t(remaining) << 10;
        size_t blockSize;
        if (size > 4096)
            blockSize = 8192;
        else if (size > 2048)
            blockSize = 4096;
        else
            blockSize = size > 1024 ? 2048 : 1024;

        const unsigned int row = (static_cast<unsigned int>(blockSize) - 1) >> 10;
        if (row != previousLargeRow)
        {
            AddRow(static_cast<unsigned int>(blockSize));
            cursor += sizeof(Row);
            previousLargeRow = row;
        }

        const unsigned short rowIndex = static_cast<unsigned short>(uiUsedRows) - 1;
        pLargeRowIndexA[remaining - 1] = rowIndex;
    }

    pListA = reinterpret_cast<HeapBlock**>(cursor);
    cursor += smallCount * sizeof(*pListA);
    char* listStart = reinterpret_cast<char*>(pListA);
    memset(listStart, 0, cursor - listStart);

    pLargeFreeTreeA = reinterpret_cast<HeapBlockFreeHead**>(cursor);
    cursor += 32 * sizeof(*pLargeFreeTreeA);
    char* treeStart = reinterpret_cast<char*>(pLargeFreeTreeA);
    memset(treeStart, 0, cursor - treeStart);

    pBlockStart = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(cursor) + 127) & ~uintptr_t(127));
    pAllocEnd = pBlockStart;
}
}   // namespace f4m_141e22bf0

// @f4 0x141e22e20
namespace f4m_141e22e20 {
struct HeapBlock;          // src: PDB 1.10.155
struct HeapBlockFreeHead;  // src: PDB 1.10.155

// Header in front of every block the thread memory source hands out.
struct HeapBlock  // src: PDB 1.10.155
{
    unsigned __int64 uiMemSize;
    HeapBlock* pPrevious;
    union
    {
        struct { HeapBlock* pPrevFree; } Free;
        struct
        {
            unsigned int uiMemContext : 8;
            unsigned int uiStackTrace : 22;
            unsigned int uiCheckPoint : 2;
        } Used;
    } FreeOrUsed;
    HeapBlock* pNextFree;

    // Marks a block that carries a stack trace request on its current context.
    bool IsContinuation() const  // src: reasoned
    {
        return ((uiMemSize >> 61) & 1) != 0;
    }
};

// First free block of a run; also a node of the large free tree.
struct HeapBlockFreeHead : HeapBlock  // src: PDB 1.10.155
{
    unsigned __int64 uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;
};

// Per-thread block cache in front of the main Havok memory source.
struct bhkThreadMemorySource  // src: PDB 1.10.155
{
    char m_header[0x50];                  // allocator bases, lock and row index tables
    HeapBlock** pListA;                   // 0x50  free block heads by sixteen-byte row
    HeapBlockFreeHead** pLargeFreeTreeA;  // 0x58  free trees by kilobyte row
    HeapBlock* pFirstBlock;               // 0x60
    HeapBlock* pLastBlock;                // 0x68
    void* pMemoryRoot;                    // 0x70
    char* pAllocBase;                     // 0x78
    char* pBlockStart;                    // 0x80
    char* pAllocEnd;                      // 0x88

private:
    HeapBlock* RequestHeapBlock(int ainBytes);  // src: PC_PDB_2019 0x141e22e20
};

HeapBlockFreeHead* FUN_141b1f9f0(HeapBlockFreeHead* pNode, unsigned __int64 uiBytes);

// src: PC_PDB_2019 0x141e22e20
HeapBlock* bhkThreadMemorySource::RequestHeapBlock(int ainBytes)
{
    unsigned __int64 uiBytes = ainBytes;
    HeapBlock* pResult = nullptr;
    __int64 iRow = (int)((uiBytes + 15) >> 4);

    // Small blocks: first non-empty free list at or above the requested row.
    if (iRow < 41)
    {
        HeapBlock** ppFree = &this->pListA[iRow];
        do
        {
            pResult = *ppFree;
            ++iRow;
            ++ppFree;
            if (pResult != nullptr)
                return pResult;
        } while (iRow < 41);
    }

    // Large blocks: search the free trees, starting at the tree for this size.
    int iBit = 0;
    _BitScanReverse((unsigned long*)&iBit, (unsigned long)((uiBytes + 1023) >> 10));
    __int64 iTree = iBit;
    HeapBlockFreeHead* pRun;
    HeapBlockFreeHead* pRunStart;
    do
    {
        pRun = FUN_141b1f9f0(this->pLargeFreeTreeA[iTree], uiBytes);
        pRunStart = pRun;
        if (pRun != nullptr)
            goto ScanRun;
    } while (++iTree < 32);
    goto Done;

ScanRun:
    for (HeapBlock* pBlock = pRun; pBlock != nullptr; pBlock = pBlock->pNextFree)
    {
        // The first block of the run and a traced block each score one higher;
        // an offset of all ones marks a block that must not be handed out.
        unsigned int uiOffset = (unsigned int)(__int64)pBlock - (unsigned int)(__int64)this->pBlockStart;
        if (pBlock == pRunStart)
            ++uiOffset;
        if (pBlock->IsContinuation())
            ++uiOffset;
        if (uiOffset < 0xFFFFFFFFu)
            pResult = pBlock;
    }

Done:
    return pResult;
}
}   // namespace f4m_141e22e20

// @f4 0x141e22f10
namespace f4m_141e22f10 {
extern "C" __declspec(dllimport) void *__stdcall VirtualAlloc(void *lpAddress, unsigned __int64 dwSize,
                                                             unsigned long flAllocationType, unsigned long flProtect);

extern BSFixedString DAT_146577398;

class HeapBlock {
public:
  enum : unsigned __int64 {
    SIZE_MASK = 0x1fffffffffffffffULL,
    FLAG_MASK = 0xe000000000000000ULL,
    UNCOMMITTED = 0x2000000000000000ULL,
  };
  unsigned __int64 uiSizeAndFlags;
  HeapBlock *pPrevBlock;
  void *pad10[2];

  unsigned __int64 GetSize() const { return uiSizeAndFlags & SIZE_MASK; }
  char *GetData() { return reinterpret_cast<char *>(this + 1); }
  HeapBlock *GetNextBlock() { return reinterpret_cast<HeapBlock *>(GetData() + GetSize()); }
  void InitAsFree(unsigned __int64 aiSize);
};

class bhkThreadMemorySource {
public:
  char pad00[0x68];
  HeapBlock *pLastBlock;
  char pad70[0xcc - 0x70];
  int iTotalBlocks;
  bool bAllowDecommits;

private:
  void RemoveFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
  void AddFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
  void MergeBlocksAdjacentToUpwards(HeapBlock *apBlock);
  void DecommitPages(HeapBlock *apBlock);
  void CleanEndBlocks();
  bool TryCommitPages(HeapBlock *apBlock);
  bool TryUseBlockForAllocation(HeapBlock *apBlock, unsigned __int64 ainBytes, int aiSplitMin);
};

static __forceinline char *AlignUp(char *p) {
  return reinterpret_cast<char *>((reinterpret_cast<unsigned __int64>(p) + 0x3ffff) & ~0x3ffffULL);
}
static __forceinline char *AlignDown(char *p) {
  return reinterpret_cast<char *>(reinterpret_cast<unsigned __int64>(p) & ~0x3ffffULL);
}
// src: PC_PDB_2019 0x141e22f10
bool bhkThreadMemorySource::TryUseBlockForAllocation(HeapBlock *apBlock, unsigned __int64 ainBytes, int aiSplitMin) {
  bool bResult = false;
  int iSize = static_cast<int>(apBlock->GetSize());
  unsigned __int64 uiRemaining = iSize - ainBytes;
  RemoveFreeBlock(apBlock, iSize);
  if (static_cast<unsigned int>(uiRemaining) >= aiSplitMin + sizeof(HeapBlock)) {
    HeapBlock *pNewBlock = reinterpret_cast<HeapBlock *>(apBlock->GetData() + ainBytes);
    unsigned __int64 uiNewSize = uiRemaining - sizeof(HeapBlock);
    unsigned __int64 uiUncommitted = apBlock->uiSizeAndFlags & HeapBlock::UNCOMMITTED;
    bool bCommitted = true;
    if (uiUncommitted) {
      char *pEnd = apBlock->GetData() + iSize;
      char *pNewEnd = pNewBlock->GetData() + sizeof(HeapBlock);
      char *pCommitEnd = AlignUp(pEnd < pNewEnd ? pEnd : pNewEnd);
      char *pCommitStart = AlignDown(reinterpret_cast<char *>(apBlock));
      DAT_146577398.QString();
      if (!VirtualAlloc(pCommitStart, pCommitEnd - pCommitStart, 0x1000, 4)) {
        bCommitted = false;
      } else {
        if (pCommitEnd == reinterpret_cast<char *>(pNewBlock) + uiRemaining)
          uiUncommitted = 0;
        apBlock->uiSizeAndFlags &= ~HeapBlock::UNCOMMITTED;
      }
    }
    if (bCommitted) {
      pNewBlock->InitAsFree(uiNewSize);
      pNewBlock->pPrevBlock = apBlock;
      pNewBlock->uiSizeAndFlags |= uiUncommitted & HeapBlock::UNCOMMITTED;
      if (apBlock == pLastBlock)
        pLastBlock = pNewBlock;
      else
        pNewBlock->GetNextBlock()->pPrevBlock = pNewBlock;
      AddFreeBlock(pNewBlock, uiNewSize);
      ++iTotalBlocks;
      apBlock->uiSizeAndFlags &= HeapBlock::FLAG_MASK;
      apBlock->uiSizeAndFlags |= ainBytes;
      MergeBlocksAdjacentToUpwards(pNewBlock);
      if (bAllowDecommits)
        DecommitPages(pNewBlock);
      CleanEndBlocks();
      bResult = true;
    }
  } else {
    bResult = TryCommitPages(apBlock);
  }
  if (!bResult)
    AddFreeBlock(apBlock, iSize);
  return bResult;
}
}   // namespace f4m_141e22f10
