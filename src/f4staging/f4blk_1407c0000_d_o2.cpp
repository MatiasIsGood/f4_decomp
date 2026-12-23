// src/f4staging/f4blk_1407c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x1407cd000
namespace f4m_1407cd000 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_1407cd000(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1407cd000

// @f4 0x1407cd060
namespace f4m_1407cd060 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_1407cd0d0(void* p);
extern "C" uint8_t DAT_142d02380[];

struct _1407cd060_Derived;
extern "C" _1407cd060_Derived* DAT_145a545b8;

struct _1407cd060_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1407cd060_Base0() { FUN_141b6d0f0(this); }
};

struct _1407cd060_Base1 {
    uint8_t pad[0x3280];
    _1407cd060_Base1() { FUN_1407cd0d0(this); }
};

struct _1407cd060_Base2 {
    uint64_t val;
};

struct _1407cd060_Derived : public _1407cd060_Base0, public _1407cd060_Base1, public _1407cd060_Base2 {
    // src: reasoned name
    _1407cd060_Derived();
};

_1407cd060_Derived::_1407cd060_Derived() {
    _1407cd060_Base2* b = (_1407cd060_Base2*)((char*)this + 0x3380);
    DAT_145a545b8 = b ? (_1407cd060_Derived*)((char*)b - 0x3380) : 0;
    vtbl = DAT_142d02380;
}
}   // namespace f4m_1407cd060

// @f4 0x1407cd0d0
namespace f4m_1407cd0d0 {
void* FUN_141b7db90(uint32_t size);

struct Atomic32_1407cd0d0
{
    volatile uint32_t v;
    Atomic32_1407cd0d0& operator=(const Atomic32_1407cd0d0& o) { v = o.v; return *this; }
};

struct Cell_1407cd0d0
{
    Cell_1407cd0d0() throw() : tag(0), next(0), self(&next) {}
    uint32_t tag;
    uint64_t next;
    void* self;
};

struct Sub_FUN_1407cd490
{
    Sub_FUN_1407cd490() throw();
    char storage[0x2500];
};

struct CellArray_1407cd0d0
{
    CellArray_1407cd0d0() throw() {}
    Cell_1407cd0d0 cells[128];
};

#pragma pack(push, 4)
struct Pool_1407cd0d0
{
    Pool_1407cd0d0* FUN_1407cd0d0();

    void* head;                     // 0x00
    uint32_t v8;                    // 0x08
    uint8_t flag;                   // 0x0c
    char pad0d[0x80 - 0xd];
    Atomic32_1407cd0d0 lock;        // 0x80
    char pad84[4];
    void* buffer;                   // 0x88
    uint64_t cap90;                 // 0x90
    uint32_t v98;                   // 0x98
    uint64_t v9c;                   // 0x9c
    char padA4[0x100 - 0xa4];
    Sub_FUN_1407cd490 sub;        // 0x100
    CellArray_1407cd0d0 cells;      // 0x2600
    uint32_t tail;                  // 0x3200
};
#pragma pack(pop)

Pool_1407cd0d0* Pool_1407cd0d0::FUN_1407cd0d0()
{
    v8 = 8;
    head = 0;
    flag = 0;
    Atomic32_1407cd0d0 zeroLock; zeroLock.v = 0;
    lock = zeroLock;
    void* mem = FUN_141b7db90(0x200);
    cap90 = 0x40;
    v98 = 0;
    buffer = mem;
    v9c = 0x10;
    memset(mem, 0, 0x200);
    sub.Sub_FUN_1407cd490::Sub_FUN_1407cd490();
    cells.CellArray_1407cd0d0::CellArray_1407cd0d0();
    tail = 0;
    return this;
}
}   // namespace f4m_1407cd0d0

// @f4 0x1407cd1b0
namespace f4m_1407cd1b0 {
// The callee initializes the object in place; this wrapper forwards it and returns the same object.
void FUN_1407cd1d0(void* self);

// src: reasoned name — forwards initialization to the callee and returns the same object.
void* InitAndReturnSelf(void* self) {
    FUN_1407cd1d0(self);
    return self;
}
}   // namespace f4m_1407cd1b0

// @f4 0x1407cd1d0
namespace f4m_1407cd1d0 {
namespace BGSTerrainVisibilityDataDB {

struct QueuedEntry {
    int64_t key0;
    int64_t key1;
    uint64_t data[6];

    QueuedEntry() {
        key0 = -1;
        key1 = -1;
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
        data[3] = 0;
        data[4] = 0;
        data[5] = 0;
    }
};

__declspec(align(64)) struct PtrMultiProdCons {
    QueuedEntry* data[128];
    volatile uint32_t start;
    uint8_t padStart[0x7c];
    volatile uint32_t fetched;
    uint8_t padFetched[0x7c];
    volatile uint32_t end;
    uint8_t padEnd[0x7c];
    volatile uint32_t allocated;
    uint8_t padAllocated[0x7c];

    PtrMultiProdCons() {
        memset(data, 0, sizeof(data));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

struct ObjQueueBase {
    QueuedEntry data[64];
    PtrMultiProdCons queued;
    PtrMultiProdCons free;

    ObjQueueBase();
};

} // namespace BGSTerrainVisibilityDataDB

extern void FUN_1407cdfb0(
    BGSTerrainVisibilityDataDB::PtrMultiProdCons* queue,
    BGSTerrainVisibilityDataDB::QueuedEntry* entry);

// Initializes the lockless entry pool and free queue for terrain visibility data.
// src: RTTI (BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSingleton)
BGSTerrainVisibilityDataDB::ObjQueueBase::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        FUN_1407cdfb0(&free, &data[i]);
    }
}
}   // namespace f4m_1407cd1d0

// @f4 0x1407cd3e0
namespace f4m_1407cd3e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_1407cd3e0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_1407cd3e0

// @f4 0x1407cd420
namespace f4m_1407cd420 {
// addr: 0x14066f5a0
// src: public symbol (BSResource::REntryCache constructor, DAP allocator, 64 buckets)

void* FUN_141b7db90(uint32_t size);

// src: reasoned name
struct AtomicValue_14066f5a0
{
    AtomicValue_14066f5a0(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue_14066f5a0& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// src: reasoned name
struct EntryCache_14066f5a0
{
    EntryCache_14066f5a0* FUN_1407cd420();

    AtomicValue_14066f5a0 lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

EntryCache_14066f5a0* EntryCache_14066f5a0::FUN_1407cd420()
{
    lock = AtomicValue_14066f5a0(0);
    void* mem = FUN_141b7db90(0x200);
    capacity = 0x40;
    tombstones = 0;
    count = 0;
    buckets = mem;
    growAt = 0x10;
    reserved = 0;
    memset(mem, 0, 0x200);
    return this;
}
}   // namespace f4m_1407cd420

// @f4 0x1407cd490
namespace f4m_1407cd490 {
extern "C" unsigned char DAT_143749b00[];
void FUN_1407cd1d0(void*);
void FUN_141b41ca0(void*);

struct ObjQueueBase
{
    uint8_t data[0x1c00];
    ObjQueueBase()
    {
        FUN_1407cd1d0(this);
    }
};

struct BSFixedString
{
    void* data;
    BSFixedString()
    {
        FUN_141b41ca0(this);
    }
};

struct Flag
{
    uint8_t v;
};

struct Entry
{
    Flag m0;
    BSFixedString m8;

    Entry()
        : m0()
        , m8()
    {
    }
};

struct Streamer
{
    uint8_t m0[0x400];
    ObjQueueBase m400;
    Entry m2000[64];
    int m2400;
    uint8_t pad2404[0x3c];
    __int64 m2440;
    __int64 m2448;
    void* m2450;
    void* m2458;
    void* m2460;
    void* m2468;
    void* m2470;
    void* m2478;
    int m2480;
    uint8_t pad2484[0x4];
    void* m2488;
    void* m2490;
    void* m2498;
    int m24a0;

    Streamer();
};

Streamer::Streamer()
    : m400()
{
    m2400 = 0;
    m2450 = 0;
    m2458 = 0;
    m2460 = 0;
    m2468 = 0;
    m2470 = 0;
    m2478 = 0;
    (&m2440)[0] = -1;
    (&m2448)[0] = -1;
    m2480 = 0;
    m2488 = 0;
    m2490 = 0;
    m24a0 = 0;
    (*(void**)&m2440) = 0;
    m2498 = DAT_143749b00;
    (*(void**)&m2448) = 0;
    memset(this, 0, 0x400);
}
}   // namespace f4m_1407cd490

// @f4 0x1407cd580
namespace f4m_1407cd580 {
void FUN_141b41d70(void*);

void* FUN_1407cd580(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141b41d70(ptr);
    return apArg1;
}
}   // namespace f4m_1407cd580

// @f4 0x1407cd5a0
namespace f4m_1407cd5a0 {
void FUN_141b41d70(void*, void*);

void* FUN_1407cd5a0(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    FUN_141b41d70(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1407cd5a0

// @f4 0x1407cd5c0
namespace f4m_1407cd5c0 {
extern "C" void FUN_141b41ca0(void* string);

// A one-byte flag value.  src: reasoned name
struct Flag
{
    uint8_t m_uValue;
};

// src: reasoned name
struct Self
{
    Flag    m_kFlag;       // 0x00
    uint8_t m_auGap01[7];
    void*   m_pString;     // 0x08
};

// src: reasoned name — clears the flag and default-constructs the interned string.
Self* FUN_1407cd5c0(Self* self)
{
    self->m_kFlag = Flag();
    FUN_141b41ca0(&self->m_pString);
    return self;
}
}   // namespace f4m_1407cd5c0

// @f4 0x1407cd610
namespace f4m_1407cd610 {
void* FUN_141b7cd40(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* FUN_1407cd610(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = FUN_141b7cd40(apThis, 0x104, apName, "vis\\");
	return apThis;
}
}   // namespace f4m_1407cd610

// @f4 0x1407cd680
namespace f4m_1407cd680 {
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

void FUN_1407cd680(BlockQueue* queue)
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
}   // namespace f4m_1407cd680

// @f4 0x1407cd7e0
namespace f4m_1407cd7e0 {
struct Object;
struct Object2;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x2478];
    unsigned char m2508;
    uint8_t pad2509[0xf7];
    unsigned char m2600;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern void* DAT_145a545b8;
extern unsigned char DAT_142d02380[];
void FUN_1407cc830(void*, void*);
void FUN_1407ce360(void*);
void FUN_1407ce9e0(void*);
void FUN_141b41e60(void*);
void FUN_141b6d1a0(Object*);
void FUN_141b7dbe0(void*);

void FUN_1407cd7e0(Object* apArg1)
{
    apArg1->m0 = DAT_142d02380;
    Object2* sub2 = (Object2*)&apArg1->m100;
    FUN_1407ce9e0(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x80;
        do
        {
            FUN_1407cc830(&sub2->m2600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_145a545b8 = (void*)cur;
    int cur3 = (int)cur + 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        FUN_141b41e60(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    FUN_1407ce360(&sub2->m80);
    FUN_141b7dbe0(sub2->m88);
    FUN_141b6d1a0(apArg1);
}
}   // namespace f4m_1407cd7e0

// @f4 0x1407cd8a0
namespace f4m_1407cd8a0 {
// src: PC_PDB_2019 0x1407cd8a0
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

struct Slot_1407cd8a0
{
    BSFixedString_FUN_141b41e60 name;       // 0x00
    void* extra;                            // 0x08
};

void FUN_1407ce360(void* cache) throw();    // REntryCache::Clear
void FUN_141b7dbe0(void* memory) throw();   // DAP::Deallocate

class EntryDB_1407cd8a0
{
public:
    void FUN_1407cd8a0() throw();

    char pad00[0x80];
    char cache[8];                          // 0x80
    void* cacheBlock;                       // 0x88
    char pad90[0x2108 - 0x90];
    Slot_1407cd8a0 slots[64];               // 0x2108
};

void EntryDB_1407cd8a0::FUN_1407cd8a0() throw()
{
    int i = 63;
    Slot_1407cd8a0* slot = slots + 64;
    do
    {
        --slot;
        slot->name.~BSFixedString_FUN_141b41e60();
    } while (--i >= 0);
    FUN_1407ce360(cache);
    FUN_141b7dbe0(cacheBlock);
}
}   // namespace f4m_1407cd8a0

// @f4 0x1407cd930
namespace f4m_1407cd930 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_1407ce360(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_1407cd930(NiAVObject* object)
{
    FUN_1407ce360(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_1407cd930

// @f4 0x1407cd950
namespace f4m_1407cd950 {
struct EntryNode_1407cd950 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407cd950* apEntry);
extern "C" void FUN_1400051e0(void* apQueue, EntryNode_1407cd950* apEntry);

struct QueueSlot_1407cd950 {
    EntryNode_1407cd950* pHead;
    EntryNode_1407cd950** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407cd950* apEntry) {
        FUN_1400051e0(this, apEntry);
    }
};

struct BucketQueue_1407cd950 {
    QueueSlot_1407cd950 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407cd950* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407cd950 {
    uint64_t aHeader[1248];
    BucketQueue_1407cd950 ReleaseQueue;
};

extern "C" EntryDBMgr_1407cd950* DAT_145a545b8;

struct RHandle_1407cd950 {
    EntryNode_1407cd950* pEntry;
    ~RHandle_1407cd950();
};

// src: PC_PDB_2019 0x1407cd950
RHandle_1407cd950::~RHandle_1407cd950() {
    EntryNode_1407cd950* entry = pEntry;
    if (entry) {
        EntryDBMgr_1407cd950* db = DAT_145a545b8;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1407cd950

// @f4 0x1407cd9b0
namespace f4m_1407cd9b0 {
// addr: 0x1407cd9b0
// src: reasoned name (symbol map: ??1BSFixedString@@QEAA@XZ at 0x141b41e60)

struct Self_1407cd9b0
{
    char pad000[0x2408];
    char m_a2408[0x10];  // 0x2408
};

extern void FUN_141b41e60(void* p);

void FUN_1407cd9b0(Self_1407cd9b0* self)
{
    int i = 0x3f;
    char* p = (char*)self + 0x2408;
    for (; i >= 0; --i)
    {
        p -= 0x10;
        FUN_141b41e60(p);
    }
}
}   // namespace f4m_1407cd9b0

// @f4 0x1407cda10
namespace f4m_1407cda10 {
// src: PC_PDB_2019 0x1407cda10

class BGSTerrainVisibilityData;
namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSTerrainVisibilityData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[608];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* DAT_145a545b8;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,
    EntryDB<BGSTerrainVisibilityDataDB::DBTraits>
>& RHandleType<
    Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,
    EntryDB<BGSTerrainVisibilityDataDB::DBTraits>
>::operator=(Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* db = DAT_145a545b8;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1407cda10

// @f4 0x1407cda90
namespace f4m_1407cda90 {
void FUN_141b41ed0(void*, void*);

void* FUN_1407cda90(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    FUN_141b41ed0(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1407cda90

// @f4 0x1407cdc10
namespace f4m_1407cdc10 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407cd7e0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407cdc10(void* object, uint32_t flags)
{
    FUN_1407cd7e0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407cdc10

// @f4 0x1407cdc70
namespace f4m_1407cdc70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1407cdc70(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1407cdc70

// @f4 0x1407cdcf0
namespace f4m_1407cdcf0 {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern "C" void* FUN_141b41ed0(void* destination, void* source, Heap* heap);

void* FUN_1407cdcf0(uint8_t* begin, uint8_t* node, Heap* heap)
{
    void* target = ((Node*)node)->target;
    FUN_141b41ed0(&heap->unknown008, &((Storage*)begin)->entries[(uint32_t)((node - begin - 0x400) >> 6)], heap);
    ((Node*)node)->target = nullptr;
    return target;
}
}   // namespace f4m_1407cdcf0

// @f4 0x1407cdd40
namespace f4m_1407cdd40 {
struct _1407cdd40_VolInt {
    volatile long v;
    _1407cdd40_VolInt() {}
    explicit _1407cdd40_VolInt(long x) : v(x) {}
};

static __forceinline long _1407cdd40_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407cdd40_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407cddf0(_1407cdd40_Lock* self, void* arg);
}


struct _1407cdd40_Lock {
    _1407cdd40_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407cdd40_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407cdd40_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: PC_PDB_2019 0x1407cdd40
    void WithReadLock_1407cdd40(void* arg);
};


void _1407cdd40_Lock::WithReadLock_1407cdd40(void* arg) {
    LockRead();
    FUN_1407cddf0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407cdd40

// @f4 0x1407cddf0
namespace f4m_1407cddf0 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436cb104;

Entry** FUN_1407d0c80(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_1407cddf0(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_1407d0c80(a_map, a_key, &DAT_1436cb104);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436cb104 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1407cddf0

// @f4 0x1407cde70
namespace f4m_1407cde70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void FUN_1407cde70(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_1407cde70

// @f4 0x1407cdf00
namespace f4m_1407cdf00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void FUN_1407cdf00(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1407cdf00

// @f4 0x1407cdf80
namespace f4m_1407cdf80 {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* FUN_1407d0970(TargetObject* object, SourceObject* source);

uint32_t FUN_1407cdf80(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = FUN_1407d0970(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace f4m_1407cdf80

// @f4 0x1407cdfb0
namespace f4m_1407cdfb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing1407cdfb0 {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_1407cdfb0(LockFreePointerRing1407cdfb0* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_1407cdfb0
