// src/f4staging/f4blk_140780000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x140787050
namespace f4m_140787050 {
bool FUN_1424a4370();
int64_t FUN_141b158f0();

struct Unk140787050
{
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
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    void* unk110;
    int64_t unk118;
    int64_t unk120;
    int64_t unk128;
    int64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    bool unk160;
};

void FUN_1407881e0(Unk140787050* self);
bool FUN_140788260(Unk140787050* self);
void FUN_140786850(Unk140787050* self, void* item, void* arg1, void* arg2);

bool FUN_140787050(Unk140787050* self, void* arg1, void* arg2, bool force)
{
    self->unk160 = FUN_1424a4370();
    FUN_1407881e0(self);
    bool result;
    void* item;
    do {
        if (!self->unk118 || (self->unk130 && FUN_141b158f0() - self->unk128 > self->unk130))
            goto timeout;
    } while (!FUN_140788260(self));
    item = self->unk110;
    if (item) {
        result = true;
        goto process;
    }
timeout:
    if (force) {
        item = self->unk110;
        result = false;
    } else {
        return false;
    }
process:
    if (item && !self->unk118)
        FUN_140786850(self, item, arg1, arg2);
    return result;
}
}   // namespace f4m_140787050

// @f4 0x140787130
namespace f4m_140787130 {
struct Arg;
void FUN_140786e50(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_140787130(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_140786e50(a, b, c, d, false);
}
}   // namespace f4m_140787130

// @f4 0x1407871d0
namespace f4m_1407871d0 {
extern "C" {
    void FUN_142936d38(void* dest, void* src, size_t count);
}









void* FUN_1407871d0(void* self) {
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
}   // namespace f4m_1407871d0

// @f4 0x140787200
namespace f4m_140787200 {
struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };
struct BSFastNavmeshTriLocation;
struct BSFastNavmeshEdgeHandle;

class BSTObjectArenaHeapAlloc
{
public:
    void* Allocate(uint32_t size) const;
};

// AStarNodeHeap<..., 512>
struct NodeHeapType
{
    NodeHeapType() : pHead(0), pSelf(this), p2(0), p3(0), p4(0), p5(0), n(0) {}
    void* pHead;
    void* pSelf;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    uint32_t n;
    char pad[12];
};

struct ArenaBlock
{
    char pad[0x540];
    void* head;
    char pad2[0x7e8 - 0x548];
    uint32_t count;
};

// BSTBTree<unsigned __int64, AStarNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>
struct NodeMapType : public BSTObjectArenaHeapAlloc
{
    NodeMapType() : size(0), cap(0x54), pRoot(0), pFree(0)
    {
        ArenaBlock* block = (ArenaBlock*)Allocate(0x800);
        block->count = 0;
        block->head = 0;
        pRoot = block;
    }
    uint32_t size;
    uint32_t cap;
    void* pRoot;
    void* pFree;
};

struct SearchQueueType
{
    SearchQueueType() : best(-1.0f) { memset(data, 0, sizeof(data)); }
    float best;
    char pad[4];
    char data[0xa0];
};

class AStarSearchBase
{
public:
    AStarSearchBase() : state(0) {}
    uint32_t state;
};

struct SmallArrayType
{
    SmallArrayType() throw() : smallCap(0x80000000) {}
    uint32_t smallCap;
    char pad13c[0x1c];
    BSTArrayBase_FUN_141b10d00 arr;
    uint32_t pad15c;
};

template <class L, class E, int N>
class AStarSearch : public AStarSearchBase
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    NodeHeapType NodeHeap;                  // 0x10
    NodeMapType AStarNodeMap;               // 0x50
    SearchQueueType SearchQueue;            // 0x68
    void* pBestNodeSoFar;                   // 0x110
    void* pLastSearchedNode;                // 0x118
    void* pStartAStarNode;                  // 0x120
    void* timer0;                           // 0x128
    void* timer1;                           // 0x130
    SmallArrayType ConnectedNodes;          // 0x138
    bool bIsRunningInTasklet;               // 0x160
};

// src: PC_PDB_2019 0x140787200
template <>
AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), timer0(0), timer1(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace f4m_140787200

// @f4 0x1407872e0
namespace f4m_1407872e0 {
void FUN_141b10d00(void*);

void* FUN_1407872e0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1407872e0

// @f4 0x140787310
namespace f4m_140787310 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140787310(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140787310

// @f4 0x140787330
namespace f4m_140787330 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140787330(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140787330

// @f4 0x140787350
namespace f4m_140787350 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140787350(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140787350

// @f4 0x140787370
namespace f4m_140787370 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_140787370
{
    void* entries[168];
    PoolBlock_140787370* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_140787370* FUN_141b13790(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_140787370* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_140787370* block = FUN_141b13790(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_140787370
{
    void* header;
    BlockPool pool;
};

PoolOwner_140787370* FUN_140787370(PoolOwner_140787370* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_140787370

// @f4 0x1407873d0
namespace f4m_1407873d0 {
struct Allocated
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    void* unknown008;
    void* unknown010;
};

Allocated* FUN_141b13790(Object* object, uint32_t size);

Object* FUN_1407873d0(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
    object->unknown004 = 0x54;
    Allocated* allocated = FUN_141b13790(object, 0x800);
    allocated->unknown7e8 = 0;
    allocated->unknown540 = 0;
    object->unknown008 = allocated;
    return object;
}
}   // namespace f4m_1407873d0

// @f4 0x140787420
namespace f4m_140787420 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_140787420
{
    void* entries[168];
    PoolBlock_140787420* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_140787420* FUN_141b13790(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_140787420* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_140787420* block = FUN_141b13790(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_140787420
{
    void* header;
    BlockPool pool;
};

PoolOwner_140787420* FUN_140787420(PoolOwner_140787420* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_140787420

// @f4 0x1407874a0
namespace f4m_1407874a0 {
void FUN_141b10d00(void*);

void* FUN_1407874a0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1407874a0

// @f4 0x1407875d0
namespace f4m_1407875d0 {
extern "C" void FUN_141b11be0(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_140787790(void* self);
extern "C" void FUN_140787850(void* self);
extern "C" void* DAT_142d001e8;

struct Cls_1407875d0 {
    void* vtable;
    uint8_t unk08[0x08];
    uint8_t unk10[0x128];
    uint32_t unk138;
    uint32_t unk13c;
    void* unk140;
    uint8_t unk148[0x10];
    uint32_t unk158;
};

extern "C" void FUN_1407875d0(Cls_1407875d0* self)
{
    self->vtable = &DAT_142d001e8;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x138;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        FUN_141b11be0(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x20) = 0;
    }
    FUN_141b10fc0(rbx + 0x20);
    FUN_140787790(reinterpret_cast<uint8_t*>(self) + 0x50);
    FUN_140787850(reinterpret_cast<uint8_t*>(self) + 0x10);
}
}   // namespace f4m_1407875d0

// @f4 0x140787640
namespace f4m_140787640 {
// FUN_140787640: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140787640 {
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
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140787640 {
    void FUN_140787640();

    SmallArrayAllocator_140787640 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_140787640::FUN_140787640()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140787640

// @f4 0x140787680
namespace f4m_140787680 {
struct Void;  // void
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140787680();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VoidPtrArray::FUN_140787680()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140787680

// @f4 0x1407876c0
namespace f4m_1407876c0 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407876c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFastNavmeshTriLocationArray::FUN_1407876c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407876c0

// @f4 0x140787700
namespace f4m_140787700 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140787700 {
    virtual ~RefCountedItem_140787700();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140787700 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_140787700(RefCountedItemArray_140787700* array)
{
    RefCountedItem_140787700** items = static_cast<RefCountedItem_140787700**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140787700* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_140787700

// @f4 0x140787790
namespace f4m_140787790 {
struct Item14077e820_140787790
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Block14077e820_140787790
{
    Item14077e820_140787790 items[84];
    Block14077e820_140787790* links[85];
    uint32_t count;
};

struct Pool14077e820_140787790
{
    uint32_t used;
    uint32_t capacity;
    Block14077e820_140787790* current;
    Block14077e820_140787790* freeBlocks;
};

void FUN_1407863f0(Pool14077e820_140787790* pool, Block14077e820_140787790** link, uint32_t* out, bool flag);
void FUN_141b137e0(Pool14077e820_140787790* pool, Block14077e820_140787790* block);

void FUN_140787790(Pool14077e820_140787790* pool)
{
    Block14077e820_140787790* block = pool->current;
    if (block)
    {
        uint32_t count = block->count;
        if (count)
        {
            uint32_t out;
            Block14077e820_140787790** link = block->links;
            uint32_t i = count;
            do
            {
                FUN_1407863f0(pool, link, &out, true);
                ++link;
            } while (--i);
            FUN_1407863f0(pool, link, &out, true);
        }
        FUN_141b137e0(pool, block);
        pool->capacity -= 84;
    }
    pool->current = 0;
    Block14077e820_140787790** head = &pool->freeBlocks;
    Block14077e820_140787790* next = *head;
    while (next)
    {
        Block14077e820_140787790* doomed = next;
        next = next->links[0];
        FUN_141b137e0(pool, doomed);
    }
    pool->used = 0;
}
}   // namespace f4m_140787790

// @f4 0x140787850
namespace f4m_140787850 {
struct Slot_140787850 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
};

struct Block_140787850 {
    Slot_140787850 slots[512];
    Block_140787850* next;
};

struct BlockQueue_140787850 {
    Block_140787850* head;
    Block_140787850** tailPtr;
    Block_140787850* tail;
    Block_140787850* freeList;
    Slot_140787850* writeCur;
    Slot_140787850* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_140787850* blk);
    void FUN_140787850();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140787850::FUN_140787850() {
    while (count != 0) {
        ++readCur;
        Slot_140787850* end = reinterpret_cast<Slot_140787850*>(&head->next);
        if (readCur >= end) {
            Block_140787850* next = *reinterpret_cast<Block_140787850**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_140787850* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_140787850* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140787850

// @f4 0x140787950
namespace f4m_140787950 {
// FUN_140787950: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140787950 {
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
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140787950 {
    void FUN_140787950();

    SmallArrayAllocator_140787950 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_140787950::FUN_140787950()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140787950

// @f4 0x140787a40
namespace f4m_140787a40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140787a40(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140787a40

// @f4 0x140787a90
namespace f4m_140787a90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407875d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140787a90(void* apArg1, int apArg2)
{
    FUN_1407875d0(apArg1, apArg2);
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
}   // namespace f4m_140787a90

// @f4 0x140787af0
namespace f4m_140787af0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d00208[];
void FUN_140787700(void* ptr);
void FUN_1407875d0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140787af0(void** self, uint32_t flags) {
    self[0] = DAT_142d00208;
    FUN_140787700(reinterpret_cast<uint8_t*>(self) + 384);
    FUN_1407875d0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140787af0

// @f4 0x140787b70
namespace f4m_140787b70 {
extern void* DAT_142c6ca70;
extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor_140787b70 {
    void* vftable;
    void* allocator;
};

struct SmallArray_140787b70 {
    uint32_t m_o0;
    uint32_t m_pad;
    uint64_t* m_o8;
    uint8_t m_pad2[0x10];
    uint8_t m_o20;
};

uint32_t FUN_140787b70(SmallArray_140787b70* pThis, uint64_t* pVal) {
    Functor_140787b70 functor;
    functor.vftable = &DAT_142c6ca70;
    functor.allocator = pThis;

    uint32_t idx = FUN_141b10d80(&pThis->m_o20, &functor, pThis->m_o0 & 0x7FFFFFFF, 8);
    if (idx != 0xFFFFFFFF) {
        uint64_t* pData = (pThis->m_o0 & 0x80000000) ? (uint64_t*)&pThis->m_o8 : pThis->m_o8;
        uint64_t* pElem = pData + idx;
        if (pElem) {
            *pElem = *pVal;
        }
    }
    return idx;
}
}   // namespace f4m_140787b70

// @f4 0x140787bf0
namespace f4m_140787bf0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140787bf0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140787bf0

// @f4 0x140787c50
namespace f4m_140787c50 {
struct Element_140787c50
{
    Element_140787c50(const Element_140787c50& other) : a(other.a), b(other.b), c(other.c), d(other.d), e(other.e) {}

    uint64_t a;     // 0
    uint16_t b;     // 8
    uint16_t padA; uint32_t padB;
    uint32_t c;     // 0x10
    uint32_t d;     // 0x14
    uint32_t e;     // 0x18
};

struct Array_140787c50 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t FUN_140787c50(Array_140787c50* array, const Element_140787c50* item)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_140787c50));
    if (index != 0xffffffff)
        new ((Element_140787c50*)array->data + index) Element_140787c50(*item);
    return index;
}
}   // namespace f4m_140787c50

// @f4 0x140787cd0
namespace f4m_140787cd0 {
// FUN_140787cd0: inserts a node into a 20-bucket time list. The node's end time (start plus
// duration) picks the bucket (the last one when it is past the list's span), and the node goes in
// before the first node of that bucket that ends no earlier.

struct TimedNode
{
    float start;
    float duration;
    unsigned char pad08[0x38];
    TimedNode** prevLink;
    TimedNode* next;
};

struct TimedBuckets
{
    void FUN_140787cd0(TimedNode* a_node);

    float span;
    unsigned int pad04;
    TimedNode* buckets[20];
};

void TimedBuckets::FUN_140787cd0(TimedNode* a_node)
{
    float end = a_node->start + a_node->duration;
    unsigned int bucket;
    if (end >= span) {
        bucket = 19;
    } else {
        bucket = static_cast<unsigned int>(static_cast<__int64>(end * 19.0f / span));
    }
    TimedNode** link = &buckets[bucket];
    if (*link) {
        do {
            TimedNode* node = *link;
            if (node->start + node->duration >= end) {
                break;
            }
            link = &node->next;
        } while (*link);
        if (*link) {
            (*link)->prevLink = &a_node->next;
        }
    }
    TimedNode* next = *link;
    a_node->prevLink = link;
    a_node->next = next;
    *link = a_node;
}
}   // namespace f4m_140787cd0

// @f4 0x140787d50
namespace f4m_140787d50 {

class BSNavmesh;
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other)
    {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
        Location = other.Location;
    }
};

template<class Data, class Link>
class AStarNode
{
public:
    float fCost, fHeuristic;
    Data NodeData;
    Link ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;

    explicit AStarNode(const Data& data)
        : fCost(0.0f), fHeuristic(0.0f), NodeData(data), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}


};

struct BSTObjectArenaHeapAlloc {};
template<class Item, class Alloc, int Capacity>
class BSTObjectArena : public Alloc
{
    template<class, class, int> friend class AStarNodeHeap;
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
    void* Reserve();
};

template<class Data, class Link, int Capacity>
class AStarNodeHeap
{
    typedef AStarNode<Data, Link> Node;
    BSTObjectArena<Node, BSTObjectArenaHeapAlloc, Capacity> Arena;
public:
    Node* AllocateNode(const Data& data)
    {
        return new (Arena.Reserve()) Node(data);
    }
};

template<class Data, class Link>
struct CopyConstructNodeHelper
{
    AStarNodeHeap<Data, Link, 512>& rHeap;
    const Data& rNodeData;
    CopyConstructNodeHelper(AStarNodeHeap<Data, Link, 512>& arHeap, const Data& arNodeData)
        : rHeap(arHeap), rNodeData(arNodeData) {}

    AStarNode<Data, Link>* Create() const { return rHeap.AllocateNode(rNodeData); }
};

enum CREATE_ASTARNODE_RESULT
{
    ASTAR_CREATED_NEW_NODE, ASTAR_MUST_SET_LINKDATA, ASTAR_OLD_COST_IS_BETTER
};

template<class Key, class Value, class Entry, class Alloc, int PageSize, int Flags>
class BSTBTreePolicy : public Alloc
{
public:
    struct Node
    {
        Entry Entries[84];
        Node* pNodes[85];
        unsigned uiUsedEntries;
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
    struct ExtractValueFunctor
    {
        Value& rValueStore;
        void operator()(const Value& value) { rValueStore = value; }
    };

    template<class Functor>
    static bool Search(const Node* branch, const Key& key, Functor& extract)
    {
        do
        {
            unsigned count = branch->uiUsedEntries;
            unsigned low = 0, high = count;
            while (low < high)
            {
                unsigned middle = (low + high) / 2;
                if (key <= branch->Entries[middle].key)
                    high = middle;
                else
                    low = middle + 1;
            }

            if (high < count && branch->Entries[high].key == key)
            {
                extract(branch->Entries[high].value);
                return true;
            }
            branch = branch->pNodes[high];
        } while (branch);
        return false;
    }
    template<class Functor>
    bool SearchAtRoot(const Key& key, Functor& extract) const
    {
        return pRoot && Search(pRoot, key, extract);
    }
    bool GetAtImpl(const Key& key, Value& out) const
    {
        ExtractValueFunctor extract = { out };
        return SearchAtRoot(key, extract);
    }
    bool SetAtImpl(const Key&, const Value&);
};

template<class Key, class Value, class Policy>
struct BSTHashMapTraits {};

template<class Traits, class Policy>
class BSTHashMapBase : public Traits, public Policy {};

template<class Data, class Link>
class AStarQueue
{
public:
    void RemoveNode(AStarNode<Data, Link>* node)
    {
        if (node->ppPrevNode)
            *node->ppPrevNode = node->pNextNode;
        if (node->pNextNode)
            node->pNextNode->ppPrevNode = node->ppPrevNode;
        node->ppPrevNode = nullptr;
        node->pNextNode = nullptr;
    }
    void AddNode(AStarNode<Data, Link>*);
};

class AStarSearchBase
{
    unsigned refCount;
};

template<class Data, class Link, int N>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    typedef AStarNode<Data, Link> Node;
    struct MapEntry
    {
        uint64_t key;
        Node* value;
    };
    typedef BSTBTreePolicy<uint64_t, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> Policy;
    AStarNodeHeap<Data, Link, 512> NodeHeap;
    BSTHashMapBase<BSTHashMapTraits<uint64_t, Node*, Policy>, Policy> AStarNodeMap;
    AStarQueue<Data, Link> SearchQueue;
    template<class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(uint64_t aiKey, float afCost,
                                                 const Helper& arHelper, Node*& arpRetNode)
    {
        if (AStarNodeMap.GetAtImpl(aiKey, arpRetNode))
        {
            if (afCost >= arpRetNode->fCost)
                return ASTAR_OLD_COST_IS_BETTER;
            SearchQueue.RemoveNode(arpRetNode);
            arpRetNode->fCost = afCost;
            return ASTAR_MUST_SET_LINKDATA;
        }

        arpRetNode = arHelper.Create();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        AStarNodeMap.SetAtImpl(aiKey, arpRetNode);
        return ASTAR_CREATED_NEW_NODE;
    }
    Node* AddNode(uint64_t, const Data&, float, float);
};

// src: PC_PDB_2019 0x140787d50
template<>
AStarNode<BSFastNavmeshTriLocation, void*>*
AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AddNode(
    uint64_t aiKey, const BSFastNavmeshTriLocation& aNodeData, float afCost, float afHeuristic)
{
    Node* pastarNode = nullptr;
    switch (GetOrCreateAStarNode(aiKey, afCost,
        CopyConstructNodeHelper<BSFastNavmeshTriLocation, void*>(NodeHeap, aNodeData), pastarNode))
    {
    case ASTAR_CREATED_NEW_NODE:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case ASTAR_MUST_SET_LINKDATA:
        break;
    default:
        pastarNode = nullptr;
        break;
    }
    return pastarNode;
}
}   // namespace f4m_140787d50

// @f4 0x140787f10
namespace f4m_140787f10 {
// Creates the object from the position.  src: traced callee
extern "C" void* FUN_140787d50(void* self, float f1, float f2, float f3,
                               float f4);

// The object holding the created instance.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x120];
    void* m_pField120;   // +0x120
};

// Creates the instance when it is not present yet.  src: reasoned name
//
// The third incoming float is passed as the callee's fifth (stack) argument
// while 0.0f fills the callee's fourth (xmm3) slot; that is what produces the
// incoming `movss [rsp+0x20], xmm3` followed by `xorps xmm3, xmm3`.
void FUN_140787f10(Self* self, float f1, float f2, float f3)
{
    void* pObject = FUN_140787d50(self, f1, f2, 0.0f, f3);
    if (self->m_pField120 == NULL)
        self->m_pField120 = pObject;
}
}   // namespace f4m_140787f10

// @f4 0x140787f40
namespace f4m_140787f40 {
struct Object
{
    uint8_t unknown000[0x120];
    void* unknown120;
};

void* FUN_140787d50(Object* object, void* second, void* third, void* fourth, float value);

void FUN_140787f40(Object* object, void* second, void* third, void* fourth, float value)
{
    void* result = FUN_140787d50(object, second, third, fourth, value);
    if (object->unknown120 == nullptr)
        object->unknown120 = result;
}
}   // namespace f4m_140787f40

// @f4 0x140787f80
namespace f4m_140787f80 {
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
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t FUN_140787f80();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140787f80()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140787f80

// @f4 0x140787fc0
namespace f4m_140787fc0 {
struct Void;  // void

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VoidPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Void*));
}
}   // namespace f4m_140787fc0
