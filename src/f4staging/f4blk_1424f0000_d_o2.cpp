// src/f4staging/f4blk_1424f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x1424fd0c0
namespace f4m_1424fd0c0 {
// FUN_1424fd0c0: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through FUN_1424fcfd0. The pool and its pages
// are private stand-ins in own words (the page layout as FUN_14077f800 copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct Pool
{
    void FUN_1424fd0c0(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* FUN_141b13790(Pool* pool, uint32_t size);   // allocates a page
void FUN_1424fcfd0(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::FUN_1424fd0c0(void* first, void* second, void* third, bool flag)
{
    if (!current)
    {
        Page* page = freePages;
        if (page)
        {
            freePages = page->next;
        }
        else
        {
            page = FUN_141b13790(this, sizeof(Page));
            capacity += 84;
        }
        page->count = 0;
        current = page;
        page->next = 0;
    }
    FUN_1424fcfd0(this, &current, first, second, third, flag);
}
}   // namespace f4m_1424fd0c0

// @f4 0x1424fd210
namespace f4m_1424fd210 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode_1424fd210
{
    BTreeEntry Entries[84];
    BTreeNode_1424fd210* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x1424fd210
bool BTreeNode_1424fd210::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode_1424fd210* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **out = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace f4m_1424fd210

// @f4 0x1424fd2b0
namespace f4m_1424fd2b0 {
// FUN_1424fd2b0: 195 bytes.
// Stand-in for the object waited on; field names record the offsets used here.
struct WaitContext
{
    __int64 field000;               // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    void*   pending;                // +0x110
    __int64 active;                 // +0x118
    __int64 field120;               // +0x120
    __int64 startTime;              // +0x128
    __int64 timeout;                // +0x130
    __int64 field138;               // +0x138
    __int64 field140;               // +0x140
    __int64 field148;               // +0x148
    __int64 field150;               // +0x150
    __int64 field158;               // +0x158
    __int64 field160;               // +0x160
    __int64 field168;               // +0x168
    __int64 field170;               // +0x170
    __int64 field178;               // +0x178
    __int64 field180;               // +0x180
    __int64 field188;               // +0x188
    __int64 field190;               // +0x190
    __int64 field198;               // +0x198
    __int64 field1a0;               // +0x1a0
    __int64 field1a8;               // +0x1a8
    __int64 field1b0;               // +0x1b0
    __int64 field1b8;               // +0x1b8
    __int64 field1c0;               // +0x1c0
    __int64 field1c8;               // +0x1c8
    __int64 field1d0;               // +0x1d0
    __int64 field1d8;               // +0x1d8
    __int64 field1e0;               // +0x1e0
    __int64 field1e8;               // +0x1e8
    __int64 field1f0;               // +0x1f0
    unsigned char state;            // +0x1f8
};

unsigned char FUN_1424a4370(WaitContext* self);
void FUN_1424fe0d0(WaitContext* self);
__int64 FUN_141b158f0();
bool FUN_1424fe150(WaitContext* self);
void FUN_1424fca10(WaitContext* self, void* item, void* a2, void* a3);

bool FUN_1424fd2b0(WaitContext* self, void* a2, void* a3, bool a4)
{
    bool flag = a4;
    void* item = nullptr;
    self->state = FUN_1424a4370(self);
    FUN_1424fe0d0(self);
    for (;;)
    {
        if (self->active == 0)
            break;
        if (self->timeout != 0 && FUN_141b158f0() - self->startTime > self->timeout)
            break;
        if (!FUN_1424fe150(self))
            continue;
        item = self->pending;
        if (!item)
            break;
        flag = true;
        goto common;
    }
    if (flag)
    {
        item = self->pending;
        flag = false;
common:
        if (item != nullptr && self->active == 0)
            FUN_1424fca10(self, item, a2, a3);
        return flag;
    }
    return false;
}
}   // namespace f4m_1424fd2b0

// @f4 0x1424fd390
namespace f4m_1424fd390 {
struct RequestQueue;
struct RequestKey;
struct RequestData;
struct CompletionContext;

bool FUN_1424fd0c0(RequestQueue* queue, const RequestKey* key, const RequestData* data,
                   CompletionContext* completion, bool allowRetry);

bool FUN_1424fd390(RequestQueue* queue, const RequestKey* key, const RequestData* data,
                   CompletionContext* completion)
{
    return FUN_1424fd0c0(queue, key, data, completion, false);
}
}   // namespace f4m_1424fd390

// @f4 0x1424fd420
namespace f4m_1424fd420 {
extern "C" {
    void FUN_142936d38(void* dest, void* src, size_t count);
}









void* FUN_1424fd420(void* self) {
    struct Target {
        float first_float;
        uint64_t unk_field_1;
        uint64_t unk_field_2;
        uint64_t unk_field_3;
        uint64_t unk_field_4;
        uint64_t unk_field_5;
        uint64_t unk_field_6;
        uint64_t unk_field_7;
        uint64_t unk_field_8;
        uint64_t unk_field_9;
        uint64_t unk_field_10;
        uint64_t unk_field_11;
        uint64_t unk_field_12;
        uint64_t unk_field_13;
        uint64_t unk_field_14;
        uint64_t unk_field_15;
        uint64_t unk_field_16;
        uint64_t unk_field_17;
        uint64_t unk_field_18;
        uint64_t unk_field_19;
        uint64_t unk_field_20;
    };

    Target* target = (Target*)self;
    target->first_float = -1.0f;
    
    FUN_142936d38((uint8_t*)self + 8, nullptr, 0xa0);

    return self;
}
}   // namespace f4m_1424fd420

// @f4 0x1424fd530
namespace f4m_1424fd530 {
extern "C" {
    void FUN_141b10d00(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* FUN_1424fd530(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0xb8);
    return self;
}
}   // namespace f4m_1424fd530

// @f4 0x1424fd560
namespace f4m_1424fd560 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_1424fd560
{
    void* entries[168];
    PoolBlock_1424fd560* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_1424fd560* FUN_141b13790(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_1424fd560* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_1424fd560* block = FUN_141b13790(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_1424fd560
{
    void* header;
    BlockPool pool;
};

PoolOwner_1424fd560* FUN_1424fd560(PoolOwner_1424fd560* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_1424fd560

// @f4 0x1424fd5c0
namespace f4m_1424fd5c0 {
// The allocation helper reserves a block of the given byte size for an owner.
void* FUN_141b13790(void* owner, uint32_t size);

// Layout of the object being constructed.
struct ConstructedObject {
    int status;
    int kind;
    void* block;
    void* extension;
};

// The block returned by the allocation helper.
struct AllocatedBlock {
    uint8_t reservedBeforeLink[0x540];
    void* link;
    uint8_t reservedBeforeCount[0x7e8 - 0x540 - sizeof(void*)];
    int count;
};

// FUN_1424fd5c0: constructs an object and allocates its 0x800-byte block.
ConstructedObject* FUN_1424fd5c0(ConstructedObject* self)  // src: FUN_ placeholder (unknown real name)
{
    self->status = 0;
    self->block = nullptr;
    self->extension = nullptr;
    self->kind = 0x54;

    AllocatedBlock* block = static_cast<AllocatedBlock*>(FUN_141b13790(self, 0x800));
    block->count = 0;
    block->link = nullptr;

    self->block = block;
    return self;
}
}   // namespace f4m_1424fd5c0

// @f4 0x1424fd610
namespace f4m_1424fd610 {
struct BlockAllocator
{
    uint32_t flags;
    uint32_t heapTag;
};

struct WorkBlock
{
    uint8_t primaryStorage[0x540];
    void* pendingWork;
    uint8_t secondaryStorage[0x2a0];
    uint32_t pendingCount;
    uint8_t trailingStorage[0x14];

    WorkBlock() throw()
    {
        pendingCount = 0;
        pendingWork = 0;
    }
};

void* FUN_141b13790(BlockAllocator* allocator, uint32_t size);

struct WorkBuffer
{
    void* owner;
    struct Storage
    {
        BlockAllocator allocator;
        WorkBlock* block;
        void* overflow;

        Storage()
        {
            allocator.heapTag = 0x54;
            allocator.flags = 0;
            block = 0;
            overflow = 0;
            WorkBlock* memory = static_cast<WorkBlock*>(FUN_141b13790(&allocator, sizeof(WorkBlock)));
            memory->WorkBlock::WorkBlock();
            block = memory;
        }
    } storage;

    WorkBuffer* FUN_1424fd610();
};

WorkBuffer* WorkBuffer::FUN_1424fd610()
{
    storage.Storage::Storage();
    return this;
}
}   // namespace f4m_1424fd610

// @f4 0x1424fd690
namespace f4m_1424fd690 {
void FUN_141b10d00(BSTArrayBase* base); // constructor

struct Object_1424fd690
{
    Object_1424fd690* FUN_1424fd690();

    uint32_t     flags; // 0x00
    uint8_t      unk04[0xB4];
    BSTArrayBase base;  // 0xB8
};

// Constructor: sets the top flag bit and builds the array base.
Object_1424fd690* Object_1424fd690::FUN_1424fd690()
{
    flags = 0x80000000;
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_1424fd690

// @f4 0x1424fd7d0
namespace f4m_1424fd7d0 {
extern "C" void FUN_141b11be0(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_1424fd890(void* self);
extern "C" void FUN_1424fd950(void* self);
extern "C" void* DAT_14302fcb8;

struct Cls_1424fd7d0 {
    void* vtable;
    uint8_t unk08[0x130];
    uint32_t unk138;
    uint32_t unk13c;
    void* unk140;
    uint8_t unk148[0xb0];
    uint32_t unk1f8;
};

extern "C" void FUN_1424fd7d0(Cls_1424fd7d0* self)
{
    self->vtable = &DAT_14302fcb8;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x138;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        FUN_141b11be0(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0xb8) = 0;
    }
    FUN_141b10fc0(rbx + 0xb8);
    FUN_1424fd890(reinterpret_cast<uint8_t*>(self) + 0x50);
    FUN_1424fd950(reinterpret_cast<uint8_t*>(self) + 0x10);
}
}   // namespace f4m_1424fd7d0

// @f4 0x1424fd840
namespace f4m_1424fd840 {
// FUN_1424fd840: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424fd840 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1424fd840 {
    void FUN_1424fd840();

    SmallArrayAllocator_1424fd840 allocator;  // 00
    BSTArrayBase              base;       // B8
};

void SmallArray_1424fd840::FUN_1424fd840()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1424fd840

// @f4 0x1424fd890
namespace f4m_1424fd890 {
struct Tag_1424fd890
{
};

struct Pool_1424fd890;

struct Block_1424fd890
{
    char pad[0x540];
    void* items[0x54];      // 0x540
    char pad2[0x7e8 - 0x540 - 0x54 * 8];
    uint32_t count;         // 0x7e8
};

struct Item_1424fd890;

struct Pool_1424fd890
{
    uint32_t state;         // 0x00
    int32_t total;          // 0x04
    Block_1424fd890* current;   // 0x08
    Block_1424fd890* freeList;  // 0x10

    void FUN_1411e8a90(void** item, Tag_1424fd890* tag, bool flag);
    void FUN_141b137e0(Block_1424fd890* block);
    void FUN_1424fd890();
};


void Pool_1424fd890::FUN_1424fd890()
{
    Block_1424fd890*& cur = current;
    Block_1424fd890* block = cur;
    if (block)
    {
        Tag_1424fd890 tag;
        uint32_t n = block->count;
        if (n != 0)
        {
            void** item = block->items;
            do
            {
                FUN_1411e8a90(item, &tag, true);
                ++item;
                --n;
            } while (n != 0);
            FUN_1411e8a90(item, &tag, true);
        }
        FUN_141b137e0(block);
        total -= 0x54;
    }
    cur = 0;
    Block_1424fd890* node = freeList;
    while (node)
    {
        Block_1424fd890* b = node;
        node = *(Block_1424fd890**)&node->items[0];
        FUN_141b137e0(b);
    }
    state = 0;
}
}   // namespace f4m_1424fd890

// @f4 0x1424fd950
namespace f4m_1424fd950 {
struct RefObj_1424fd950 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_1424fd950 {
    uint64_t leadData[2];
    RefObj_1424fd950* ptr;
    uint64_t tailData[4];
    ~QueueElem_1424fd950() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1424fd950 {
    QueueElem_1424fd950 items[512];
    QueuePage_1424fd950* next;
};

struct PagedQueue_1424fd950 {
    QueuePage_1424fd950* headPage;
    QueuePage_1424fd950** tailNextPtr;
    QueuePage_1424fd950* tailPage;
    QueuePage_1424fd950* freePages;
    QueueElem_1424fd950* writePtr;
    QueueElem_1424fd950* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1424fd950* queue, QueuePage_1424fd950* page);

inline void PagedQueue_1424fd950::ReleaseHeadPage(bool freeMem) {
    QueuePage_1424fd950* next = headPage->next;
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_1424fd950(PagedQueue_1424fd950* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1424fd950();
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
        QueuePage_1424fd950* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_1424fd950

// @f4 0x1424fda70
namespace f4m_1424fda70 {
// FUN_1424fda70: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424fda70 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1424fda70 {
    void FUN_1424fda70();

    SmallArrayAllocator_1424fda70 allocator;  // 00
    BSTArrayBase              base;       // B8
};

void SmallArray_1424fda70::FUN_1424fda70()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1424fda70

// @f4 0x1424fdb50
namespace f4m_1424fdb50 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14037c8b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14037c8b0 {
    uint8_t unk00[0x10];
    RefCounted_14037c8b0* ref;
};

extern "C" Cls_14037c8b0* FUN_1424fdb50(Cls_14037c8b0* self, uint32_t flags)
{
    RefCounted_14037c8b0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted_14037c8b0*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1424fdb50

// @f4 0x1424fdbc0
namespace f4m_1424fdbc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424fd7d0(void*, int);

void* FUN_1424fdbc0(void* apArg1, int apArg2)
{
    FUN_1424fd7d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424fdbc0

// @f4 0x1424fdc20
namespace f4m_1424fdc20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424fd7d0(void* object);

// src: RTTI (BSNavmeshInfoSearch, vtable slot 0 is its scalar deleting destructor)
class BSNavmeshInfoSearch
{
public:
	virtual ~BSNavmeshInfoSearch() { FUN_1424fd7d0(this); }

	void* FUN_1424fdc20(unsigned int flags);
};

void* BSNavmeshInfoSearch::FUN_1424fdc20(unsigned int flags)
{
	this->BSNavmeshInfoSearch::~BSNavmeshInfoSearch();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424fdc20

// @f4 0x1424fdc80
namespace f4m_1424fdc80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424fd7d0(void* object);

// src: RTTI (BSNavmeshInfoSearch, vtable slot 0 is its scalar deleting destructor)
class BSNavmeshInfoSearch
{
public:
	virtual ~BSNavmeshInfoSearch() { FUN_1424fd7d0(this); }

	void* FUN_1424fdc80(unsigned int flags);
};

void* BSNavmeshInfoSearch::FUN_1424fdc80(unsigned int flags)
{
	this->BSNavmeshInfoSearch::~BSNavmeshInfoSearch();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424fdc80

// @f4 0x1424fdce0
namespace f4m_1424fdce0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<176> SmallPointerStorage_1424fdce0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_1424fdce0> SmallPointerAllocator_1424fdce0;

// An array of up to 22 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_1424fdce0 : public SmallPointerStorage_1424fdce0
{
public:
    BSTArrayBase base;  // 0xb8
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1424fdce0(SmallPointerArray_1424fdce0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_1424fdce0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1424fdce0

// @f4 0x1424fdd60
namespace f4m_1424fdd60 {
struct SortedNode
{
	float        start;     // 00
	float        length;    // 04
	uint8_t      unk08[0x20];
	SortedNode** prevSlot;  // 28
	SortedNode*  next;      // 30
};

class BucketedList
{
public:
	void FUN_1424fdd60(SortedNode* a_node);

	float       maxKey;       // 00
	uint32_t    pad04;        // 04
	SortedNode* buckets[20];  // 08
};

void BucketedList::FUN_1424fdd60(SortedNode* a_node)
{
	float key = a_node->length + a_node->start;
	uint32_t index;
	if (key >= maxKey) {
		index = 19;
	} else {
		index = static_cast<uint32_t>(key * 19.0f / maxKey);
	}
	SortedNode** slot = &buckets[index];
	while (*slot && !((*slot)->length + (*slot)->start >= key))
		slot = &(*slot)->next;
	if (*slot)
		(*slot)->prevSlot = &a_node->next;
	SortedNode* first = *slot;
	a_node->prevSlot = slot;
	a_node->next = first;
	*slot = a_node;
}
}   // namespace f4m_1424fdd60

// @f4 0x1424fdde0
namespace f4m_1424fdde0 {
class BSNavmeshInfo;
class BSPathingDoor;
template <class T, class P> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;

enum CREATE_ASTARNODE_RESULT
{
    CREATE_ASTARNODE_CREATED = 0,
    CREATE_ASTARNODE_EXISTING = 1,
    CREATE_ASTARNODE_FAILED = 2
};

template <class L, class E>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
};

template <class L, class E>
struct CopyConstructNodeHelper
{
    void* pHeap;
    const L* pData;
};

template <class L, class E>
class AStarQueue
{
public:
    void AddNode(AStarNode<L, E>* apNode);
};

template <class L, class E, int N>
class AStarSearch
{
public:
    AStarNode<L, E>* AddNode(unsigned __int64 aiKey, const L& aNodeData, float afCost, float afHeuristic);

    char pad[0x10];
    char NodeHeap[0x40];
    char AStarNodeMap[0x18];
    AStarQueue<L, E> SearchQueue;

private:
    template <class H>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const H& aHelper, AStarNode<L, E>*& aNode);

};

typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> DoorPtr;

// src: PC_PDB_2019 0x1424fdde0
template <>
AStarNode<const BSNavmeshInfo*, DoorPtr>* AStarSearch<const BSNavmeshInfo*, DoorPtr, 22>::AddNode(
    unsigned __int64 aiKey, const BSNavmeshInfo* const& aNodeData, float afCost, float afHeuristic)
{
    AStarNode<const BSNavmeshInfo*, DoorPtr>* pastarNode = 0;
    CopyConstructNodeHelper<const BSNavmeshInfo*, DoorPtr> helper = { NodeHeap, &aNodeData };
    switch (GetOrCreateAStarNode(aiKey, afCost, helper, pastarNode))
    {
    case CREATE_ASTARNODE_CREATED:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case CREATE_ASTARNODE_EXISTING:
        break;
    case CREATE_ASTARNODE_FAILED:
        return 0;
    default:
        return 0;
    }
    return pastarNode;
}
}   // namespace f4m_1424fdde0

// @f4 0x1424fde60
namespace f4m_1424fde60 {
void FUN_1424fde80(void* object, void* first, void* second, float start, float value);

// Calls FUN_1424fde80 with a start of 0 and the value it is given, the other arguments unchanged.
void FUN_1424fde60(void* object, void* first, void* second, float value)
{
    FUN_1424fde80(object, first, second, 0.0f, value);
}
}   // namespace f4m_1424fde60

// @f4 0x1424fde80
namespace f4m_1424fde80 {
// addr: 0x14077ee30
// src: PC_PDB_2019 0x14077ee30
// src: reasoned layout
// AStarSearch<ParentSpaceNode,TeleportLink,1>::AddStartNode

struct AStarNode_14077ee30 {
    float fCost;
    float fHeuristic;
};

struct CopyConstructNodeHelper_14077ee30 {
    void* pHeap;
    const void* pNodeData;
};

struct AStarSearch_14077ee30 {
    char pad0[0x10];
    char kNodeHeap[0x58];
    char kQueue[0xb8];
    AStarNode_14077ee30* pStartNode;
};

enum CREATE_ASTARNODE_RESULT_14077ee30 { CAR_CREATED = 0, CAR_EXISTING = 1, CAR_FAILED = 2 };

extern "C" CREATE_ASTARNODE_RESULT_14077ee30 FUN_1424fc820(AStarSearch_14077ee30*, unsigned long long, float, const CopyConstructNodeHelper_14077ee30&, AStarNode_14077ee30*&);
extern "C" void FUN_1424fdd60(void*, AStarNode_14077ee30*);

AStarNode_14077ee30* FUN_1424fde80(AStarSearch_14077ee30* self, unsigned long long aiKey, const void* aNodeData, float afCost, float afHeuristic)
{
    AStarNode_14077ee30* pNode = 0;
    CopyConstructNodeHelper_14077ee30 kHelper;
    kHelper.pHeap = self->kNodeHeap;
    kHelper.pNodeData = aNodeData;
    AStarNode_14077ee30* pResult;
    switch (FUN_1424fc820(self, aiKey, afCost, kHelper, pNode)) {
    case CAR_CREATED:
        pNode->fHeuristic = afHeuristic;
        FUN_1424fdd60(self->kQueue, pNode);
        pResult = pNode;
        break;
    case CAR_EXISTING:
        pResult = pNode;
        break;
    case CAR_FAILED:
        pResult = 0;
        break;
    default:
        pResult = 0;
        break;
    }
    if (!self->pStartNode) {
        self->pStartNode = pResult;
    }
    return pResult;
}
}   // namespace f4m_1424fde80

// @f4 0x1424fdf10
namespace f4m_1424fdf10 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0xb0>, public BSTArrayBase {
public:
    uint32_t FUN_1424fdf10();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1424fdf10()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0xb0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1424fdf10

// @f4 0x1424fdf50
namespace f4m_1424fdf50 {
struct EntryExtension;

struct EntryAttributes
{
    uint32_t words[4];
};

struct EntryTable
{
    EntryAttributes attributes[84];
    EntryExtension* extensions[85];
};

struct EntryView
{
    EntryAttributes attributes;
    EntryExtension* extension;
};

void FUN_1424fdf50(EntryView* output, const EntryTable* table, uint32_t index)
{
    memcpy_s(&output->attributes, sizeof(EntryAttributes), &table->attributes[index], sizeof(EntryAttributes));
    output->extension = table->extensions[index + 1];
}
}   // namespace f4m_1424fdf50

// @f4 0x1424fdfa0
namespace f4m_1424fdfa0 {
void* FUN_1424fea80(void* pool);

struct Block_1424fdfa0 {
    void* first;
    void* unused8;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    void* sixth;

    Block_1424fdfa0() : first(0), second(0), third(0), fourth(0), fifth(0), sixth(0)
    {
    }
    static void* operator new(size_t, void* pool) throw()
    {
        return FUN_1424fea80(pool);
    }
    static void operator delete(void*, void*)
    {
    }
};

// Takes a block from the pool (FUN_1424fea80) and clears its fields (all but the one at +0x8); returns the block or null.
Block_1424fdfa0* FUN_1424fdfa0(void* pool)
{
    return new (pool) Block_1424fdfa0;
}
}   // namespace f4m_1424fdfa0

// @f4 0x1424fdfe0
namespace f4m_1424fdfe0 {
struct BSTObjectArenaHeapAlloc {};

class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pObject(0) {}
    T* pObject;
};

template <class N, class E>
class AStarNode
{
public:
    explicit AStarNode(const N& n) throw()
        : fCost(0), fHeuristic(0), NodeData(n), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
    static void* operator new(size_t, void* p) throw() { return p; }

    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    template <class U>
    T* Allocate(const U& arU0) throw();

private:
    template <class N2, class E2, int S2> friend class AStarNodeHeap;
    void* Reserve() throw();
};

typedef AStarNode<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > Node_1424fdfe0;

template <class N, class E, int S>
class AStarNodeHeap
{
public:
    typedef AStarNode<N, E> Node;
    Node* AllocateNode(const N& arNodeData) throw();

    BSTObjectArena<Node, BSTObjectArenaHeapAlloc, S> arena;
};

// src: PC_PDB_2019 0x1424fdfe0
template <>
Node_1424fdfe0* AStarNodeHeap<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, 512>::AllocateNode(const BSNavmeshInfo* const& arNodeData) throw()
{
    void* memory = arena.Reserve();
    return memory ? new (memory) Node_1424fdfe0(arNodeData) : 0;
}
}   // namespace f4m_1424fdfe0
