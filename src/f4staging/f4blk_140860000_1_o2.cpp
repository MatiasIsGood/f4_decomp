// src/f4staging/f4blk_140860000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1408610d0
namespace f4m_1408610d0 {
struct Ref_1408610d0 {
    char pad[8];
    long refCount;
};

struct DstWrap_1408592b0 {
    void* table;
};

struct SrcTable_1408592b0 {
    void ScatterTable_CopyTo_1408592b0(DstWrap_1408592b0* dst);
    uint32_t pad0;
    uint32_t count;
    uint32_t free;
};


struct Obj_1408610d0 {
    uint64_t a, b, c;
    Ref_1408610d0* r18;
    Ref_1408610d0* r20;
    uint64_t table;
    SrcTable_1408592b0 src;
};

void FUN_14085cfa0(void* sub, uint32_t n);

Obj_1408610d0* FUN_1408610d0(Obj_1408610d0* self, const Obj_1408610d0* other) {
    self->a = other->a;
    self->b = other->b;
    self->c = other->c;
    self->r18 = other->r18;
    Ref_1408610d0* p = other->r18;
    if (p)
        _InterlockedIncrement(&p->refCount);
    self->r18 = p;
    self->r20 = other->r20;
    Ref_1408610d0* q = other->r20;
    if (q)
        _InterlockedIncrement(&q->refCount);
    SrcTable_1408592b0* src = (SrcTable_1408592b0*)&other->src;
    uint64_t* dst = &self->table;
    self->r20 = q;
    FUN_14085cfa0(dst + 1, src->count - src->free);
    DstWrap_1408592b0 wrap;
    wrap.table = dst;
    src->ScatterTable_CopyTo_1408592b0(&wrap);
    return self;
}
}   // namespace f4m_1408610d0

// @f4 0x140861280
namespace f4m_140861280 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140861280(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140861280

// @f4 0x1408613a0
namespace f4m_1408613a0 {
struct EdgeHandle {
    uint64_t value;
};

struct EdgeStorage {
    uint32_t capacityAndFlags;
    union {
        EdgeHandle* allocatedEdges;
        EdgeHandle inlineEdges[3];
    };

    EdgeHandle* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEdges : allocatedEdges;
    }
};

void FUN_141b11be0(EdgeStorage*);
void FUN_141b10fc0(uint32_t*);

struct EdgeArray {
    EdgeStorage storage;
    uint32_t count;

    void Destroy()
    {
        if (storage.Data()) {
            FUN_141b11be0(&storage);
            count = 0;
        }
        FUN_141b10fc0(&count);
    }
};

struct OpenSet {
    uint64_t queueState[8];
};

struct SearchNodes {
    uint64_t nodeState[29];
};

struct NavmeshSearch {
    const void* dispatch;
    uint64_t searchState;
    OpenSet open;
    SearchNodes nodes;
    EdgeArray edges;

    void FUN_1408613a0();
};

extern const void* DAT_142d090f8[];
void FUN_140861a00(SearchNodes*);
void FUN_140861bd0(OpenSet*);

void NavmeshSearch::FUN_1408613a0()
{
    dispatch = DAT_142d090f8;
    edges.Destroy();
    FUN_140861a00(&nodes);
    return FUN_140861bd0(&open);
}
}   // namespace f4m_1408613a0

// @f4 0x1408616e0
namespace f4m_1408616e0 {
struct BSTTupleFloatBSTTupleUintBool;  // BSTTuple<float,BSTTuple<uint,bool>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<float,BSTTuple<uint,bool>>, BSScrapArrayAllocator>
struct BSTTupleFloatBSTTupleUintBoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1408616e0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatBSTTupleUintBoolArrayScrap::FUN_1408616e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1408616e0

// @f4 0x140861710
namespace f4m_140861710 {
struct BSTTupleCombatNavmeshSearchNodeBSFastNavmeshEdgeHandle;  // BSTTuple<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>, BSScrapArrayAllocator>
struct BSTTupleCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140861710();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleArrayScrap::FUN_140861710()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140861710

// @f4 0x140861740
namespace f4m_140861740 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x18  bytes inline (count after the inline space).
struct SmallArray18  : public BSTSmallArrayHeapAllocator<0x18 >, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_140861740(SmallArray18 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_140861740

// @f4 0x140861780
namespace f4m_140861780 {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140861780();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatBehaviorTreeNodePtrArray::FUN_140861780()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140861780

// @f4 0x1408617c0
namespace f4m_1408617c0 {
struct CombatStaticBlackboardMemberBase;  // CombatStaticBlackboardMemberBase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>
struct CombatStaticBlackboardMemberBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1408617c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatStaticBlackboardMemberBasePtrArray::FUN_1408617c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1408617c0

// @f4 0x140861800
namespace f4m_140861800 {
extern void FUN_141b114b0(void* allocator);
extern void FUN_141b10fc0(BSTArrayBase* base);
// src: reasoned name; releases an array's allocator and destroys its count base.
void DestroyIndirectArrayStorage(void* array)
{
    char* state = static_cast<char*>(array);

    if (*reinterpret_cast<void**>(state + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(state + 0x18)->size = 0;
    }
    FUN_141b10fc0(reinterpret_cast<BSTArrayBase*>(state + 0x18));
}
}   // namespace f4m_140861800

// @f4 0x140861830
namespace f4m_140861830 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140861830();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140861830()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140861830

// @f4 0x140861860
namespace f4m_140861860 {
void FUN_1424cae30(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140861860(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_1424cae30((uint64_t)(value1));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140861860

// @f4 0x1408618d0
namespace f4m_1408618d0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_1408618d0(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_1408618d0

// @f4 0x140861910
namespace f4m_140861910 {
struct CombatNavmeshSearchNode;  // CombatNavmeshSearchNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>
struct CombatNavmeshSearchNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140861910();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatNavmeshSearchNodeArray::FUN_140861910()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140861910

// @f4 0x140861950
namespace f4m_140861950 {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140861950();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatProblematicTargets_TargetArray::FUN_140861950()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140861950

// @f4 0x140861a00
namespace f4m_140861a00 {
struct Item14077e820_140861a00
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Block14077e820_140861a00
{
    Item14077e820_140861a00 items[84];
    Block14077e820_140861a00* links[85];
    uint32_t count;
};

struct Pool14077e820_140861a00
{
    uint32_t used;
    uint32_t capacity;
    Block14077e820_140861a00* current;
    Block14077e820_140861a00* freeBlocks;
};

void FUN_140856210(Pool14077e820_140861a00* pool, Block14077e820_140861a00** link, uint32_t* out, bool flag);
void FUN_141b137e0(Pool14077e820_140861a00* pool, Block14077e820_140861a00* block);

void FUN_140861a00(Pool14077e820_140861a00* pool)
{
    Block14077e820_140861a00* block = pool->current;
    if (block)
    {
        uint32_t count = block->count;
        if (count)
        {
            uint32_t out;
            Block14077e820_140861a00** link = block->links;
            uint32_t i = count;
            do
            {
                FUN_140856210(pool, link, &out, true);
                ++link;
            } while (--i);
            FUN_140856210(pool, link, &out, true);
        }
        FUN_141b137e0(pool, block);
        pool->capacity -= 84;
    }
    pool->current = 0;
    Block14077e820_140861a00** head = &pool->freeBlocks;
    Block14077e820_140861a00* next = *head;
    while (next)
    {
        Block14077e820_140861a00* doomed = next;
        next = next->links[0];
        FUN_141b137e0(pool, doomed);
    }
    pool->used = 0;
}
}   // namespace f4m_140861a00

// @f4 0x140861bd0
namespace f4m_140861bd0 {
struct Slot_140861bd0 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12;
};

struct Block_140861bd0 {
    Slot_140861bd0 slots[512];
    Block_140861bd0* next;
};

struct BlockQueue_140861bd0 {
    Block_140861bd0* head;
    Block_140861bd0** tailPtr;
    Block_140861bd0* tail;
    Block_140861bd0* freeList;
    Slot_140861bd0* writeCur;
    Slot_140861bd0* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_140861bd0* blk);
    void FUN_140861bd0();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140861bd0::FUN_140861bd0() {
    while (count != 0) {
        ++readCur;
        Slot_140861bd0* end = reinterpret_cast<Slot_140861bd0*>(&head->next);
        if (readCur >= end) {
            Block_140861bd0* next = *reinterpret_cast<Block_140861bd0**>(end);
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
        Block_140861bd0* next = head->next;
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
        Block_140861bd0* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140861bd0

// @f4 0x140861cf0
namespace f4m_140861cf0 {
struct BehaviorKey;
struct BehaviorValue;

struct BehaviorEntry {
    BehaviorKey* key;
    BehaviorValue* value;
    BehaviorEntry* next;
};

void FUN_140878e40(BehaviorKey** key, BehaviorValue** value);

struct BehaviorTable {
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BehaviorEntry* chainEnd;
    BehaviorEntry inlineEntries[512];
    BehaviorEntry* entries;

    void FUN_140861cf0();
};

void BehaviorTable::FUN_140861cf0()
{
    BehaviorEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_140878e40(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_140861cf0

// @f4 0x140861d80
namespace f4m_140861d80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct Key {
    uint32_t value;
};

struct Entry {
    uint32_t field_00;
    Key key;
    void* item;
};

struct CountPair {
    uint32_t used;
    uint32_t field_08;
};

struct EntryTable {
    uint32_t field_00;
    CountPair counts;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    Entry* entries;
};

void FUN_140878e50(Entry* entry, Key* key);

// Releases every entry's item, frees the entry block and resets the counters.
void FUN_140861d80(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t count = table->counts.used;
        if (count != 0) {
            do {
                --count;
                if (entry->item) {
                    FUN_140878e50(entry, &entry->key);
                    entry->item = 0;
                }
                ++entry;
            } while (count != 0);
        }
        void* memory = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140861d80

// @f4 0x140861ec0
namespace f4m_140861ec0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x18  bytes inline (count after the inline space).
struct SmallArray18  : public BSTSmallArrayHeapAllocator<0x18 >, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_140861ec0(SmallArray18 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_140861ec0

// @f4 0x140861f00
namespace f4m_140861f00 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_140861f00(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_140861f00

// @f4 0x140861fb0
namespace f4m_140861fb0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

// Stand-in for the owned block; its destructor is FUN_1410c7810.
class Block_FUN_1410c7810
{
public:
	~Block_FUN_1410c7810() throw();

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	char data[16];
};

class Owner_140861fb0
{
public:
	void* pad00;
	Block_FUN_1410c7810* block;    // 0x08

	void FUN_140861fb0();
};

void Owner_140861fb0::FUN_140861fb0()
{
	delete block;
}
}   // namespace f4m_140861fb0
