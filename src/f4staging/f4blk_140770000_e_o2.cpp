// src/f4staging/f4blk_140770000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14077e000
namespace f4m_14077e000 {
// A 0x800-byte pool block: the link to the next free block at +0x540 and a
// state word at +0x7e8.  src: reasoned name
struct PoolBlock
{
    uint8_t m_auGap000[0x540];  // 0x000
    PoolBlock* m_pNext;         // 0x540
    uint8_t m_auGap548[0x2a0];  // 0x548
    uint32_t m_uiState;         // 0x7e8
};

// The pool that owns the current block and the free list.  src: reasoned name
struct Pool
{
    uint32_t m_uiField00;  // 0x00
    uint32_t m_uiField04;  // 0x04
    PoolBlock* m_pBlock;   // 0x08
    PoolBlock* m_pFree;    // 0x10
};

extern "C" void* FUN_141b13790(Pool* self, uint32_t aSize);
extern "C" bool FUN_14077df10(Pool* self, PoolBlock** apBlock, void* a2, void* a3, void* a4, bool a5);

// Makes sure the pool has a current block (taking one from the free list or
// allocating a fresh one), then runs the block operation.  src: reasoned name
bool Pool_Begin(Pool* self, void* a2, void* a3, void* a4, bool a5)
{
    if (!self->m_pBlock)
    {
        PoolBlock* block = self->m_pFree;
        if (block)
        {
            self->m_pFree = block->m_pNext;
        }
        else
        {
            block = (PoolBlock*)FUN_141b13790(self, 0x800);
            self->m_uiField04 += 0x54;
        }
        block->m_uiState = 0;
        self->m_pBlock = block;
        block->m_pNext = 0;
    }
    return FUN_14077df10(self, &self->m_pBlock, a2, a3, a4, a5);
}
}   // namespace f4m_14077e000

// @f4 0x14077e0b0
namespace f4m_14077e0b0 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    Element* elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_141b11260(Element* first, Element* second, Element* result, uint32_t size);

void FUN_14077e0b0(Object* object)
{
    uint32_t count = object->count;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
    {
        FUN_141b11260(&object->elements[low], &object->elements[high], &result, sizeof(Element));
    }
}
}   // namespace f4m_14077e0b0

// @f4 0x14077e110
namespace f4m_14077e110 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    Element* elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_141b11260(Element* first, Element* second, Element* result, uint32_t size);

void FUN_14077e110(Object* object)
{
    uint32_t count = object->count;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
    {
        FUN_141b11260(&object->elements[low], &object->elements[high], &result, sizeof(Element));
    }
}
}   // namespace f4m_14077e110

// @f4 0x14077e170
namespace f4m_14077e170 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode_14077e170
{
    BTreeEntry Entries[84];
    BTreeNode_14077e170* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x14077e170
bool BTreeNode_14077e170::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode_14077e170* node = this;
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
}   // namespace f4m_14077e170

// @f4 0x14077e210
namespace f4m_14077e210 {
extern "C" {
bool FUN_1424a4370();
__int64 FUN_141b158f0();
bool FUN_14077f080(void* aThis);
bool FUN_14077f100(void* aThis);
void FUN_14077da00(void* aThis, void* aNode, void* aReturnArray, void* aReturnLinkArray);
}

// Layout from the 1.10.155 type definitions of AStarSearch<ParentSpaceNode,TeleportLink,1>.
// src: PDB 1.10.155
struct AStarSearchTeleport {
    char pad0[0x110];
    void* pBestNodeSoFar;
    void* pLastSearchedNode;
    char pad120[8];
    __int64 iStartTime;
    __int64 iTargetTime;
    char pad138[0x18];
    bool bIsRunningInTasklet;
};

// Searches the teleport-link graph, returning the best path found when the search ends before reaching the goal.
bool FUN_14077e210(AStarSearchTeleport* aThis, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    aThis->bIsRunningInTasklet = FUN_1424a4370();
    FUN_14077f080(aThis);

    bool bResult = abReturnBestPathIfFailed;
    void* pBestNodeSoFar;

    while (aThis->pLastSearchedNode != nullptr
        && (aThis->iTargetTime == 0
            || (__int64)(FUN_141b158f0() - aThis->iStartTime) <= aThis->iTargetTime))
    {
        if (!FUN_14077f100(aThis))
            continue;
        pBestNodeSoFar = aThis->pBestNodeSoFar;
        if (pBestNodeSoFar != nullptr)
        {
            bResult = true;
            goto checkPath;
        }
        break;
    }

    if (bResult)
    {
        pBestNodeSoFar = aThis->pBestNodeSoFar;
        bResult = false;
        goto checkPath;
    }
    goto returnFalse;

checkPath:
    if (pBestNodeSoFar != nullptr && aThis->pLastSearchedNode == nullptr)
        FUN_14077da00(aThis, pBestNodeSoFar, aReturnArray, aReturnLinkArray);
    return bResult;

returnFalse:
    return false;
}
}   // namespace f4m_14077e210

// @f4 0x14077e2f0
namespace f4m_14077e2f0 {
struct Arg;
void FUN_14077e000(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_14077e2f0(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_14077e000(a, b, c, d, false);
}
}   // namespace f4m_14077e2f0

// @f4 0x14077e390
namespace f4m_14077e390 {
extern "C" {
    void FUN_142936d38(void* dest, void* src, size_t count);
}









void* FUN_14077e390(void* self) {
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
}   // namespace f4m_14077e390

// @f4 0x14077e3c0
namespace f4m_14077e3c0 {
struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };
struct ParentSpaceNode;
struct TeleportLink;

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
    char pad13c[4];
    void* storage;
    BSTArrayBase_FUN_141b10d00 arr;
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
    bool bIsRunningInTasklet;               // 0x150
};

// src: PC_PDB_2019 0x14077e3c0
template <>
AStarSearch<ParentSpaceNode, TeleportLink, 1>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), timer0(0), timer1(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace f4m_14077e3c0

// @f4 0x14077e4a0
namespace f4m_14077e4a0 {
void FUN_141b10d00(void*);

void* FUN_14077e4a0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14077e4a0

// @f4 0x14077e4d0
namespace f4m_14077e4d0 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* FUN_141b13790(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = FUN_141b13790(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* FUN_14077e4d0(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_14077e4d0

// @f4 0x14077e530
namespace f4m_14077e530 {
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

Object* FUN_14077e530(Object* object)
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
}   // namespace f4m_14077e530

// @f4 0x14077e580
namespace f4m_14077e580 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_14077e580
{
    void* entries[168];
    PoolBlock_14077e580* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_14077e580* FUN_141b13790(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_14077e580* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_14077e580* block = FUN_141b13790(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_14077e580
{
    void* header;
    BlockPool pool;
};

PoolOwner_14077e580* FUN_14077e580(PoolOwner_14077e580* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_14077e580

// @f4 0x14077e600
namespace f4m_14077e600 {
void FUN_141b10d00(void*);

void* FUN_14077e600(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14077e600

// @f4 0x14077e740
namespace f4m_14077e740 {
struct Object_14077e740
{
    void* vtable;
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
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint32_t flags;
    uint32_t unk134;
    void* data;
    uint32_t count;
    uint32_t unk13c;
};

extern uint8_t DAT_142d00030;

void FUN_141b11be0(void* array);
void FUN_141b10fc0(void* array);
void FUN_14077e820(void* object);
void FUN_14077e8e0(void* object);

void FUN_14077e740(Object_14077e740* search)
{
    search->vtable = &DAT_142d00030;

    char* inner = (char*)search + 0x138;
    uint32_t flags = *(uint32_t*)inner;

    void* data;
    if ((flags & 0x80000000) != 0)
    {
        data = inner + 8;
    }
    else
    {
        data = *(void**)(inner + 8);
    }

    if (data != 0)
    {
        FUN_141b11be0(inner);
        *(uint32_t*)(inner + 0x10) = 0;
    }

    FUN_141b10fc0(inner + 0x10);
    FUN_14077e820((char*)search + 0x50);
    FUN_14077e8e0((char*)search + 0x10);
}
}   // namespace f4m_14077e740

// @f4 0x14077e7d0
namespace f4m_14077e7d0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_14077e7d0();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_14077e7d0()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_14077e7d0

// @f4 0x14077e820
namespace f4m_14077e820 {
struct Item14077e820
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Block14077e820
{
    Item14077e820 items[84];
    Block14077e820* links[85];
    uint32_t count;
};

struct Pool14077e820
{
    uint32_t used;
    uint32_t capacity;
    Block14077e820* current;
    Block14077e820* freeBlocks;
};

void FUN_14077d6d0(Pool14077e820* pool, Block14077e820** link, uint32_t* out, bool flag);
void FUN_141b137e0(Pool14077e820* pool, Block14077e820* block);

void FUN_14077e820(Pool14077e820* pool)
{
    Block14077e820* block = pool->current;
    if (block)
    {
        uint32_t count = block->count;
        if (count)
        {
            uint32_t out;
            Block14077e820** link = block->links;
            uint32_t i = count;
            do
            {
                FUN_14077d6d0(pool, link, &out, true);
                ++link;
            } while (--i);
            FUN_14077d6d0(pool, link, &out, true);
        }
        FUN_141b137e0(pool, block);
        pool->capacity -= 84;
    }
    pool->current = 0;
    Block14077e820** head = &pool->freeBlocks;
    Block14077e820* next = *head;
    while (next)
    {
        Block14077e820* doomed = next;
        next = next->links[0];
        FUN_141b137e0(pool, doomed);
    }
    pool->used = 0;
}
}   // namespace f4m_14077e820

// @f4 0x14077e8e0
namespace f4m_14077e8e0 {
struct Slot_14077e8e0 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
};

struct Block_14077e8e0 {
    Slot_14077e8e0 slots[512];
    Block_14077e8e0* next;
};

struct BlockQueue_14077e8e0 {
    Block_14077e8e0* head;
    Block_14077e8e0** tailPtr;
    Block_14077e8e0* tail;
    Block_14077e8e0* freeList;
    Slot_14077e8e0* writeCur;
    Slot_14077e8e0* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_14077e8e0* blk);
    void FUN_14077e8e0();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_14077e8e0::FUN_14077e8e0() {
    while (count != 0) {
        ++readCur;
        Slot_14077e8e0* end = reinterpret_cast<Slot_14077e8e0*>(&head->next);
        if (readCur >= end) {
            Block_14077e8e0* next = *reinterpret_cast<Block_14077e8e0**>(end);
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
        Block_14077e8e0* next = head->next;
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
        Block_14077e8e0* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_14077e8e0

// @f4 0x14077e9e0
namespace f4m_14077e9e0 {
// Small-array teardown: when it has storage (inline or on the heap) it releases the heap storage and zeroes the size,
// then runs the array base cleanup on the size field.

struct SmallArrayBase
{
	static void FUN_141b10fc0(SmallArrayBase* a_base);

	uint32_t size;  // 00
};

struct SmallArray
{
	void FUN_141b11be0();
	void FUN_14077e9e0();

	uint32_t capacity;    // 00 (top bit: data is stored inline)
	uint32_t unk04;       // 04
	void* heapData;       // 08
	SmallArrayBase base;  // 10
};

void SmallArray::FUN_14077e9e0()
{
	void* data = (capacity & 0x80000000) ? (void*)&heapData : heapData;
	if (data) {
		FUN_141b11be0();
		base.size = 0;
	}
	SmallArrayBase::FUN_141b10fc0(&base);
}
}   // namespace f4m_14077e9e0

// @f4 0x14077eae0
namespace f4m_14077eae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14077eae0(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_14077eae0

// @f4 0x14077eb30
namespace f4m_14077eb30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14077e740(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14077eb30(void* apArg1, int apArg2)
{
    FUN_14077e740(apArg1, apArg2);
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
}   // namespace f4m_14077eb30

// @f4 0x14077eb90
namespace f4m_14077eb90 {
extern "C" void* DAT_142d00078;
extern "C" void FUN_1407779a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct BSPathfindingTemporary_14077eb90 {
    void* vtable;
    volatile long refCount;
};

extern "C" BSPathfindingTemporary_14077eb90* FUN_14077eb90(BSPathfindingTemporary_14077eb90* self, uint32_t flags)
{
    self->vtable = &DAT_142d00078;
    _InterlockedDecrement(&self->refCount);
    FUN_1407779a0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14077eb90

// @f4 0x14077ec00
namespace f4m_14077ec00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d00050[];
void FUN_1424891c0(void* ptr);
void FUN_14077e740(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14077ec00(void** self, uint32_t flags) {
    self[0] = DAT_142d00050;
    FUN_1424891c0(reinterpret_cast<uint8_t*>(self) + 368);
    FUN_14077e740(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14077ec00

// @f4 0x14077ec90
namespace f4m_14077ec90 {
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

typedef BSTSmallArrayHeapAllocator<8> SmallPointerStorage_14077ec90;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_14077ec90> SmallPointerAllocator_14077ec90;

// An array of up to 1 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_14077ec90 : public SmallPointerStorage_14077ec90
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_14077ec90(SmallPointerArray_14077ec90* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_14077ec90 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_14077ec90

// @f4 0x14077ed10
namespace f4m_14077ed10 {
// src: reasoned (a queued item: start plus duration gives its due time)
struct Item_14077ed10
{
    float            start;    // 0x00
    float            duration; // 0x04
    uint8_t          unk08[0x40];
    Item_14077ed10** prevLink; // 0x48, the link that points at this item
    Item_14077ed10*  next;     // 0x50
};

// src: reasoned (a time-bucketed queue)
struct Queue_14077ed10
{
    void FUN_14077ed10(Item_14077ed10* item);

    float           span;        // 0x00
    uint32_t        unk04;
    Item_14077ed10* buckets[20]; // 0x08
};

// Inserts the item into its time bucket, keeping each bucket sorted by due time.
void Queue_14077ed10::FUN_14077ed10(Item_14077ed10* item)
{
    float due = item->duration + item->start;
    uint32_t index;
    if (due >= span)
        index = 19;
    else
        index = (uint32_t)(due * 19.0f / span);
    Item_14077ed10** link = &buckets[index];
    while (*link)
    {
        Item_14077ed10* current = *link;
        if (current->duration + current->start >= due)
            break;
        link = &current->next;
    }
    if (*link)
        (*link)->prevLink = &item->next;
    item->next = *link;
    item->prevLink = link;
    *link = item;
}
}   // namespace f4m_14077ed10

// @f4 0x14077ed90
namespace f4m_14077ed90 {
struct Slot_14077ed90 {
	uint32_t pad0;
	float value;
};

struct Key_14077ed90 {
	void* table;
	void* key;
};

struct Index_14077ed90 {
	void FUN_14077ed10(Slot_14077ed90* slot);
};

struct Table_14077ed90 {
	char pad0[0x10];
	char entries[0x58];
	Index_14077ed90 index;

	int FUN_14077d800(void* a, float f, Key_14077ed90* k, Slot_14077ed90** out);
	Slot_14077ed90* FUN_14077ed90(void* a, void* b, float c, float d);
};

Slot_14077ed90* Table_14077ed90::FUN_14077ed90(void* a, void* b, float c, float d)
{
	Slot_14077ed90* slot = 0;
	Key_14077ed90 k;
	k.table = entries;
	k.key = b;
	switch (FUN_14077d800(a, c, &k, &slot)) {
	case 0:
		slot->value = d;
		index.FUN_14077ed10(slot);
		return slot;
	case 1:
		return slot;
	case 2:
		return 0;
	}
	return 0;
}
}   // namespace f4m_14077ed90

// @f4 0x14077ee10
namespace f4m_14077ee10 {
void FUN_14077ee30(void* a, void* b, void* c, float start, float end);

// Reasoned: FUN_14077ee30 starting from 0.
void FUN_14077ee10(void* a, void* b, void* c, float end)
{
    FUN_14077ee30(a, b, c, 0.0f, end);
}
}   // namespace f4m_14077ee10

// @f4 0x14077ee30
namespace f4m_14077ee30 {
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

extern "C" CREATE_ASTARNODE_RESULT_14077ee30 FUN_14077d800(AStarSearch_14077ee30*, unsigned long long, float, const CopyConstructNodeHelper_14077ee30&, AStarNode_14077ee30*&);
extern "C" void FUN_14077ed10(void*, AStarNode_14077ee30*);

AStarNode_14077ee30* FUN_14077ee30(AStarSearch_14077ee30* self, unsigned long long aiKey, const void* aNodeData, float afCost, float afHeuristic)
{
    AStarNode_14077ee30* pNode = 0;
    CopyConstructNodeHelper_14077ee30 kHelper;
    kHelper.pHeap = self->kNodeHeap;
    kHelper.pNodeData = aNodeData;
    AStarNode_14077ee30* pResult;
    switch (FUN_14077d800(self, aiKey, afCost, kHelper, pNode)) {
    case CAR_CREATED:
        pNode->fHeuristic = afHeuristic;
        FUN_14077ed10(self->kQueue, pNode);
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
}   // namespace f4m_14077ee30

// @f4 0x14077eec0
namespace f4m_14077eec0 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t FUN_14077eec0(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_14077eec0

// @f4 0x14077ef00
namespace f4m_14077ef00 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    Record unknown000[0x54];
    uint64_t unknown540[1];
};

void FUN_14077ef00(Dest* object, SourceTable* source, uint32_t index)
{
    memcpy_s(object, 16, &source->unknown000[index], 16);
    object->unknown010 = source->unknown540[index + 1];
}
}   // namespace f4m_14077ef00

// @f4 0x14077ef50
namespace f4m_14077ef50 {
// src: PC_PDB_2019 0x14077ef50

struct ParentSpaceNode
{
    char m_kUnknown[24];
};

struct TeleportLink
{
    char m_kUnknown[24];
};

template <class Data, class Link>
class AStarNode
{
public:
    AStarNode()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }

    float fCost;                  // +0x00
    float fHeuristic;             // +0x04
    Data NodeData;                // +0x08
    Link ParentLink;              // +0x20
    unsigned __int64 iKey;        // +0x38
    AStarNode* pParentAStarNode;  // +0x40
    AStarNode** ppPrevNode;       // +0x48
    AStarNode* pNextNode;         // +0x50
};

struct BSTObjectArenaHeapAlloc
{
};

// Fixed-size arena of preallocated nodes.
template <class Item, class Alloc, unsigned int BlockSize>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    Item* Allocate();

    Page* pHead;           // +0x00
    Page** ppTail;         // +0x08
    Page* pCurr;           // +0x10
    Page* pAvail;          // +0x18
    char* pCurrAddPos;     // +0x20
    char* pCurrHeadPos;    // +0x28
    unsigned int Size;     // +0x30

private:
    void* Reserve();
};

template <class Item, class Alloc, unsigned int BlockSize>
Item* BSTObjectArena<Item, Alloc, BlockSize>::Allocate()
{
    Item* pNew = (Item*)Reserve();
    if (pNew)
    {
        new (pNew) Item;
        return pNew;
    }
    return 0;
}

// The shipped translation unit allocates its A* nodes through this arena.
AStarNode<ParentSpaceNode, TeleportLink>* AllocAStarNode(
    BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>& rArena)
{
    return rArena.Allocate();
}
}   // namespace f4m_14077ef50

// @f4 0x14077ef90
namespace f4m_14077ef90 {
struct SourcePointerTriple {
  void *first;
  void *second;
  void *third;
};
struct AllocatedTripleNode {
  void *next;
  void *first;
  void *second;
  void *third;
  uintptr_t unknown20;
  uintptr_t unknown28;
  uintptr_t unknown30;
  void *state38;
  void *state40;
  void *state48;
  void *state50;
  AllocatedTripleNode(const SourcePointerTriple &source)
      : next(0), first(source.first), second(source.second),
        third(source.third), state38(0), state40(0), state48(0), state50(0) {}
};
extern AllocatedTripleNode *FUN_14077fb20(void *owner);
// src: reasoned — initializes a newly allocated node from three source
// pointers.
AllocatedTripleNode *
CreateNodeFromPointerTriple(void *owner, const SourcePointerTriple *source) {
  AllocatedTripleNode *node = FUN_14077fb20(owner);
  return new (node) AllocatedTripleNode(*source);
}
}   // namespace f4m_14077ef90

// @f4 0x14077efe0
namespace f4m_14077efe0 {
// src: PC_PDB_2019 0x14077efe0

struct ParentSpaceNode
{
    char m_kUnknown[24];
};

struct TeleportLink
{
    char m_kUnknown[24];
};

template <class Data, class Link>
class AStarNode
{
public:
    AStarNode()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }

    float fCost;                  // +0x00
    float fHeuristic;             // +0x04
    Data NodeData;                // +0x08
    Link ParentLink;              // +0x20
    unsigned __int64 iKey;        // +0x38
    AStarNode* pParentAStarNode;  // +0x40
    AStarNode** ppPrevNode;       // +0x48
    AStarNode* pNextNode;         // +0x50
};

struct BSTObjectArenaHeapAlloc
{
};

template <class Item, class Alloc, unsigned int BlockSize>
class AStarNodeHeap;

// Fixed-size arena of preallocated objects.
template <class Item, class Alloc, unsigned int BlockSize>
class BSTObjectArena : public Alloc
{
    template <class, class, unsigned int> friend class AStarNodeHeap;

public:
    struct Page;

    Item* Allocate();

    Page* pHead;           // +0x00
    Page** ppTail;         // +0x08
    Page* pCurr;           // +0x10
    Page* pAvail;          // +0x18
    char* pCurrAddPos;     // +0x20
    char* pCurrHeadPos;    // +0x28
    unsigned int Size;     // +0x30

private:
    void* Reserve();
};

template <class Item, class Alloc, unsigned int BlockSize>
Item* BSTObjectArena<Item, Alloc, BlockSize>::Allocate()
{
    Item* pNew = (Item*)Reserve();
    if (pNew)
        return new (pNew) Item;
    return 0;
}

// The A* search's node pool.
template <class Data, class Link, unsigned int BlockSize>
class AStarNodeHeap
{
public:
    AStarNode<Data, Link>* AllocateNode();

    BSTObjectArena<AStarNode<Data, Link>, BSTObjectArenaHeapAlloc, BlockSize> Arena;   // +0x00
};

template <class Data, class Link, unsigned int BlockSize>
AStarNode<Data, Link>* AStarNodeHeap<Data, Link, BlockSize>::AllocateNode()
{
    AStarNode<Data, Link>* pNew = (AStarNode<Data, Link>*)Arena.Reserve();
    if (pNew)
        return new (pNew) AStarNode<Data, Link>;
    return 0;
}

// The engine reaches both entry points; keeping them used emits their bodies.
AStarNode<ParentSpaceNode, TeleportLink>* AllocFromHeap(AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>& rHeap)
{
    return rHeap.AllocateNode();
}
}   // namespace f4m_14077efe0
