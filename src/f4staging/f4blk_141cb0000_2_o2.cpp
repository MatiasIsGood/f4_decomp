// src/f4staging/f4blk_141cb0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <atomic>
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141cb2090
namespace f4m_141cb2090 {
void FUN_141cb20d0(void* apThis);

void* FUN_141cb2090(void* apThis)
{
	FUN_141cb20d0(apThis);
	return apThis;
}
}   // namespace f4m_141cb2090

// @f4 0x141cb20b0
namespace f4m_141cb20b0 {
void FUN_141cb22e0(void* apThis);

void* FUN_141cb20b0(void* apThis)
{
	FUN_141cb22e0(apThis);
	return apThis;
}
}   // namespace f4m_141cb20b0

// @f4 0x141cb20d0
namespace f4m_141cb20d0 {
namespace TextureStreaming {

struct TextureEntry {
    void* texture;
    TextureEntry() : texture(0) {}
};

struct PointerQueue {
    TextureEntry* entries[64];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;

    PointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_141cb3ed0(PointerQueue*, TextureEntry*);

struct TextureEntryQueue {
    TextureEntry storage[32];
    PointerQueue queued;
    PointerQueue free;

    TextureEntryQueue();
};

// src: INFERRED fixed storage and paired producer-consumer queues
TextureEntryQueue::TextureEntryQueue() {
    for (unsigned i = 0; i < 32; ++i)
        FUN_141cb3ed0(&free, &storage[i]);
}

}
}   // namespace f4m_141cb20d0

// @f4 0x141cb22e0
namespace f4m_141cb22e0 {
namespace BSTextureStreamer {
struct TextureHeaderDesc {
    uint64_t uiHeaderWords[16];
};
struct TextureRequest {
    TextureRequest(uint32_t auiDefault = 0);

    TextureHeaderDesc Desc;
    uint32_t uiUncompressedSizesA[4];
    uint64_t uiParentAndBlack;
    TextureRequest* pLeft;
    TextureRequest* pRight;
    TextureRequest** ppRoot;
    TextureRequest* pNext;
    TextureRequest* pAuxBatchLink;
    void* Handle;
    void* spTexture;
    void* Name;
    volatile uint32_t* puiUserTag;
    void* pInputBuffer;
    uint32_t uiMinLODOrSlice;
    uint32_t uiPriority;
    uint32_t uiReqID;
    uint32_t uiTotalLoadSize;
    volatile uint32_t uiIoTag;
    uint32_t uiIoTagValue;
    uint16_t usFirstDesiredChunk;
    uint16_t usLastDesiredChunk;
    int32_t eType;
    bool bForceSRGB;
    bool bAllowDegrade;
    bool bEscalated;
    bool bQueueAllocated;
    bool bNeedTagSignal;
    bool bDegradeInProgress;
};
}  // namespace BSTextureStreamer
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141cb22e0
template <>
ObjQueueBase<
    PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>,
    BSTextureStreamer::TextureRequest,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_141cb22e0

// @f4 0x141cb24b0
namespace f4m_141cb24b0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* FUN_141cb24b0();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141cb24b0()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace f4m_141cb24b0

// @f4 0x141cb24f0
namespace f4m_141cb24f0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* FUN_141cb24f0();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141cb24f0()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace f4m_141cb24f0

// @f4 0x141cb2580
namespace f4m_141cb2580 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Pair10 {
    uint64_t a;
    uint64_t b;
    Pair10() : a(0), b(0) {}
};

struct Cursor16_141cb2580 {
    Pair10 slots[16];
    uint64_t vals[8];
    uint32_t depth140;
    Cursor16_141cb2580();
};

// src: PC_PDB_2019 0x141cb2580
Cursor16_141cb2580::Cursor16_141cb2580() : depth140(0) {
    memset(vals, 0, sizeof(vals));
}
}   // namespace f4m_141cb2580

// @f4 0x141cb25f0
namespace f4m_141cb25f0 {
extern "C" void FUN_141cb2580(void* self);
extern "C" void FUN_141b41ca0(void* self);

struct Cls_141cb25f0 {
    uint8_t unk000[0x148];
    uint64_t unk148;
    uint64_t unk150;
    uint16_t unk158;
    uint8_t unk15a[6];
    uint64_t unk160;
    uint64_t unk168;
    uint32_t unk170;
    uint32_t unk174;
    uint64_t unk178;
    uint64_t unk180;
    uint32_t unk188;
    uint32_t unk18c;
    uint64_t unk190;
    uint64_t unk198;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint32_t unk1b8;
    uint32_t unk1bc;
    uint8_t unk1c0[8];
};

extern "C" Cls_141cb25f0* FUN_141cb25f0(Cls_141cb25f0* self)
{
    FUN_141cb2580(self);
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x1c0;
    self->unk148 = 0;
    self->unk150 = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk160 = 0;
    self->unk168 = 0;
    self->unk170 = 0;
    self->unk178 = 0;
    self->unk180 = 0;
    self->unk188 = 0;
    self->unk190 = 0;
    self->unk198 = 0;
    self->unk1a0 = 0;
    self->unk1a8 = 0;
    self->unk1b0 = 0;
    self->unk1b8 = 0;
    FUN_141b41ca0(rcx);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(self) + 0x156) = 0x18;
    return self;
}
}   // namespace f4m_141cb25f0

// @f4 0x141cb26c0
namespace f4m_141cb26c0 {
namespace BSTextureStreamer
{
class LocalHeap
{
public:
    struct FreeBlock
    {
        uint64_t Size;
        FreeBlock* pNext;
    };

    LocalHeap();

private:
    char* pMemoryBase;
    FreeBlock* pFreeList;
    unsigned int uiFreeBlocks;
    unsigned int uiAllocatedBlocks;

    void InsertFreeBlock(FreeBlock* block);
};
}

void FUN_141cb7930(BSTextureStreamer::LocalHeap* heap, BSTextureStreamer::LocalHeap::FreeBlock* block);

namespace BSTextureStreamer
{
// src: PC_PDB_2019 0x141cb26c0
LocalHeap::LocalHeap()
{
    char* base = (char*)VirtualAlloc(0, 0x2000000, MEM_RESERVE, PAGE_READWRITE);
    uint64_t zero = 0;
    pMemoryBase = base;
    pFreeList = 0;
    uiFreeBlocks = 0;
    uiAllocatedBlocks = 0;
    if (VirtualAlloc(base, 0x2000000, MEM_COMMIT, PAGE_READWRITE) != 0)
    {
        FreeBlock* block = (FreeBlock*)pMemoryBase;
        block->Size = 0x1fffff0;
        block->pNext = 0;
        InsertFreeBlock(block);
    }
}
}
}   // namespace f4m_141cb26c0

// @f4 0x141cb2a60
namespace f4m_141cb2a60 {
void FUN_141b59d90(void*, void*, int);

void* FUN_141cb2a60(void* apArg1, void* apArg2)
{
    FUN_141b59d90(apArg1, apArg2, 0x1000);
    return apArg1;
}
}   // namespace f4m_141cb2a60

// @f4 0x141cb2a90
namespace f4m_141cb2a90 {
struct Arg1;
struct Object;

struct Memberc58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc58];
	Memberc58_Arg1 kc58;
};

struct Object
{
	char pad00[0x1c8];
	void* p1c8;
	Arg1* p1d0;
};

void FUN_141cb25f0();
void FUN_141b10930(void*);

Object* FUN_141cb2a90(Object* apThis, Arg1* apArg1)
{
	FUN_141cb25f0();
	apThis->p1c8 = &apArg1->kc58;
	FUN_141b10930(&apArg1->kc58);
	apThis->p1d0 = apArg1;
	return apThis;
}
}   // namespace f4m_141cb2a90

// @f4 0x141cb2b80
namespace f4m_141cb2b80 {
// src: PC_PDB_2019 0x141cb2b80
class BSFixedString { public: BSFixedString(); const char* data; };
extern long DAT_145fff114;
namespace BSTextureStreamer {
struct Chunk {
    void* data;
    void* stream;
    unsigned size;
    Chunk() : data(0),stream(0),size(0) {}
};
struct NativeDesc {
    void* texture;
    unsigned format;
    unsigned short width, headerSize;
    void* stream;
    Chunk chunks[4];
    BSFixedString name;
    NativeDesc() : texture(0),format(0),width(0),headerSize(0),stream(0) { headerSize=24; }
};
template<class T> struct ResourceHandle { T* ptr; ResourceHandle() : ptr(0) {} };
template<class T> struct NiPointer { T* ptr; NiPointer() : ptr(0) {} };
class NiTexture;
struct TextureRequest {
    NativeDesc desc;
    unsigned uncompressedSizes[4];
    uintptr_t parentAndBlack;
    TextureRequest* left;
    TextureRequest* right;
    TextureRequest** root;
    TextureRequest* next;
    TextureRequest* auxBatchLink;
    ResourceHandle<NiTexture> handle;
    NiPointer<NiTexture> texture;
    BSFixedString name;
    volatile unsigned* userTag;
    void* inputBuffer;
    unsigned minLOD, priority, reqID, totalLoadSize;
    volatile unsigned ioTag;
    unsigned ioTagValue;
    unsigned short firstChunk, lastChunk;
    unsigned type;
    bool forceSRGB, allowDegrade, escalated, queueAllocated, needTagSignal, degradeInProgress;
    TextureRequest(bool abQueueAllocated);
};
TextureRequest::TextureRequest(bool abQueueAllocated)
    : parentAndBlack(0),left(0),right(0),root(0),next(0),auxBatchLink(0),handle(),texture(),
    inputBuffer(0),minLOD(0),priority(0),reqID(_InterlockedExchangeAdd(&DAT_145fff114,1)),
    totalLoadSize(0),ioTag(0),ioTagValue(0),forceSRGB(false),allowDegrade(true),escalated(false),
    queueAllocated(abQueueAllocated),needTagSignal(true),degradeInProgress(false) {}
}
}   // namespace f4m_141cb2b80

// @f4 0x141cb2c90
namespace f4m_141cb2c90 {
extern "C" void FUN_141cb26c0(void* self);
extern "C" void* DAT_142e2ef68;

struct TextureModifyBatch_141cb2c90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* vtable18;
    uint64_t unk20;
    void* ptr28;
    void* vtable30;
    uint64_t unk38;
    void* ptr40;
};

extern "C" TextureModifyBatch_141cb2c90* FUN_141cb2c90(TextureModifyBatch_141cb2c90* self)
{
    FUN_141cb26c0(self);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* p20 = base + 0x20;
    self->ptr28 = p20;
    *reinterpret_cast<void**>(p20) = nullptr;
    void* p38 = base + 0x38;
    self->vtable18 = &DAT_142e2ef68;
    *reinterpret_cast<void**>(p38) = nullptr;
    self->ptr40 = p38;
    self->vtable30 = &DAT_142e2ef68;
    return self;
}
}   // namespace f4m_141cb2c90

// @f4 0x141cb2cd0
namespace f4m_141cb2cd0 {
struct Arg1;
struct Object;

struct Memberc58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc58];
	Memberc58_Arg1 kc58;
};

struct Object
{
	char pad00[0x1c8];
	void* p1c8;
	Arg1* p1d0;
};

void FUN_141cb25f0();
void FUN_141b109b0(void*);

Object* FUN_141cb2cd0(Object* apThis, Arg1* apArg1)
{
	FUN_141cb25f0();
	apThis->p1c8 = &apArg1->kc58;
	FUN_141b109b0(&apArg1->kc58);
	apThis->p1d0 = apArg1;
	return apThis;
}
}   // namespace f4m_141cb2cd0

// @f4 0x141cb2d40
namespace f4m_141cb2d40 {
struct RefCountedNode_141cb2d40
{
    void* dispatch;                    
    uint32_t unk08;                    
    uint32_t refState;                 
};

struct ReferenceArrayOwner_141cb2d40
{
    BSTArrayHeapAllocator allocator;   
    uint32_t count;                    
};

void FUN_141b10fc0(void* obj);
void FUN_141b11250(void* obj);

void FUN_141cb2d40(ReferenceArrayOwner_141cb2d40* owner)
{
    RefCountedNode_141cb2d40** slot = (RefCountedNode_141cb2d40**)owner->allocator.data;
    if (slot != 0)
    {
        uint32_t n = owner->count;
        for (uint32_t i = 0; i < n; ++i)
        {
            RefCountedNode_141cb2d40* node = *slot;
            if (node != 0)
            {
                uint32_t observed = node->refState;
                uint32_t desired;
                uint32_t previous;
                do
                {
                    previous = observed;
                    desired = previous - 0x1000;
                    observed = _InterlockedCompareExchange((long*)&node->refState, desired, previous);
                } while (observed != previous);

                if ((desired & 0xfffff000) == 0)
                {
                    void** vtable = (void**)node->dispatch;
                    ((void (*)(RefCountedNode_141cb2d40*, int))vtable[0])(node, 1);
                }
            }
            ++slot;
        }
        owner->allocator.Deallocate();
        owner->count = 0;
    }
    FUN_141b10fc0(&owner->count);
    FUN_141b11250(owner);
}
}   // namespace f4m_141cb2d40

// @f4 0x141cb2dd0
namespace f4m_141cb2dd0 {
struct QueueElem_141cb2dd0;
extern void FUN_141cb3630(QueueElem_141cb2dd0* elem);
struct QueueElem_141cb2dd0 {
    uint64_t payload[34];
    ~QueueElem_141cb2dd0() {
        FUN_141cb3630(this);
    }
};

struct QueuePage_141cb2dd0 {
    QueueElem_141cb2dd0 items[512];
    QueuePage_141cb2dd0* next;
};

struct PagedQueue_141cb2dd0 {
    QueuePage_141cb2dd0* headPage;
    QueuePage_141cb2dd0** tailNextPtr;
    QueuePage_141cb2dd0* tailPage;
    QueuePage_141cb2dd0* freePages;
    QueueElem_141cb2dd0* writePtr;
    QueueElem_141cb2dd0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_141cb2dd0* queue, QueuePage_141cb2dd0* page);

inline void PagedQueue_141cb2dd0::ReleaseHeadPage(bool freeMem) {
    QueuePage_141cb2dd0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy object-destructed paged queue entries and release all pages)
void DestroyPagedQueue_141cb2dd0(PagedQueue_141cb2dd0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141cb2dd0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_141cb2dd0* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_141cb2dd0

// @f4 0x141cb2f20
namespace f4m_141cb2f20 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x10];
	Member20_Object k20;
};

void FUN_141cb2d40(void*);
void FUN_141b16b20(unsigned __int64);

void FUN_141cb2f20(Object* apThis)
{
	FUN_141cb2d40(&apThis->k20);
	FUN_141b16b20(apThis->u8);
}
}   // namespace f4m_141cb2f20

// @f4 0x141cb2f50
namespace f4m_141cb2f50 {
extern "C" void FUN_141cb3630(void* self);

extern "C" void FUN_141cb2f50(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x88000;
    int count = 0x7FF;
    do {
        p -= 0x110;
        FUN_141cb3630(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_141cb2f50

// @f4 0x141cb2f90
namespace f4m_141cb2f90 {
extern unsigned __int64 DAT_1458d0800;

extern bool FUN_141b6e100(void* entry);               // ReleaseEntryAction
extern void FUN_1400f06c0(void* bucket, void* entry); // EntryQueue::Push

struct QueueSlot {
    void* entry;
};

struct ObjQueueBase {
    QueueSlot queued[32];
};

struct ReleaseBucket {
    char data[24];
};

struct EntryDbSingleton {
    char pad[0x22700];
    ReleaseBucket buckets[64];
    volatile unsigned int uiStep;
};

// Destroys the escalation-request queue, returning pending entries to the
// texture database's release queue.
// Real name: BSTLocklessQueue::ObjQueueBase<...>::~ObjQueueBase  // src: PDB 1.10.155
void FUN_141cb2f90(ObjQueueBase* self)
{
    QueueSlot* cursor = self->queued + 32;
    for (int i = 31; i >= 0; --i) {
        QueueSlot* slot = --cursor;
        void* entry = slot->entry;
        if (entry != nullptr) {
            EntryDbSingleton* db = (EntryDbSingleton*)DAT_1458d0800;
            if (FUN_141b6e100(entry)) {
                unsigned int uiIndex = db->uiStep + 63;
                uiIndex &= 0x3F;
                ReleaseBucket* bucket = &db->buckets[uiIndex];
                FUN_1400f06c0(bucket, entry);
            }
        }
    }
}
}   // namespace f4m_141cb2f90
