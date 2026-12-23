// src/f4staging/f4blk_141c90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141c9e190
namespace f4m_141c9e190 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_140cc0490(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_141c9e190(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_140cc0490(sink->target, node, index);
    }
}
}   // namespace f4m_141c9e190

// @f4 0x141c9e280
namespace f4m_141c9e280 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_14010ced0(void*, void*, uint32_t);
}
extern void* DAT_1458cf070;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_141c9e280(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_14010ced0((char*)DAT_1458cf070 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_141c9e280

// @f4 0x141c9e3a0
namespace f4m_141c9e3a0 {
extern "C" void* DAT_1458cf070;
extern "C" void FUN_140109b50(void* db, void* handle);

struct ResourceEntry_141c9e3a0 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_141c9e3a0 {
    ResourceEntry_141c9e3a0* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_141c9e3a0 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_141c9e3a0* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_141c9e3a0* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_141c9e3a0*>(localStorage) : heapData;
    }

    uint32_t DrainPending_141c9e3a0();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141c9e3a0
uint32_t QueuedResourceList_141c9e3a0::DrainPending_141c9e3a0() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_141c9e3a0* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                FUN_140109b50(DAT_1458cf070, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_141c9e3a0

// @f4 0x141c9e550
namespace f4m_141c9e550 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSMaterialDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const DAT_142e2e158[];
extern const void* const DAT_142e2e210[];
// base-class constructor
void FUN_141ca8880(BSQueuedResourceCollection_BSMaterialDB* collection);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>
BSQueuedResourceCollection_BSMaterialDB* ConstructBSQueuedResourceCollection_BSMaterialDB(BSQueuedResourceCollection_BSMaterialDB* collection)
{
    FUN_141ca8880(collection);
    collection->vtable = DAT_142e2e158;
    collection->postFlushNotifyVtable = DAT_142e2e210;
    collection->unk88 = 0x80000000;
    FUN_141b10d00(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_141c9e550

// @f4 0x141c9e5a0
namespace f4m_141c9e5a0 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_141c9e5a0(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c9e5a0

// @f4 0x141c9e5d0
namespace f4m_141c9e5d0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_141c9e5d0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141c9e5d0

// @f4 0x141c9e680
namespace f4m_141c9e680 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_141c9e680(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c9e680

// @f4 0x141c9e6b0
namespace f4m_141c9e6b0 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_141c9e6b0(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_141c9e6b0

// @f4 0x141c9e710
namespace f4m_141c9e710 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_141c9e780(void* p);
extern "C" uint8_t DAT_142e2e118[];

struct _141c9e710_Derived;
extern "C" _141c9e710_Derived* DAT_1458cf070;

struct _141c9e710_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _141c9e710_Base0() { FUN_141b6d0f0(this); }
};

struct _141c9e710_Base1 {
    uint8_t pad[0x100980];
    _141c9e710_Base1() { FUN_141c9e780(this); }
};

struct _141c9e710_Base2 {
    uint64_t val;
};

struct _141c9e710_Derived : public _141c9e710_Base0, public _141c9e710_Base1, public _141c9e710_Base2 {
    // src: reasoned name
    _141c9e710_Derived();
};

_141c9e710_Derived::_141c9e710_Derived() {
    _141c9e710_Base2* b = (_141c9e710_Base2*)((char*)this + 0x100a80);
    DAT_1458cf070 = b ? (_141c9e710_Derived*)((char*)b - 0x100a80) : 0;
    vtbl = DAT_142e2e118;
}
}   // namespace f4m_141c9e710

// @f4 0x141c9e780
namespace f4m_141c9e780 {
namespace BSMaterialDB
{
    struct DBTraits
    {
    };
}

namespace BSResource
{
    template <typename Traits, typename DB>
    struct EntryDBTraits
    {
    };

    template <typename Traits>
    class EntryDB
    {
    };

    struct ZeroHolder
    {
        volatile uint32_t value;
    };

    struct EntryBucketNode
    {
        uint32_t count;
        char pad04[4];
        void* pHead;
        void* pTail;
    };

    template <typename Traits>
    struct EntryDBBase
    {
        void* pRootLocation;                    // 0x000
        uint32_t resourcePriority;              // 0x008
        uint8_t allowDeadLoadSkipping;          // 0x00c
        char pad00d[0x080 - 0x00d];
        volatile uint32_t ctrlValue;            // 0x080
        char pad084[4];
        void* ppTable;                          // 0x088
        uint32_t tableSize;                     // 0x090
        uint32_t tombstoneCount;                // 0x094
        uint32_t active;                        // 0x098
        uint32_t maxActive;                     // 0x09c
        uint32_t misses;                        // 0x0a0
        char pad0a4[0x100 - 0x0a4];
        char streamer[0x100600 - 0x100];        // 0x100
        EntryBucketNode buckets[32];            // 0x100600
        volatile uint32_t step;                 // 0x100900

    protected:
        EntryDBBase();
    };
}

extern "C" void* FUN_141b7db90(uint32_t size);
extern "C" void FUN_141c9eb00(void* self);
extern "C" void FUN_142936d38(void* dst, int value, uint32_t size);

// src: PC_PDB_2019 0x141c9e780
BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> > >::EntryDBBase()
{
    resourcePriority = 8;
    pRootLocation = nullptr;
    allowDeadLoadSkipping = 0;

    BSResource::ZeroHolder zero = { 0 };
    ctrlValue = zero.value;
    (void)ctrlValue;

    void* allocated = FUN_141b7db90(0x200);
    tableSize = 0x40;
    tombstoneCount = 0;
    active = 0;
    ppTable = allocated;
    maxActive = 0x10;
    misses = 0;
    FUN_142936d38(allocated, 0, 0x200);

    FUN_141c9eb00(streamer);

    int i = 31;
    void** pHead = &buckets[0].pHead;
    do
    {
        ((uint32_t*)pHead)[-2] = 0;
        *pHead = nullptr;
        pHead[1] = pHead;
        pHead += 3;
    } while (--i >= 0);
    step = 0;
}
}   // namespace f4m_141c9e780

// @f4 0x141c9e860
namespace f4m_141c9e860 {
void FUN_141c9e880(void* apThis);

void* FUN_141c9e860(void* apThis)
{
	FUN_141c9e880(apThis);
	return apThis;
}
}   // namespace f4m_141c9e860

// @f4 0x141c9e880
namespace f4m_141c9e880 {
struct _141c9e880_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _141c9e880_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _141c9e880_Ring {
    void* buf[16384];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _141c9e880_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_140109260(_141c9e880_Ring* r, _141c9e880_Entry* e);

struct LockFreeEntryMap_141c9e880 {
    _141c9e880_Entry entries[8192];
    _141c9e880_Ring ring1;
    _141c9e880_Ring ring2;

    LockFreeEntryMap_141c9e880();
};

// Initializes the lock-free entry map and enqueues all 8192 free entries.
// src: reasoned name
LockFreeEntryMap_141c9e880::LockFreeEntryMap_141c9e880() {
    for (int i = 0; i < 8192; ++i) {
        FUN_140109260(&ring2, &entries[i]);
    }
}
}   // namespace f4m_141c9e880

// @f4 0x141c9ea60
namespace f4m_141c9ea60 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x20000];
    uint32_t count20000;
    char unknown20004[0x7c];
    uint32_t count20080;
    char unknown20084[0x7c];
    uint32_t count20100;
    char unknown20104[0x7c];
    uint32_t count20180;

    Buffers* FUN_141c9ea60();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141c9ea60()
{
    memset(data, 0, sizeof(data));
    count20000 = 0;
    count20100 = 0;
    count20080 = 0;
    count20180 = 0;
    return this;
}
}   // namespace f4m_141c9ea60

// @f4 0x141c9eaa0
namespace f4m_141c9eaa0 {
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
struct SlotTable141c9eaa0 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable141c9eaa0();
};

SlotTable141c9eaa0::SlotTable141c9eaa0()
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
}   // namespace f4m_141c9eaa0

// @f4 0x141c9eb00
namespace f4m_141c9eb00 {
extern const uint32_t DAT_14384d894;    // the 0xDEADBEEF end-of-chain sentinel

struct Value_FUN_141b41ca0
{
    Value_FUN_141b41ca0();
    uint64_t value;
};

struct Block_FUN_141c9e880
{
    Block_FUN_141c9e880();
    char data[0xc0400];
};

// One slot of the slot table: an in-use flag and its value.
struct Slot_141c9eb00
{
    Slot_141c9eb00() : used(0) {}

    uint8_t used;
    Value_FUN_141b41ca0 value;  // 0x08
};

// A pair of indices (-1 when empty) and six pointers.
struct Range_141c9eb00
{
    Range_141c9eb00() : first(-1), last(-1), p10(0), p18(0), p20(0), p28(0), p30(0), p38(0) {}

    int64_t first;
    int64_t last;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
};

// A chained hash table header; its owner points it at the shared sentinel.
struct Table_141c9eb00
{
    Table_141c9eb00() : size(0), free(0), entries(0), capacity(0) {}

    uint32_t size;
    void* free;                 // 0x08
    void* entries;              // 0x10
    const uint32_t* sentinel;   // 0x18
    uint32_t capacity;          // 0x20
};

class Pool_FUN_141c9eb00
{
public:
    Pool_FUN_141c9eb00();

    char buffer[0x20000];
    Block_FUN_141c9e880 block;      // 0x20000
    Slot_141c9eb00 slots[0x2000];   // 0xe0400
    uint32_t count;                 // 0x100400
    char pad100404[0x100440 - 0x100404];
    Range_141c9eb00 range;          // 0x100440
    Table_141c9eb00 table;          // 0x100480
};

Pool_FUN_141c9eb00::Pool_FUN_141c9eb00() : count(0)
{
    table.sentinel = &DAT_14384d894;
    range.first = 0;
    range.last = 0;
    memset(buffer, 0, sizeof(buffer));
}
}   // namespace f4m_141c9eb00

// @f4 0x141c9ec00
namespace f4m_141c9ec00 {
void FUN_141b41d70(void* string, void* other);

struct Entry_141c9ec00 {
    unsigned char flag;  // 00
    char unk01[7];
    char name[8];        // 08
};

// src: reasoned; sets the flag from *flag and copies the name; returns the entry. Name unknown.
Entry_141c9ec00* FUN_141c9ec00(Entry_141c9ec00* entry, void* name, const unsigned char* flag)
{
    entry->flag = *flag;
    FUN_141b41d70(entry->name, name);
    return entry;
}
}   // namespace f4m_141c9ec00

// @f4 0x141c9ec30
namespace f4m_141c9ec30 {
struct RefPtr {
    void* pointee;
};

void FUN_141b41d70(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* FUN_141c9ec30(FlaggedHolder* self, const FlaggedHolder* rhs)
{
    self->flag = rhs->flag;
    FUN_141b41d70(&self->ref, &rhs->ref);
    return self;
}
}   // namespace f4m_141c9ec30

// @f4 0x141c9ec60
namespace f4m_141c9ec60 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void FUN_141b41e40(uint8_t* destination, uint8_t* source);

Object* FUN_141c9ec60(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    FUN_141b41e40(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_141c9ec60

// @f4 0x141c9ecb0
namespace f4m_141c9ecb0 {
void FUN_141b41e40(void* apThis, void* apArg);

void** FUN_141c9ecb0(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	FUN_141b41e40(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_141c9ecb0

// @f4 0x141c9ed40
namespace f4m_141c9ed40 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void FUN_141c9fe60(Member88* member, bool freeBlock) throw();
void FUN_141b10fc0(ArrayCount* count) throw();
void FUN_141b6d090(Member60* member) throw();
void FUN_141ca7c70(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { FUN_141b6d090(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { FUN_141b10fc0(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { FUN_141c9fe60(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { FUN_141ca7c70(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner141c9ed40 : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner141c9ed40();
};

// The members and the base are torn down.
Owner141c9ed40::~Owner141c9ed40()
{
}
}   // namespace f4m_141c9ed40

// @f4 0x141c9ed90
namespace f4m_141c9ed90 {
void FUN_141c9fe60(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141c9ed90(void* apArg1)
{
    FUN_141c9fe60(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c9ed90

// @f4 0x141c9edb0
namespace f4m_141c9edb0 {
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

void FUN_141c9edb0(BlockQueue* queue)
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
}   // namespace f4m_141c9edb0

// @f4 0x141c9ef00
namespace f4m_141c9ef00 {
void FUN_141c9fe60(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141c9ef00(void* apArg1)
{
    FUN_141c9fe60(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c9ef00

// @f4 0x141c9ef30
namespace f4m_141c9ef30 {
// src: RTTI identifies BSResource::EntryDB<BSMaterialDB::DBTraits>; BSFixedString destructor is in official symbols.
// Reference: FNV hkfreelistallocator.cpp reverse destruction. This is a sparse ABI view; large tail offsets are measured from the target, not filler arrays.
class BSFixedString {void* value;public:~BSFixedString();};
struct StringEntry {BSFixedString name;unsigned __int64 field8;};
struct Pool;
struct Drain {void FUN_141c9e190(Pool**);};
struct Embedded {void* field0;void FUN_141ca00c0();};
struct Pool {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
Embedded field80;void* allocation;
void FUN_141ca0720();
Drain& Drains(){return *reinterpret_cast<Drain*>(reinterpret_cast<char*>(this)+0x100600);}
StringEntry* StringEnd(){return reinterpret_cast<StringEntry*>(reinterpret_cast<char*>(this)+0x100508);}
};
void FUN_141b7dbe0(void*);void FUN_141b6d1a0(void*);
extern void* DAT_1458cf070;
extern const unsigned char DAT_142e2e118[];
namespace BSMaterialDB {struct DBTraits;}
namespace BSResource {template<class Traits>struct EntryDB {const void* vtable;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
Pool pool;~EntryDB();};}
template<>BSResource::EntryDB<BSMaterialDB::DBTraits>::~EntryDB(){vtable=DAT_142e2e118;{Pool* current=&pool;current->FUN_141ca0720();Pool* context=current;for(unsigned __int64 i=32;i;--i)current->Drains().FUN_141c9e190(&context);DAT_1458cf070=0;StringEntry* end=current->StringEnd();for(int i=8191;i>=0;--i)(--end)->name.~BSFixedString();current->field80.FUN_141ca00c0();FUN_141b7dbe0(current->allocation);}FUN_141b6d1a0(this);}
}   // namespace f4m_141c9ef30

// @f4 0x141c9eff0
namespace f4m_141c9eff0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141ca00c0(void* self);
extern "C" void FUN_141b7dbe0(void* self);

struct Cls_141c9eff0 {
    uint8_t unk00[0x80];
    uint8_t unk80[8];
    void* unk88;
};

extern "C" void FUN_141c9eff0(Cls_141c9eff0* self)
{
    int edi = 0x1fff;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x100508;
    do {
        rbx -= 0x10;
        FUN_141b41e60(rbx);
        --edi;
    } while (edi >= 0);
    FUN_141ca00c0(reinterpret_cast<uint8_t*>(self) + 0x80);
    void* rcx = self->unk88;
    FUN_141b7dbe0(rcx);
}
}   // namespace f4m_141c9eff0
