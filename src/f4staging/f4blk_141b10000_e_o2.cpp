// src/f4staging/f4blk_141b10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x141b1e000
namespace f4m_141b1e000 {
class ScrapHeap;

int FUN_141b1e000(const ScrapHeap*)
{
    return 0;
}
}   // namespace f4m_141b1e000

// @f4 0x141b1e010
namespace f4m_141b1e010 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIMemoryStoreBase@@)
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase() {}
};

// src: RTTI (.?AVIMemoryStore@@)
class IMemoryStore : public IMemoryStoreBase {
public:
    virtual ~IMemoryStore() {}
};

// src: RTTI (slot 0 of IMemoryStore's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryStore* object, unsigned int flags)
{
    object->IMemoryStore::~IMemoryStore();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b1e010

// @f4 0x141b1e060
namespace f4m_141b1e060 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIMemoryStoreBase@@)
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase() {}
};

// src: RTTI (slot 0 of IMemoryStoreBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryStoreBase* object, unsigned int flags)
{
    object->IMemoryStoreBase::~IMemoryStoreBase();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b1e060

// @f4 0x141b1e0b0
namespace f4m_141b1e0b0 {
struct DispatchObject141b1e0b0 { const void* dispatch; };
extern const char DAT_142e0b1c8[];
void FUN_141b1dfe0(DispatchObject141b1e0b0* self);

void FUN_141b1e0b0(DispatchObject141b1e0b0* self)
{
    self->dispatch = DAT_142e0b1c8;
    FUN_141b1dfe0(self);
}
}   // namespace f4m_141b1e0b0

// @f4 0x141b1e0d0
namespace f4m_141b1e0d0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned __int64, unsigned int);
};



void FUN_141b1e0d0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V8(auiArg1, 0);
}
}   // namespace f4m_141b1e0d0

// @f4 0x141b1e0e0
namespace f4m_141b1e0e0 {
class Target_141b1e0e0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void* Slot09(void* value, void* extra);
};

// src: reasoned; vtable slot 9 with the value the argument points to and null. Name unknown.
void* FUN_141b1e0e0(Target_141b1e0e0* target, void* const* value)
{
    return target->Slot09(*value, 0);
}
}   // namespace f4m_141b1e0e0

// @f4 0x141b1e100
namespace f4m_141b1e100 {
// src: PC_PDB_2019 0x141b1e100
// Unidentified virtual members are numbered by slot.
class IMemoryStore
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual bool ContainsBlockImpl(void const* apBlock) const = 0;
};

class IMemoryHeap : public IMemoryStore
{
    virtual bool ContainsBlockImpl(void const* apBlock) const override;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;

    // src: reasoned from the heap membership query
    virtual bool PointerInHeap(void const* apBlock) const = 0;
};

// src: PC_PDB_2019 0x141b1e100
bool IMemoryHeap::ContainsBlockImpl(void const* apBlock) const
{
    return PointerInHeap(apBlock);
}
}   // namespace f4m_141b1e100

// @f4 0x141b1e110
namespace f4m_141b1e110 {
struct ConstructedObject;
void FUN_141b1dfc0(ConstructedObject*);

extern const char DAT_142e0b498;

struct Heap_141b1e110 {
    const void* vtable;
    CRITICAL_SECTION lock;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint32_t unka0;
    uint8_t unka4;
    uint8_t unka5;
};

Heap_141b1e110* FUN_141b1e110(Heap_141b1e110* self, uint64_t arg48, uint64_t arg50, uint64_t arg30, uint32_t arg40, uint8_t arga5, uint8_t arga4)
{
    FUN_141b1dfc0((ConstructedObject*)self);
    self->vtable = &DAT_142e0b498;
    InitializeCriticalSection(&self->lock);
    self->unk40 = arg40;
    self->unk60 = 0;
    self->unk68 = 0;
    self->unk70 = 0;
    self->unk78 = 0;
    self->unk80 = 0;
    self->unk88 = 0;
    self->unk90 = 0;
    self->unk98 = 0;
    self->unka0 = 0;
    self->unka4 = arga4;
    self->unk30 = arg30;
    self->unka5 = arga5;
    self->unk48 = arg48;
    self->unk50 = arg50;
    self->unk58 = arg50;
    self->unk44 = 0;
    self->unk38 = 0x30;
    return self;
}
}   // namespace f4m_141b1e110

// @f4 0x141b1e1e0
namespace f4m_141b1e1e0 {
uint64_t FUN_141b1e0b0(uint64_t);

extern unsigned char DAT_142e0b498[];

uint64_t FUN_141b1e1e0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142e0b498);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>((arg1 + 8)));
    return FUN_141b1e0b0(arg1);
}
}   // namespace f4m_141b1e1e0

// @f4 0x141b1e220
namespace f4m_141b1e220 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_141b1e220(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_141b1e220

// @f4 0x141b1e230
namespace f4m_141b1e230 {
struct CRITICAL_SECTION {
    void* debugInfo;
    long lockCount, recursionCount;
    void* owningThread;
    void* semaphore;
    size_t spinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

struct HeapStats {
    const char* pName;
    size_t iMemHeapSize, iCurrentSize, iMemAllocated;
    int iNumBlocks, iNumFreeBlocks;
    size_t iFreeSize, iUsedSize, iMinFreeBlock, iMaxFreeBlock;
    size_t iHeapStructSize, iFreeListBytes, iBlockTableBytes, iTotalFree;
};
struct HeapBlock {
    size_t sizeAndFlags;
    size_t GetSize() const { return sizeAndFlags & 0x1fffffffffffffffULL; }
    bool Flag(unsigned bit) const { return ((sizeAndFlags >> bit) & 1) != 0; }
    bool IsFree() const { return Flag(62) && !Flag(61); }
    HeapBlock* links[3];

    HeapBlock* GetNext() {
        return reinterpret_cast<HeapBlock*>(reinterpret_cast<char*>(this + 1) + GetSize());
    }
};
struct HeapLockGuard {
    CRITICAL_SECTION* lock;
    explicit HeapLockGuard(CRITICAL_SECTION* section) : lock(section) { EnterCriticalSection(lock); }
    ~HeapLockGuard() { if (lock) LeaveCriticalSection(lock); }
};
class AbstractHeap {
public:
    virtual void GetHeapStats(HeapStats*, bool);
    CRITICAL_SECTION CriticalSectionO;
    const char* pName;
    size_t MinFreeBlockSize;
    unsigned iPageSize, iPageSizeFlag;
    size_t MemHeapSize, iInitialSize, iCurrentSize, iWastedMemory, iMemAllocated,
           iMemAllocatedHigh, iBlockMemAllocated;
    char* pMemHeap;
    int iNumBlocks;
    HeapBlock* pBlockHead;
    HeapBlock* pBlockTail;
    int iNumFreeBlocks;
    bool bAllowDecommits, bSupportsSwapping;
    HeapBlock* SmallFreeListsA[32];
    class HeapBlockFreeHead* LargeFreeTreeA[32];
};

// src: PC_PDB_2019 0x141b1e230
void AbstractHeap::GetHeapStats(HeapStats* apStats, bool abFullBlockInfo) {
    HeapLockGuard guard(&CriticalSectionO);
    apStats->pName = pName;
    apStats->iMemHeapSize = static_cast<unsigned>(MemHeapSize);
    apStats->iCurrentSize = static_cast<unsigned>(iCurrentSize);
    apStats->iMemAllocated = static_cast<int>(iMemAllocated);
    apStats->iNumBlocks = iNumBlocks;
    apStats->iNumFreeBlocks = iNumFreeBlocks;
    apStats->iHeapStructSize = sizeof(*this);
    apStats->iFreeListBytes = sizeof(SmallFreeListsA) + sizeof(LargeFreeTreeA);
    apStats->iBlockTableBytes = iNumBlocks * static_cast<int>(sizeof(HeapBlock));
    HeapBlock* block = pBlockHead;
    apStats->iFreeSize = static_cast<int>(iMemAllocated - iBlockMemAllocated);
    apStats->iUsedSize = static_cast<int>(iBlockMemAllocated);
    apStats->iMinFreeBlock = 0xfffffff;
    apStats->iMaxFreeBlock = 0;
    if (abFullBlockInfo) {
        apStats->iFreeSize = 0;
        apStats->iUsedSize = 0;
        while (block) {
            if (block->IsFree()) {
                size_t size = block->GetSize();
                apStats->iFreeSize += static_cast<int>(size + sizeof(HeapBlock));
                if (size < apStats->iMinFreeBlock)
                    apStats->iMinFreeBlock = static_cast<int>(size);
                if (size > apStats->iMaxFreeBlock)
                    apStats->iMaxFreeBlock = static_cast<int>(size);
            } else {
                apStats->iUsedSize += static_cast<int>(block->GetSize() + sizeof(HeapBlock));
            }
            block = block == pBlockTail ? 0 : block->GetNext();
        }
        if (!apStats->iNumFreeBlocks)
            apStats->iMinFreeBlock = 0;
    }
    apStats->iTotalFree = apStats->iMemHeapSize - apStats->iMemAllocated + apStats->iFreeSize;
}
}   // namespace f4m_141b1e230

// @f4 0x141b1e3b0
namespace f4m_141b1e3b0 {
struct Heap_141b1e3b0 {
    char unk00[0x30];
    void* base;            // 30
    char unk38[0x10];
    unsigned int blocks;   // 48
    char unk4c[0xc];
    unsigned int capacity; // 58
    char unk5c[0xc];
    unsigned int used;     // 68
    char unk6c[0xc];
    unsigned int freeSize; // 78
    char unk7c[0xc];
    unsigned int pages;    // 88
};

struct Stats_141b1e3b0 {
    void* base;                 // 00
    unsigned long long used;    // 08
    unsigned long long capacity;// 10
    unsigned long long blocks;  // 18
    unsigned int overhead;      // 20
    unsigned int unk24;         // 24
    unsigned long long inUse;   // 28
};

// src: reasoned; fills the heap statistics. Name unknown.
void FUN_141b1e3b0(const Heap_141b1e3b0* heap, Stats_141b1e3b0* stats)
{
    stats->base = heap->base;
    stats->used = heap->used;
    stats->capacity = heap->capacity;
    stats->blocks = heap->blocks;
    stats->overhead = heap->pages * 32 + 0x2a8;
    stats->inUse = heap->capacity - heap->freeSize;
}
}   // namespace f4m_141b1e3b0

// @f4 0x141b1e3f0
namespace f4m_141b1e3f0 {
class MemoryHeap;

bool FUN_141b1e3f0(const MemoryHeap*)
{
    return true;
}
}   // namespace f4m_141b1e3f0

// @f4 0x141b1e400
namespace f4m_141b1e400 {
struct Object_141b1e400
{
    uint8_t unk00[0x40];
    uint32_t value; // 0x40
};

// Returns the 32-bit field at offset 0x40.
uint32_t FUN_141b1e400(const Object_141b1e400* object)
{
    return object->value;
}
}   // namespace f4m_141b1e400

// @f4 0x141b1e410
namespace f4m_141b1e410 {
struct AllocationContext;

struct AllocationDispatch
{
    void (*allocationOperations[15])();
    void* (*reserve)(AllocationContext*, size_t, size_t);
};

struct AllocationContext
{
    AllocationDispatch* dispatch;
    uint8_t allocatorState[0x40];
    size_t reserveSize;
    size_t committedSize;
    size_t alignment;
    uint8_t arenaState[0x20];
    void* reservation;
    uint8_t trackingState[0x20];
    uint8_t availableBins[256];
    uint8_t occupiedBins[256];
};

void FUN_141b1e410(AllocationContext* context)
{
    context->reservation = context->dispatch->reserve(context, context->reserveSize, context->alignment);
    if (!context->reservation)
        exit(0);

    memset(context->availableBins, 0, sizeof(context->availableBins));
    memset(context->occupiedBins, 0, sizeof(context->occupiedBins));
}
}   // namespace f4m_141b1e410

// @f4 0x141b1e470
namespace f4m_141b1e470 {
extern "C" void FUN_141b1f780(void* node);

struct Node_141b1e470 {
    uint64_t flags;
    uint8_t unk08[8];
    Node_141b1e470* prev;
    Node_141b1e470* next;
};

struct Cls_141b1e470 {
    uint8_t unk00[0x48];
    uint8_t unk48[0x38];
    uint8_t unk80[0x20];
    uint32_t unk_a0;
    uint8_t unk_a4[4];
    Node_141b1e470* buckets_a8[0x20];
    Node_141b1e470* buckets_1a8[0x20];
};

extern "C" void FUN_141b1e470(Cls_141b1e470* self)
{
    const uint64_t mask = 0x1fffffffffffffffULL;
    const uint64_t clearMask = 0xbfffffffffffffffULL;

    Node_141b1e470** bucket = self->buckets_a8;
    for (uint32_t i = 0; i < 0x20; ++i) {
        Node_141b1e470* node = *bucket;
        while (node != nullptr) {
            uint64_t v = (node->flags & mask) + 0xf;
            v >>= 4;
            uint64_t idx = v > 1 ? v : 1;
            --idx;
            if (idx < 0x20) {
                if (self->buckets_a8[idx] == node) {
                    self->buckets_a8[idx] = node->next;
                }
                Node_141b1e470* prev = node->prev;
                Node_141b1e470* next = node->next;
                if (prev != nullptr) {
                    prev->next = next;
                }
                if (next != nullptr) {
                    next->prev = prev;
                }
                node->prev = nullptr;
                node->next = nullptr;
            } else {
                FUN_141b1f780(node);
            }
            node->flags &= clearMask;
            --self->unk_a0;
            node = *bucket;
        }
        ++bucket;
    }

    Node_141b1e470** bucket2 = self->buckets_1a8;
    for (uint32_t i = 0; i < 0x20; ++i) {
        Node_141b1e470* node = *bucket2;
        while (node != nullptr) {
            uint64_t v = (node->flags & mask) + 0xf;
            v >>= 4;
            uint64_t idx = v > 1 ? v : 1;
            --idx;
            if (idx < 0x20) {
                if (self->buckets_a8[idx] == node) {
                    self->buckets_a8[idx] = node->next;
                }
                Node_141b1e470* prev = node->prev;
                Node_141b1e470* next = node->next;
                if (prev != nullptr) {
                    prev->next = next;
                }
                if (next != nullptr) {
                    next->prev = prev;
                }
                node->prev = nullptr;
                node->next = nullptr;
            } else {
                FUN_141b1f780(node);
            }
            node->flags &= clearMask;
            --self->unk_a0;
            node = *bucket2;
        }
        ++bucket2;
    }

    void** vtbl = *reinterpret_cast<void***>(self);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x80);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0x10])(self, arg);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x80) = nullptr;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x48) = nullptr;
}
}   // namespace f4m_141b1e470

// @f4 0x141b1ee20
namespace f4m_141b1ee20 {
class AbstractHeap;
class HeapBlock;
class AbstractHeap {
protected:
    void BaseFree(void * apPointer);
    void TryAndDefragment(HeapBlock *);
    void AddBlockToFreeList(HeapBlock *);
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

// src: PC_PDB_2019 0x141b1ee20
void AbstractHeap::BaseFree(void * apPointer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apPointer;
    struct { uint8_t * v; } w_lpCriticalSection;

    if (a1 != (uint8_t *)0x0) {
        w_lpCriticalSection.v = (uint8_t *)(self + 8);
        EnterCriticalSection(w_lpCriticalSection.v);
        *(uint64_t *)(self + 0x78) = *(int64_t *)(self + 0x78) + (-0x20 - ((*(uint64_t *)((int64_t)a1 + -0x20) & 0x1fffffffffffffff) + 0xf & 0xfffffffffffffff0));
        ((AbstractHeap *)(self))->AddBlockToFreeList((HeapBlock *)((uint8_t *)((int64_t)a1 + -0x20)));
        ((AbstractHeap *)(self))->TryAndDefragment((HeapBlock *)((uint8_t *)((int64_t)a1 + -0x20)));
        if (w_lpCriticalSection.v != (uint8_t *)0x0) {
            LeaveCriticalSection(w_lpCriticalSection.v);
        }
    }
    return;
}
}   // namespace f4m_141b1ee20

// @f4 0x141b1eeb0
namespace f4m_141b1eeb0 {
class AbstractHeap;

int FUN_141b1eeb0(const AbstractHeap*)
{
    return 0;
}
}   // namespace f4m_141b1eeb0

// @f4 0x141b1eec0
namespace f4m_141b1eec0 {
class AbstractHeap;

int FUN_141b1eec0(const AbstractHeap*)
{
    return 0;
}
}   // namespace f4m_141b1eec0

// @f4 0x141b1eed0
namespace f4m_141b1eed0 {
class AbstractHeap;

void FUN_141b1eed0(AbstractHeap*)
{
}
}   // namespace f4m_141b1eed0

// @f4 0x141b1eee0
namespace f4m_141b1eee0 {
class MemoryHeap;

void FUN_141b1eee0(MemoryHeap*)
{
}
}   // namespace f4m_141b1eee0

// @f4 0x141b1eef0
namespace f4m_141b1eef0 {
struct HeapBlock
{
    uint64_t uiMemSize;
    HeapBlock* pPrevious;
    uint64_t FreeOrUsed;
    HeapBlock* pNextFree;
};

class AbstractHeap
{
public:
    void MergeFreeBlocks(HeapBlock* apFree1, HeapBlock* apFree2);

private:
    char pad00[0x88];
    int iNumFreeBlocks;
    char pad8C[0xC];
    HeapBlock* pBlockTail;
    char padA0[0x580];

    void RemoveBlockFromFreeList(HeapBlock* block);
    void AddBlockToFreeList(HeapBlock* block);
};

extern "C" void FUN_141b1f270(AbstractHeap* heap, HeapBlock* block);
extern "C" void FUN_141b1f330(AbstractHeap* heap, HeapBlock* block);

// src: PC_PDB_2019 0x141b1eef0
void AbstractHeap::MergeFreeBlocks(HeapBlock* apFree1, HeapBlock* apFree2)
{
    FUN_141b1f330(this, apFree1);
    FUN_141b1f330(this, apFree2);

    uint64_t flag = apFree2->uiMemSize & 0x2000000000000000ull;
    apFree1->uiMemSize |= flag;

    uint64_t mask = 0x1fffffffffffffffull;
    uint64_t size = apFree2->uiMemSize & mask;
    uint64_t sizeFlags = apFree1->uiMemSize & mask;
    uint64_t highFlags = apFree1->uiMemSize & 0xe000000000000000ull;

    size = (size + 0xF) & 0xfffffffffffffff0ull;
    sizeFlags = sizeFlags + 0x20 + size;
    apFree1->uiMemSize = sizeFlags | highFlags;

    if (apFree2 == pBlockTail)
        pBlockTail = apFree1;
    else
        *(HeapBlock**)((uint8_t*)apFree2 + (apFree2->uiMemSize & mask) + 0x28) = apFree1;

    --iNumFreeBlocks;
    FUN_141b1f270(this, apFree1);
}
}   // namespace f4m_141b1eef0

// @f4 0x141b1efb0
namespace f4m_141b1efb0 {
__int64 FUN_141b1eef0(__int64, __int64, __int64);
void FUN_141b1f110(__int64);
void FUN_141b1f270(__int64, __int64);
void FUN_141b1f330(__int64, __int64);

void FUN_141b1efb0(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value;
    __int64 value2;
    __int64 ptr3;
    __int64 value3;
    ptr = obj2;
    if (obj2 != 0) {
        ptr2 = *(__int64*)((char*)obj2 + 8);
        if (ptr2 != 0) {
            again:
            value = (unsigned __int64)*(__int64*)ptr2 >> 62;
            if (((unsigned char)value & 1) != 0) {
                value = FUN_141b1eef0(obj, ptr2, ptr);
                ptr = ptr2;
                ptr2 = *(__int64*)((char*)ptr2 + 8);
                if (ptr2 != 0) goto again;
            }
        }
        if (ptr != *(__int64*)((char*)obj + 0x98)) {
            value2 = -2305843009213693952;
            again2:
            ptr3 = (*(__int64*)ptr & 2305843009213693951) + 32 + ptr;
            if (((unsigned char)(__int64)((unsigned __int64)*(__int64*)ptr3 >> 62) & 1) != 0) {
                FUN_141b1f330(obj, ptr);
                FUN_141b1f330(obj, ptr3);
                *(__int64*)ptr |= *(__int64*)ptr3 & 2305843009213693952;
                value3 = *(__int64*)ptr;
                *(__int64*)ptr = ((((*(__int64*)ptr3 & 2305843009213693951) + 15) & -16) + 32 + (value3 & 2305843009213693951)) | (value3 & value2);
                if (ptr3 == *(__int64*)((char*)obj + 0x98)) {
                    *(__int64*)((char*)obj + 0x98) = ptr;
                } else {
                    *(__int64*)((char*)(*(__int64*)ptr3 & 2305843009213693951) + ptr3 + 40) = ptr;
                }
                *(int*)((char*)obj + 0x88) -= 1;
                FUN_141b1f270(obj, ptr);
                if (ptr != *(__int64*)((char*)obj + 0x98)) goto again2;
            }
        }
    }
    FUN_141b1f110(obj);
}
}   // namespace f4m_141b1efb0
