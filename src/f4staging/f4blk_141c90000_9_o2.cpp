// src/f4staging/f4blk_141c90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141c99050
namespace f4m_141c99050 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_14010d0b0(void*, void*, uint32_t);
}
extern void* DAT_1458d0800;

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

uint32_t FUN_141c99050(Group141c9e280* self, uint32_t* value)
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
                    FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, item2, *value);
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
}   // namespace f4m_141c99050

// @f4 0x141c99170
namespace f4m_141c99170 {
extern "C" void* DAT_1458d0800;
extern "C" void FUN_1400ee6d0(void* db, void* handle);

struct ResourceEntry_141c99170 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_141c99170 {
    ResourceEntry_141c99170* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_141c99170 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_141c99170* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_141c99170* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_141c99170*>(localStorage) : heapData;
    }

    uint32_t DrainPending_141c99170();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141c99170
uint32_t QueuedResourceList_141c99170::DrainPending_141c99170() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_141c99170* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                FUN_1400ee6d0(DAT_1458d0800, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_141c99170

// @f4 0x141c99280
namespace f4m_141c99280 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSTextureDB {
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
extern const void* const DAT_142e2ded8[];
extern const void* const DAT_142e2df90[];
// base-class constructor
void FUN_141ca8880(BSQueuedResourceCollection_BSTextureDB* collection);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>
BSQueuedResourceCollection_BSTextureDB* ConstructBSQueuedResourceCollection_BSTextureDB(BSQueuedResourceCollection_BSTextureDB* collection)
{
    FUN_141ca8880(collection);
    collection->vtable = DAT_142e2ded8;
    collection->postFlushNotifyVtable = DAT_142e2df90;
    collection->unk88 = 0x80000000;
    FUN_141b10d00(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_141c99280

// @f4 0x141c992d0
namespace f4m_141c992d0 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_141c992d0(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c992d0

// @f4 0x141c99370
namespace f4m_141c99370 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_141c99370(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c99370

// @f4 0x141c993a0
namespace f4m_141c993a0 {
void FUN_141b6cff0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_141c993a0(void* apArg1)
{
    FUN_141b6cff0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_141c993a0

// @f4 0x141c99400
namespace f4m_141c99400 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_141c99470(void* p);
extern "C" uint8_t DAT_142e2dea0[];

struct _141c99400_Derived;
extern "C" _141c99400_Derived* DAT_1458d0800;

struct _141c99400_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _141c99400_Base0() { FUN_141b6d0f0(this); }
};

struct _141c99400_Base1 {
    uint8_t pad[0x22c80];
    _141c99400_Base1() { FUN_141c99470(this); }
};

struct _141c99400_Base2 {
    uint64_t val;
};

struct _141c99400_Derived : public _141c99400_Base0, public _141c99400_Base1, public _141c99400_Base2 {
    // src: reasoned name
    _141c99400_Derived();
};

_141c99400_Derived::_141c99400_Derived() {
    _141c99400_Base2* b = (_141c99400_Base2*)((char*)this + 0x22d80);
    DAT_1458d0800 = b ? (_141c99400_Derived*)((char*)b - 0x22d80) : 0;
    vtbl = DAT_142e2dea0;
}
}   // namespace f4m_141c99400

// @f4 0x141c99470
namespace f4m_141c99470 {
extern "C" {
void* FUN_141b7db90(uint64_t size);
void* FUN_142936d38(void* dst, int val, uint64_t size);
void FUN_141c99860(void* streamer);
}

namespace BSResource {

struct VolInt_141c99470 {
    volatile uint32_t v;
    explicit VolInt_141c99470(uint32_t x) : v(x) {}
};

struct Queue_141c99470 {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue_141c99470() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache_141c99470 {
    VolInt_141c99470 kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache_141c99470() : kLock(VolInt_141c99470(0).v) {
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

struct Streamer_141c99470 {
    uint8_t raw[0x22500];
    Streamer_141c99470() { FUN_141c99860(this); }
};

struct EntryDBBase_141c99470 {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache_141c99470 kCache;
    uint8_t padA8[0x58];
    Streamer_141c99470 kStreamer;
    Queue_141c99470 aQueues[64];
    uint32_t uiCur;

    EntryDBBase_141c99470();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x141c99470
EntryDBBase_141c99470::EntryDBBase_141c99470()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace f4m_141c99470

// @f4 0x141c99550
namespace f4m_141c99550 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// One 0x18-byte slot.
struct Slot
{
    uint64_t data[3];
};

void FUN_141caebc0(void* base, uint32_t mode);
void FUN_141caeb30(Slot* slot);
void FUN_141b41ca0(FixedString* string);

// Four slots and a name on top of the base part.
struct SlotOwner
{
    uint64_t unknown00;
    uint16_t unknown08[3];
    uint16_t entrySize;  // 0x0e
    void* current;       // 0x10
    Slot slots[4];       // 0x18
    FixedString name;    // 0x78

    SlotOwner* FUN_141c99550();
};

// Constructor: builds the base part, the four slots and the name, then sets the entry size.
SlotOwner* SlotOwner::FUN_141c99550()
{
    FUN_141caebc0(this, 0);
    current = 0;
    Slot* slot = slots;
    for (int i = 3; i >= 0; --i)
    {
        FUN_141caeb30(slot);
        ++slot;
    }
    FUN_141b41ca0(&name);
    entrySize = 0x18;
    return this;
}
}   // namespace f4m_141c99550

// @f4 0x141c995c0
namespace f4m_141c995c0 {
void FUN_141c995e0(void* apThis);

void* FUN_141c995c0(void* apThis)
{
	FUN_141c995e0(apThis);
	return apThis;
}
}   // namespace f4m_141c995c0

// @f4 0x141c995e0
namespace f4m_141c995e0 {
struct _141c995e0_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _141c995e0_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _141c995e0_Ring {
    void* buf[2048];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _141c995e0_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_1400ed230(_141c995e0_Ring* r, _141c995e0_Entry* e);

struct LockFreeEntryMap_141c995e0 {
    _141c995e0_Entry entries[1024];
    _141c995e0_Ring ring1;
    _141c995e0_Ring ring2;

    LockFreeEntryMap_141c995e0();
};

// Initializes the lock-free entry map and enqueues all 1024 free entries.
// src: reasoned name
LockFreeEntryMap_141c995e0::LockFreeEntryMap_141c995e0() {
    for (int i = 0; i < 1024; ++i) {
        FUN_1400ed230(&ring2, &entries[i]);
    }
}
}   // namespace f4m_141c995e0

// @f4 0x141c997c0
namespace f4m_141c997c0 {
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

    Buffers* FUN_141c997c0();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141c997c0()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}
}   // namespace f4m_141c997c0

// @f4 0x141c99800
namespace f4m_141c99800 {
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
struct SlotTable141c99800 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable141c99800();
};

SlotTable141c99800::SlotTable141c99800()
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
}   // namespace f4m_141c99800

// @f4 0x141c999b0
namespace f4m_141c999b0 {
extern "C" void FUN_141b41d70(void* self);

struct Src_141c999b0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
};

struct Dst_141c999b0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
};

extern "C" Dst_141c999b0* FUN_141c999b0(Dst_141c999b0* self, Src_141c999b0* src, Src_141c999b0* src2)
{
    self->unk00 = src2->unk00;
    self->unk04 = src2->unk04;
    self->unk05 = src2->unk05;
    self->unk06 = src2->unk06;
    self->unk07 = src2->unk07;
    self->unk08 = src2->unk08;
    FUN_141b41d70(reinterpret_cast<uint8_t*>(self) + 0x10);
    return self;
}
}   // namespace f4m_141c999b0

// @f4 0x141c99a00
namespace f4m_141c99a00 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_141c99a00(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0xc);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0xc) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0xb);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0xb) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0xa);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value7));
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0x9);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0x8);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    FUN_141b41d70((arg1 + 16), (arg2 + 16));
    return arg1;
}
}   // namespace f4m_141c99a00

// @f4 0x141c99a50
namespace f4m_141c99a50 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void FUN_141b41e40(uint8_t* destination, uint8_t* source);

Object* FUN_141c99a50(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    FUN_141b41e40(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_141c99a50

// @f4 0x141c99aa0
namespace f4m_141c99aa0 {
void FUN_141b41e40(void* apThis, void* apArg);

void** FUN_141c99aa0(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	FUN_141b41e40(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_141c99aa0

// @f4 0x141c99b10
namespace f4m_141c99b10 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void FUN_1400ed720(Member88* member, bool freeBlock) throw();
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
    ~Member88() { FUN_1400ed720(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { FUN_141ca7c70(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner141c99b10 : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner141c99b10();
};

// The members and the base are torn down.
Owner141c99b10::~Owner141c99b10()
{
}
}   // namespace f4m_141c99b10

// @f4 0x141c99b60
namespace f4m_141c99b60 {
void FUN_1400ed720(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141c99b60(void* apArg1)
{
    FUN_1400ed720(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c99b60

// @f4 0x141c99bb0
namespace f4m_141c99bb0 {
void FUN_1400ed720(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141c99bb0(void* apArg1)
{
    FUN_1400ed720(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c99bb0

// @f4 0x141c99be0
namespace f4m_141c99be0 {
extern void* DAT_142e2dea0[];extern void* DAT_1458d0800;
struct Manager;struct Entry{void* field00;void* field08;void* field10;void FUN_141b41e60();};struct Queue{void FUN_141c98d80(Manager**);};struct Member{void FUN_141c9aaf0();};struct Manager{void FUN_141c9b050();};void FUN_141b7dbe0(void*);
// The shared headers do not yet describe this manager's large embedded layout.
struct Object{void* vtable;void FUN_141b6d1a0();void FUN_141c99be0();};
void Object::FUN_141c99be0(){vtable=DAT_142e2dea0;Manager* manager=reinterpret_cast<Manager*>(reinterpret_cast<char*>(this)+0x100);manager->FUN_141c9b050();{Manager* current=manager;for(size_t count=64;count;--count)reinterpret_cast<Queue*>(reinterpret_cast<char*>(manager)+0x22600)->FUN_141c98d80(&current);}DAT_1458d0800=0;Entry* end=reinterpret_cast<Entry*>(reinterpret_cast<char*>(manager)+0x22510);for(int i=1023;i>=0;--i)(--end)->FUN_141b41e60();reinterpret_cast<Member*>(reinterpret_cast<char*>(manager)+0x80)->FUN_141c9aaf0();FUN_141b7dbe0(*reinterpret_cast<void**>(reinterpret_cast<char*>(manager)+0x88));FUN_141b6d1a0();}
}   // namespace f4m_141c99be0

// @f4 0x141c99ca0
namespace f4m_141c99ca0 {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x18];
};

extern "C" void FUN_141c9aaf0(void* object);
extern "C" void FUN_141b7dbe0(void* object);

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080[8];
    void* unknown088;
    uint8_t unknown090[0x1c480];
    BSFixedString strings[0x400];
};

void FUN_141c99ca0(Object* object)
{
    int count = 0x3ff;
    BSFixedString* element = &object->strings[0x400];
    do
    {
        --element;
        element->~BSFixedString();
    } while (--count >= 0);
    FUN_141c9aaf0(&object->unknown080);
    FUN_141b7dbe0(object->unknown088);
}
}   // namespace f4m_141c99ca0

// @f4 0x141c99d80
namespace f4m_141c99d80 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_141c9aaf0(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_141c99d80(NiAVObject* object)
{
    FUN_141c9aaf0(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_141c99d80

// @f4 0x141c99da0
namespace f4m_141c99da0 {
void FUN_141b41e60(void* string);

struct Entry_141c99da0 {
    char name[0x18];
};

struct Table_141c99da0 {
    char unk00[0x1c410];
    Entry_141c99da0 entries[0x400];  // 1c410
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void FUN_141c99da0(Table_141c99da0* table)
{
    int i = 0x3ff;
    Entry_141c99da0* entry = table->entries + 0x400;
    for (; i >= 0; --i) {
        --entry;
        FUN_141b41e60(entry);
    }
}
}   // namespace f4m_141c99da0

// @f4 0x141c99ec0
namespace f4m_141c99ec0 {
// src: PC_PDB_2019 0x141c99ec0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_1400ed720(void* state, bool flag) throw();
void FUN_141b10fc0(void* array) throw();
void FUN_141b6d090(void* subObject) throw();
void FUN_141ca7c70(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { FUN_141ca7c70(this); }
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
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { FUN_141b6d090(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        FUN_1400ed720(this, true);
        FUN_141b10fc0(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141c99ec0
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* FUN_141c99ec0(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_141c99ec0

// @f4 0x141c99f50
namespace f4m_141c99f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c99be0(void*, int);

void* FUN_141c99f50(void* apArg1, int apArg2)
{
    FUN_141c99be0(apArg1, apArg2);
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
}   // namespace f4m_141c99f50

// @f4 0x141c99fb0
namespace f4m_141c99fb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ITextureDB, vtable slot 0 is its scalar deleting destructor)
class ITextureDB
{
public:
	virtual ~ITextureDB() {}

	void* FUN_141c99fb0(unsigned int flags);
};

void* ITextureDB::FUN_141c99fb0(unsigned int flags)
{
	this->ITextureDB::~ITextureDB();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141c99fb0
