// src/f4staging/f4blk_1407b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x1407b3140
namespace f4m_1407b3140 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_1407b3140(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1407b3140

// @f4 0x1407b31a0
namespace f4m_1407b31a0 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_1407b3210(void* p);
extern "C" uint8_t DAT_142d01978[];

struct _1407b31a0_Derived;
extern "C" _1407b31a0_Derived* DAT_145a1cc18;

struct _1407b31a0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1407b31a0_Base0() { FUN_141b6d0f0(this); }
};

struct _1407b31a0_Base1 {
    uint8_t pad[0x23280];
    _1407b31a0_Base1() { FUN_1407b3210(this); }
};

struct _1407b31a0_Base2 {
    uint64_t val;
};

struct _1407b31a0_Derived : public _1407b31a0_Base0, public _1407b31a0_Base1, public _1407b31a0_Base2 {
    // src: reasoned name
    _1407b31a0_Derived();
};

_1407b31a0_Derived::_1407b31a0_Derived() {
    _1407b31a0_Base2* b = (_1407b31a0_Base2*)((char*)this + 0x23380);
    DAT_145a1cc18 = b ? (_1407b31a0_Derived*)((char*)b - 0x23380) : 0;
    vtbl = DAT_142d01978;
}
}   // namespace f4m_1407b31a0

// @f4 0x1407b3210
namespace f4m_1407b3210 {
extern "C" {
void* FUN_141b7db90(uint64_t size);
void* FUN_142936d38(void* dst, int val, uint64_t size);
void FUN_1407b35b0(void* streamer);
}

namespace BSResource {

struct VolInt_1407b3210 {
    volatile uint32_t v;
    explicit VolInt_1407b3210(uint32_t x) : v(x) {}
};

struct Queue_1407b3210 {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue_1407b3210() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache_1407b3210 {
    VolInt_1407b3210 kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache_1407b3210() : kLock(VolInt_1407b3210(0).v) {
        void* tbl = FUN_141b7db90(0x200);
        ppTable = tbl;
        uiCapacity = 0x40;
        uiTombstones = 0;
        uiCount = 0;
        uiMinCap = 0x10;
        uiMaxLoad = 0;
        FUN_142936d38(tbl, 0, 0x200);
    }
};

struct Streamer_1407b3210 {
    uint8_t raw[0x22500];
    Streamer_1407b3210() { FUN_1407b35b0(this); }
};

struct EntryDBBase_1407b3210 {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache_1407b3210 kCache;
    uint8_t padA8[0x58];
    Streamer_1407b3210 kStreamer;
    Queue_1407b3210 aQueues[128];
    uint32_t uiCur;

    EntryDBBase_1407b3210();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x1407b3210
EntryDBBase_1407b3210::EntryDBBase_1407b3210()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace f4m_1407b3210

// @f4 0x1407b3300
namespace f4m_1407b3300 {
void FUN_1407b3320(void* apThis);

void* FUN_1407b3300(void* apThis)
{
	FUN_1407b3320(apThis);
	return apThis;
}
}   // namespace f4m_1407b3300

// @f4 0x1407b3320
namespace f4m_1407b3320 {
struct _1407b3320_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1407b3320_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1407b3320_Ring {
    void* buf[2048];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1407b3320_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_1407b4a40(_1407b3320_Ring* r, _1407b3320_Entry* e);

struct LockFreeEntryMap_1407b3320 {
    _1407b3320_Entry entries[1024];
    _1407b3320_Ring ring1;
    _1407b3320_Ring ring2;

    LockFreeEntryMap_1407b3320();
};

// Initializes the lock-free entry map and enqueues all 1024 free entries.
// src: reasoned name
LockFreeEntryMap_1407b3320::LockFreeEntryMap_1407b3320() {
    for (int i = 0; i < 1024; ++i) {
        FUN_1407b4a40(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1407b3320

// @f4 0x1407b3500
namespace f4m_1407b3500 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* FUN_1407b3500();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_1407b3500()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}
}   // namespace f4m_1407b3500

// @f4 0x1407b3540
namespace f4m_1407b3540 {
void* FUN_141b7db90(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable1407b3540 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable1407b3540();
};

SlotTable1407b3540::SlotTable1407b3540()
    : counter(CounterInit(0))
{
    slots = (void**)FUN_141b7db90(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_1407b3540

// @f4 0x1407b35b0
namespace f4m_1407b35b0 {
extern char DAT_143749110;
void* FUN_142936d38(void* dst, int value, size_t size);

struct LockFreeEntryMap_1407b3320
{
    LockFreeEntryMap_1407b3320() throw();
    char data[0x18400];
};

struct Slot_FUN_141b41ca0
{
    Slot_FUN_141b41ca0() throw();
    uint64_t data;
};

struct Bucket_1407b35b0
{
    Bucket_1407b35b0() throw() : head(0), count(0) {}

    void* head;             // 0x00
    int count;              // 0x08
    Slot_FUN_141b41ca0 slot;    // 0x10
};

struct Head_1407b35b0
{
    Head_1407b35b0() throw() : value(0) {}
    int value;
    char pad[0x3c];
};

struct Cursor_1407b35b0
{
    Cursor_1407b35b0() throw() : first(-1), second(-1) {}
    int64_t first;
    int64_t second;
};

struct Counters_1407b35b0
{
    Counters_1407b35b0() throw() : a(0), b(0), c(0), d(0), e(0), f(0), g(0) {}
    int64_t a, b, c, d, e, f;
    int g;
};

struct Tail_1407b35b0
{
        int64_t a;
    int64_t b;
    char* c;
    int d;
};

struct EntryTable_1407b35b0
{
    EntryTable_1407b35b0() throw();

    char table[0x4000];                                 // 0x0000
    LockFreeEntryMap_1407b3320 map;                     // 0x4000
    Bucket_1407b35b0 buckets[0x400];                    // 0x1c400
    Head_1407b35b0 head;                                // 0x22400
    Cursor_1407b35b0 cursor;                            // 0x22440
    Counters_1407b35b0 counters;                        // 0x22450
    Tail_1407b35b0 tail;
};

EntryTable_1407b35b0::EntryTable_1407b35b0() throw()
{
    tail.a = 0;
    tail.c = &DAT_143749110;
    tail.b = 0;
    tail.d = 0;
    cursor.first = 0;
    cursor.second = 0;
    FUN_142936d38(this, 0, 0x4000);
}
}   // namespace f4m_1407b35b0

// @f4 0x1407b36a0
namespace f4m_1407b36a0 {
uint64_t FUN_141b41d70(uint64_t);

uint64_t FUN_1407b36a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 16) - 0x8) = value3;
    FUN_141b41d70((arg1 + 16));
    return arg1;
}
}   // namespace f4m_1407b36a0

// @f4 0x1407b36d0
namespace f4m_1407b36d0 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_1407b36d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>((arg2 + 16) - 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 16) - 0x8) = value3;
    FUN_141b41d70((arg1 + 16), (arg2 + 16));
    return arg1;
}
}   // namespace f4m_1407b36d0

// @f4 0x1407b3700
namespace f4m_1407b3700 {
void FUN_141b41ca0(void*);

void* FUN_1407b3700(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    FUN_141b41ca0((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1407b3700

// @f4 0x1407b37b0
namespace f4m_1407b37b0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BGSDistantTreeBlock {
// The distant trees of one kind in a block.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class TreeGroup {
public:
    TreeGroup();

    void* tree;
    BSTArray instances;
};

// src: modding community (Buffout 4 PDB)
TreeGroup::TreeGroup() : tree(0)
{
}
}
}   // namespace f4m_1407b37b0

// @f4 0x1407b3850
namespace f4m_1407b3850 {
struct BGSDistantTreeBlock_TreeGroup;  // BGSDistantTreeBlock::TreeGroup
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDistantTreeBlock::TreeGroup*, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_TreeGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407b3850();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDistantTreeBlock_TreeGroupPtrArray::FUN_1407b3850()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407b3850

// @f4 0x1407b3890
namespace f4m_1407b3890 {
struct BGSDistantTreeBlock_InstanceData;  // BGSDistantTreeBlock::InstanceData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407b3890();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDistantTreeBlock_InstanceDataArray::FUN_1407b3890()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407b3890

// @f4 0x1407b38d0
namespace f4m_1407b38d0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class RefCounted_1407b38d0
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long count;
};

struct Entry_1407b38d0
{
    char pad[0x20];
    RefCounted_1407b38d0* object;
    ~Entry_1407b38d0() throw()
    {
        RefCounted_1407b38d0* p = object;
        if (p && AtomicDecrement(&p->count) == 0)
            p->DeleteThis();
    }
};

class EntryArray_FUN_1407b38d0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~EntryArray_FUN_1407b38d0() throw();
};

EntryArray_FUN_1407b38d0::~EntryArray_FUN_1407b38d0() throw()
{
    if (data)
    {
        uint32_t n = size;
        if (n != 0)
        {
            Entry_1407b38d0* e = (Entry_1407b38d0*)data;
            uint64_t i = n;
            do {
                e->~Entry_1407b38d0();
                ++e;
                --i;
            } while (i != 0);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1407b38d0

// @f4 0x1407b39b0
namespace f4m_1407b39b0 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);
void FUN_141b13890(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void FUN_1407b39b0(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        FUN_141b138c0(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    FUN_141b13890(queue);
}
}   // namespace f4m_1407b39b0

// @f4 0x1407b3af0
namespace f4m_1407b3af0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1407b5ff0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1407b3af0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1407b5ff0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1407b3af0

// @f4 0x1407b3bb0
namespace f4m_1407b3bb0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1407b6000(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1407b3bb0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1407b6000(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1407b3bb0

// @f4 0x1407b3d10
namespace f4m_1407b3d10 {
extern void* DAT_142d01978[];extern void* DAT_145a1cc18;
struct Manager;struct Entry{void* field00;void* field08;void* field10;void FUN_141b41e60();};struct Queue{void FUN_1407b2310(Manager**);};struct Member{void FUN_1407b5060();};struct Manager{void FUN_1407b5560();};void FUN_141b7dbe0(void*);
// The shared headers do not yet describe this manager's large embedded layout.
struct Object{void* vtable;void FUN_141b6d1a0();void FUN_1407b3d10();};
void Object::FUN_1407b3d10(){vtable=DAT_142d01978;Manager* manager=reinterpret_cast<Manager*>(reinterpret_cast<char*>(this)+0x100);manager->FUN_1407b5560();{Manager* current=manager;for(size_t count=128;count;--count)reinterpret_cast<Queue*>(reinterpret_cast<char*>(manager)+0x22600)->FUN_1407b2310(&current);}DAT_145a1cc18=0;Entry* end=reinterpret_cast<Entry*>(reinterpret_cast<char*>(manager)+0x22510);for(int i=1023;i>=0;--i)(--end)->FUN_141b41e60();reinterpret_cast<Member*>(reinterpret_cast<char*>(manager)+0x80)->FUN_1407b5060();FUN_141b7dbe0(*reinterpret_cast<void**>(reinterpret_cast<char*>(manager)+0x88));FUN_141b6d1a0();}
}   // namespace f4m_1407b3d10

// @f4 0x1407b3dd0
namespace f4m_1407b3dd0 {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x18];
};

extern "C" void FUN_1407b5060(void* object);
extern "C" void FUN_141b7dbe0(void* object);

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080[8];
    void* unknown088;
    uint8_t unknown090[0x1c480];
    BSFixedString strings[0x400];
};

void FUN_1407b3dd0(Object* object)
{
    int count = 0x3ff;
    BSFixedString* element = &object->strings[0x400];
    do
    {
        --element;
        element->~BSFixedString();
    } while (--count >= 0);
    FUN_1407b5060(&object->unknown080);
    FUN_141b7dbe0(object->unknown088);
}
}   // namespace f4m_1407b3dd0

// @f4 0x1407b3e80
namespace f4m_1407b3e80 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_1407b5060(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_1407b3e80(NiAVObject* object)
{
    FUN_1407b5060(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_1407b3e80

// @f4 0x1407b3ea0
namespace f4m_1407b3ea0 {
struct EntryNode_1407b3ea0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407b3ea0* apEntry);
extern "C" void FUN_14010b470(void* apQueue, EntryNode_1407b3ea0* apEntry);

struct QueueSlot_1407b3ea0 {
    EntryNode_1407b3ea0* pHead;
    EntryNode_1407b3ea0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407b3ea0* apEntry) {
        FUN_14010b470(this, apEntry);
    }
};

struct BucketQueue_1407b3ea0 {
    QueueSlot_1407b3ea0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407b3ea0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407b3ea0 {
    uint64_t aHeader[17632];
    BucketQueue_1407b3ea0 ReleaseQueue;
};

extern "C" EntryDBMgr_1407b3ea0* DAT_145a1cc18;

struct RHandle_1407b3ea0 {
    EntryNode_1407b3ea0* pEntry;
    ~RHandle_1407b3ea0();
};

// src: PC_PDB_2019 0x1407b3ea0
RHandle_1407b3ea0::~RHandle_1407b3ea0() {
    EntryNode_1407b3ea0* entry = pEntry;
    if (entry) {
        EntryDBMgr_1407b3ea0* db = DAT_145a1cc18;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1407b3ea0

// @f4 0x1407b3f00
namespace f4m_1407b3f00 {
struct BSFixedString
{
    uint8_t unknown000[0x18];
};

void FUN_141b41e60(BSFixedString* object);

struct Object
{
    uint8_t unknown000[0x1c410];
    BSFixedString strings[0x400];
};

void FUN_1407b3f00(Object* object)
{
    int count = 0x3ff;
    BSFixedString* element = &object->strings[0x400];
    do
    {
        --element;
        FUN_141b41e60(element);
    } while (--count >= 0);
}
}   // namespace f4m_1407b3f00

// @f4 0x1407b3f60
namespace f4m_1407b3f60 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class RefCounted_1407b3f60
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    volatile long count;
};

class Array_1407b3f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_1407b3f60() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1407b3f60
{
public:
    void FUN_1407b3f60() throw();

    RefCounted_1407b3f60* object;
    Array_1407b3f60 array;
};

void Holder_1407b3f60::FUN_1407b3f60() throw()
{
    array.~Array_1407b3f60();
    RefCounted_1407b3f60* p = object;
    if (p && AtomicDecrement(&p->count) == 0)
        p->DeleteThis();
}
}   // namespace f4m_1407b3f60

// @f4 0x1407b3fe0
namespace f4m_1407b3fe0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1407b3fe0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1407b3fe0
