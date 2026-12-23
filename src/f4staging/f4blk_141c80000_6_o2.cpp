// src/f4staging/f4blk_141c80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141c860c0
namespace f4m_141c860c0 {
struct Arg;
void FUN_141c85a70(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_141c860c0(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_141c85a70(a, b, c, d, false);
}
}   // namespace f4m_141c860c0

// @f4 0x141c860e0
namespace f4m_141c860e0 {
namespace BSResource {

// Calls aFunc once per comma-separated name; leading tabs and spaces of each name are skipped.
template <class F>
void TraverseNameTextList(const char* apNameTextList, F& aFunc);

// src: PC_PDB_2019 0x141c860e0
template <>
void TraverseNameTextList<void(const char*)>(const char* apNameTextList, void (&aFunc)(const char*))
{
    enum State {
        STATE_SKIP_SPACE,
        STATE_READ_NAME,
        STATE_DONE
    };

    char name[260];
    char* pName = nullptr;
    int iChar = 0;
    State eState = STATE_SKIP_SPACE;
    while (eState != STATE_DONE) {
        switch (eState) {
        case STATE_SKIP_SPACE:
            iChar = *apNameTextList++;
            switch (iChar) {
            case 0:
                eState = STATE_DONE;
                break;
            case '\t':
            case ' ':
                break;
            default:
                eState = STATE_READ_NAME;
                pName = name;
                break;
            }
            break;
        case STATE_READ_NAME:
            switch (iChar) {
            case 0:
                *pName = '\0';
                aFunc(name);
                eState = STATE_DONE;
                break;
            case ',':
                *pName = '\0';
                aFunc(name);
                eState = STATE_SKIP_SPACE;
                break;
            default:
                *pName++ = static_cast<char>(iChar);
                iChar = *apNameTextList++;
                break;
            }
            break;
        }
    }
}

} // namespace BSResource
}   // namespace f4m_141c860e0

// @f4 0x141c861b0
namespace f4m_141c861b0 {
// src: reasoned name
struct Owner;

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool FUN_141b59db0(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState141c861b0 {
    Block* block;
    void* cursor;
    WalkState141c861b0() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker141c861b0 {
    Owner* owner;
    WalkState141c861b0 state;
    uint32_t index;
    uint32_t count;

    BlockWalker141c861b0(Owner* owner);
};

BlockWalker141c861b0::BlockWalker141c861b0(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t isNew = 0;
    bool found = FUN_141b59db0(this->owner, &first, &state.cursor, &isNew);
    state.block = first;
    if (isNew)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace f4m_141c861b0

// @f4 0x141c86220
namespace f4m_141c86220 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSStaticTriShapeDB {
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
extern const void* const DAT_142e2dac8[];
extern const void* const DAT_142e2db80[];
// base-class constructor
void FUN_141ca8880(BSQueuedResourceCollection_BSStaticTriShapeDB* collection);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>
BSQueuedResourceCollection_BSStaticTriShapeDB* ConstructBSQueuedResourceCollection_BSStaticTriShapeDB(BSQueuedResourceCollection_BSStaticTriShapeDB* collection)
{
    FUN_141ca8880(collection);
    collection->vtable = DAT_142e2dac8;
    collection->postFlushNotifyVtable = DAT_142e2db80;
    collection->unk88 = 0x80000000;
    FUN_141b10d00(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_141c86220

// @f4 0x141c86270
namespace f4m_141c86270 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141c86270(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141c86270

// @f4 0x141c86290
namespace f4m_141c86290 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_141c86290(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c86290

// @f4 0x141c862e0
namespace f4m_141c862e0 {
struct Block141c862e0 {
    char unk000[0x320];
    void* next;
    char unk328[0x3c8 - 0x328];
    uint32_t count;
};

struct BlockPool141c862e0;
Block141c862e0* FUN_141b13790(BlockPool141c862e0* pool, uint32_t size);

struct BlockPool141c862e0 {
    BlockPool141c862e0() : used(0), blockShift(0x14), head(0), freeList(0)
    {
        Block141c862e0* block = FUN_141b13790(this, 0x400);
        block->count = 0;
        block->next = 0;
        head = block;
    }

    uint32_t used;
    uint32_t blockShift;
    Block141c862e0* head;
    Block141c862e0* freeList;
};

class PoolOwner141c862e0 {
public:
    PoolOwner141c862e0();

    void* unk00;
    BlockPool141c862e0 pool;
};

// src: reasoned name (sets up the block pool and allocates its first block)
PoolOwner141c862e0::PoolOwner141c862e0()
{
}
}   // namespace f4m_141c862e0

// @f4 0x141c86340
namespace f4m_141c86340 {
uint64_t FUN_141b13790(uint64_t, uint32_t);

uint64_t FUN_141c86340(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0x14;
    const uint64_t callResult1 = FUN_141b13790(arg1, 0x400);
    *reinterpret_cast<uint32_t*>(callResult1 + 0x3c8) = 0;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x320) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
    return arg1;
}
}   // namespace f4m_141c86340

// @f4 0x141c86390
namespace f4m_141c86390 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141C86390 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141C86390();
};

// Starts unlocked with empty lists.
LockedLists141C86390::LockedLists141C86390() : flag(false)
{
}
}   // namespace f4m_141c86390

// @f4 0x141c86400
namespace f4m_141c86400 {
struct Block141c86400 {
    char unk000[0x320];
    void* next;
    char unk328[0x3c8 - 0x328];
    uint32_t count;
};

struct BlockPool141c86400;
Block141c86400* FUN_141b13790(BlockPool141c86400* pool, uint32_t size);

struct BlockPool141c86400 {
    BlockPool141c86400() : used(0), blockShift(0x14), head(0), freeList(0)
    {
        Block141c86400* block = FUN_141b13790(this, 0x400);
        block->count = 0;
        block->next = 0;
        head = block;
    }

    uint32_t used;
    uint32_t blockShift;
    Block141c86400* head;
    Block141c86400* freeList;
};

class PoolOwner141c86400 {
public:
    PoolOwner141c86400();

    void* unk00;
    BlockPool141c86400 pool;
};

// src: reasoned name (sets up the block pool and allocates its first block)
PoolOwner141c86400::PoolOwner141c86400()
{
}
}   // namespace f4m_141c86400

// @f4 0x141c86480
namespace f4m_141c86480 {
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

void* FUN_141c86480(void* apArg1)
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
}   // namespace f4m_141c86480

// @f4 0x141c865a0
namespace f4m_141c865a0 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_141c865a0(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c865a0

// @f4 0x141c865d0
namespace f4m_141c865d0 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_141c865d0(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_141c865d0

// @f4 0x141c86630
namespace f4m_141c86630 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_141c866a0(void* p);
extern "C" uint8_t DAT_142e2da88[];

struct _141c86630_Derived;
extern "C" _141c86630_Derived* DAT_1438ccfd8;

struct _141c86630_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _141c86630_Base0() { FUN_141b6d0f0(this); }
};

struct _141c86630_Base1 {
    uint8_t pad[0x243680];
    _141c86630_Base1() { FUN_141c866a0(this); }
};

struct _141c86630_Base2 {
    uint64_t val;
};

struct _141c86630_Derived : public _141c86630_Base0, public _141c86630_Base1, public _141c86630_Base2 {
    // src: reasoned name
    _141c86630_Derived();
};

_141c86630_Derived::_141c86630_Derived() {
    _141c86630_Base2* b = (_141c86630_Base2*)((char*)this + 0x243780);
    DAT_1438ccfd8 = b ? (_141c86630_Derived*)((char*)b - 0x243780) : 0;
    vtbl = DAT_142e2da88;
}
}   // namespace f4m_141c86630

// @f4 0x141c866a0
namespace f4m_141c866a0 {
extern "C" {
void* FUN_141b7db90(uint64_t size);
void* FUN_142936d38(void* dst, int val, uint64_t size);
void FUN_141c86a60(void* streamer);
}

namespace BSResource {

struct VolInt_141c866a0 {
    volatile uint32_t v;
    explicit VolInt_141c866a0(uint32_t x) : v(x) {}
};

struct Queue_141c866a0 {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue_141c866a0() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache_141c866a0 {
    VolInt_141c866a0 kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache_141c866a0() : kLock(VolInt_141c866a0(0).v) {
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

struct Streamer_141c866a0 {
    uint8_t raw[0x240500];
    Streamer_141c866a0() { FUN_141c86a60(this); }
};

struct EntryDBBase_141c866a0 {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache_141c866a0 kCache;
    uint8_t padA8[0x58];
    Streamer_141c866a0 kStreamer;
    Queue_141c866a0 aQueues[512];
    uint32_t uiCur;

    EntryDBBase_141c866a0();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x141c866a0
EntryDBBase_141c866a0::EntryDBBase_141c866a0()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace f4m_141c866a0

// @f4 0x141c86780
namespace f4m_141c86780 {
void FUN_141c867a0(void* apThis);

void* FUN_141c86780(void* apThis)
{
	FUN_141c867a0(apThis);
	return apThis;
}
}   // namespace f4m_141c86780

// @f4 0x141c867a0
namespace f4m_141c867a0 {
struct _141c867a0_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _141c867a0_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _141c867a0_Ring {
    void* buf[32768];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _141c867a0_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_140003890(_141c867a0_Ring* r, _141c867a0_Entry* e);

struct LockFreeEntryMap_141c867a0 {
    _141c867a0_Entry entries[16384];
    _141c867a0_Ring ring1;
    _141c867a0_Ring ring2;

    LockFreeEntryMap_141c867a0();
};

// Initializes the lock-free entry map and enqueues all 16384 free entries.
// src: reasoned name
LockFreeEntryMap_141c867a0::LockFreeEntryMap_141c867a0() {
    for (int i = 0; i < 16384; ++i) {
        FUN_140003890(&ring2, &entries[i]);
    }
}
}   // namespace f4m_141c867a0

// @f4 0x141c86990
namespace f4m_141c86990 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x40000];
    uint32_t count40000;
    char unknown40004[0x7c];
    uint32_t count40080;
    char unknown40084[0x7c];
    uint32_t count40100;
    char unknown40104[0x7c];
    uint32_t count40180;

    Buffers* FUN_141c86990();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141c86990()
{
    memset(data, 0, sizeof(data));
    count40000 = 0;
    count40100 = 0;
    count40080 = 0;
    count40180 = 0;
    return this;
}
}   // namespace f4m_141c86990

// @f4 0x141c869d0
namespace f4m_141c869d0 {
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
struct SlotTable141c869d0 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable141c869d0();
};

SlotTable141c869d0::SlotTable141c869d0()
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
}   // namespace f4m_141c869d0

// @f4 0x141c86a60
namespace f4m_141c86a60 {
class BSFixedString {
public:
    const char* data;
    BSFixedString();
};

namespace BSStaticTriShapeDB { struct CpuBuffer; struct DBTraits { struct ArgsType { uint64_t unk00[3]; }; }; }
class LockFreeEntryMap_141c867a0 { public: uint8_t unk00[0x180400]; LockFreeEntryMap_141c867a0(); };

extern "C" uint8_t DAT_14384ca14[];

struct BSNonReentrantSpinLock {
    uint32_t uiLock;
    __forceinline BSNonReentrantSpinLock() : uiLock(0) {}
};

namespace BSResource {
template <class T, class ArgsT> class Entry {};
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT> class RHandleType {};
typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSStaticTriShapeDB::DBTraits> > TargetHandle;
typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs TargetArgs;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
        __forceinline StreamRequest()
            : pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0)
        {
            KeyHigh = 0xffffffffffffffffULL;
            KeyLow = 0xffffffffffffffffULL;
        }
    };
};



template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    ReqT* pTableA[N * 2];

    LockFreeEntryMap_141c867a0 Queue;
    TargetArgs CArgsA[N];

    BSNonReentrantSpinLock SchedProtect;
    uint8_t unkLockPad[0x3c];
    ReqT RescheduleSearchRequest;
    volatile uint32_t IDGen;
    uint32_t unkIDPad;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t TableActive;

    Streamer();
};
}

// src: PC_PDB_2019 0x141c86a60
template <>
BSResource::Streamer<BSResource::TargetHandle, 16384>::Streamer()
    : IDGen(0)
    , pRoot(0)
    , pLowest(0)
    , pTombstone(reinterpret_cast<ReqT*>(DAT_14384ca14))
    , TableActive(0)
{
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
}   // namespace f4m_141c86a60

// @f4 0x141c86ba0
namespace f4m_141c86ba0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_141c86ba0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" FUN_141c86ba0_Struct* FUN_141c86ba0(FUN_141c86ba0_Struct* self, FUN_141c86ba0_Struct* src)
{
    memcpy_s(self, 0x14, src, 0x14);
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    return self;
}
}   // namespace f4m_141c86ba0

// @f4 0x141c86c00
namespace f4m_141c86c00 {
extern "C" void FUN_141b41d70(void* self);

struct Src_141c86c00 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
};

struct Dst_141c86c00 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15[3];
    uint64_t unk18;
};

extern "C" Dst_141c86c00* FUN_141c86c00(Dst_141c86c00* self, Src_141c86c00* src, Src_141c86c00* src2)
{
    self->unk00 = src2->unk00;
    self->unk08 = src2->unk08;
    self->unk0c = src2->unk0c;
    self->unk10 = src2->unk10;
    self->unk14 = src2->unk14;
    FUN_141b41d70(&self->unk18);
    return self;
}
}   // namespace f4m_141c86c00

// @f4 0x141c86c40
namespace f4m_141c86c40 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn FUN_141b41d70;

// The payload of a shared record: a small POD head followed by a counted
// pointer to the shared body.
struct SharedRecord {
    int64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
    void* unk18;
};

// Copy assignment: the POD head is copied field by field and the counted
// pointer at 0x18 is assigned.
SharedRecord* FUN_141c86c40(SharedRecord* self, const SharedRecord* rhs)
{
    self->unk00 = rhs->unk00;
    self->unk08 = rhs->unk08;
    self->unk0c = rhs->unk0c;
    self->unk10 = rhs->unk10;
    self->unk14 = rhs->unk14;
    FUN_141b41d70((RefPtr*)&self->unk18, (const RefPtr*)&rhs->unk18);
    return self;
}
}   // namespace f4m_141c86c40

// @f4 0x141c86e70
namespace f4m_141c86e70 {
struct Cls_141c86e70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

struct RefCounted_141c86e70 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" Cls_141c86e70* FUN_141c86e70(Cls_141c86e70* self, Cls_141c86e70* other)
{
    self->unk00 = other->unk00;
    self->unk04 = other->unk04;
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk10 = other->unk10;
    RefCounted_141c86e70* rc = static_cast<RefCounted_141c86e70*>(other->unk10);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        do {
            edx = eax;
            long ecx = eax + 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, ecx, eax);
        } while (eax != edx);
    }
    self->unk18 = other->unk18;
    self->unk20 = other->unk20;
    self->unk24 = other->unk24;
    return self;
}
}   // namespace f4m_141c86e70

// @f4 0x141c86ee0
namespace f4m_141c86ee0 {
struct RefObject_141c86ee0 {
    uint64_t unk00;              
    uint32_t unk08;              
    long refCountAndFlags;       
};

struct RefPtr_141c86ee0 {
    RefObject_141c86ee0* object; 
};

struct Source_141c86ee0 {
    uint32_t unk00;              
    uint32_t unk04;              
    uint32_t unk08;              
};

struct Destination_141c86ee0 {
    uint32_t unk00;              
    uint32_t unk04;              
    uint32_t unk08;              
    uint32_t value;              
    RefObject_141c86ee0* object; 
    uint64_t unk18;              
    uint32_t unk20;              
    uint32_t unk24;              
};

Destination_141c86ee0* FUN_141c86ee0(Destination_141c86ee0* self, Source_141c86ee0* source, uint32_t value, RefPtr_141c86ee0* refPtr, uint64_t arg5, uint32_t arg6, uint32_t arg7)
{
    self->unk00 = source->unk00;
    self->unk04 = source->unk04;
    self->unk08 = source->unk08;
    uint32_t* valueSlot = &self->value;
    *valueSlot = value;

    self->object = refPtr->object;
    RefObject_141c86ee0* obj = refPtr->object;

    if (obj != 0) {
        long current = obj->refCountAndFlags;
        long expected;
        long incremented;
        do {
            expected = current;
            incremented = expected + 0x1000;
            current = _InterlockedCompareExchange(&obj->refCountAndFlags, incremented, expected);
        } while (current != expected);
    }

    self->unk18 = arg5;
    self->unk20 = arg6;
    self->unk24 = arg7;
    return self;
}
}   // namespace f4m_141c86ee0

// @f4 0x141c86f40
namespace f4m_141c86f40 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10_141c86f40(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace f4m_141c86f40

// @f4 0x141c86f50
namespace f4m_141c86f50 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    return fields;
}
}   // namespace f4m_141c86f50

// @f4 0x141c86f70
namespace f4m_141c86f70 {
void* FUN_141c86f70(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141c86f70

// @f4 0x141c86f80
namespace f4m_141c86f80 {
struct Inner_141c86f80
{
    void* data;
};

void FUN_141b41e40(Inner_141c86f80* dest, Inner_141c86f80* source);

struct Handle_141c86f80
{
    void* object;               // 0x00
    Inner_141c86f80 inner;      // 0x08
    uint32_t id;                // 0x10
};

Handle_141c86f80* FUN_141c86f80(Handle_141c86f80* self, Handle_141c86f80* other)
{
    self->object = other->object;
    other->object = 0;
    FUN_141b41e40(&self->inner, &other->inner);
    self->id = other->id;
    other->id = 0xffffffff;
    return self;
}
}   // namespace f4m_141c86f80

// @f4 0x141c86fd0
namespace f4m_141c86fd0 {
void FUN_141b41e40(void* apThis, void* apArg);

void** FUN_141c86fd0(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	FUN_141b41e40(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_141c86fd0
