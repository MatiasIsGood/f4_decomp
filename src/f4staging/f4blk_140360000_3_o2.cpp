// src/f4staging/f4blk_140360000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <cstring>
#include <Windows.h>
#include "BSTArray.h"

// @f4 0x140363010
namespace f4m_140363010 {
void FUN_1403633d0(void* apThis);

void* FUN_140363010(void* apThis)
{
	FUN_1403633d0(apThis);
	return apThis;
}
}   // namespace f4m_140363010

// @f4 0x140363030
namespace f4m_140363030 {
void FUN_1403635f0(void* apThis);

void* FUN_140363030(void* apThis)
{
	FUN_1403635f0(apThis);
	return apThis;
}
}   // namespace f4m_140363030

// @f4 0x140363050
namespace f4m_140363050 {
namespace BGSCombinedCellGeometryDB {
class LoadTask;
struct CDXInfoKey {
    uint64_t uiKeyA;
    uint64_t uiKeyB;
};
class PreloadTask {
public:
    struct PreloadRequest {
        PreloadRequest() {
            CellKey.uiKeyA = 0;
            CellKey.uiKeyB = 0;
            spLoadTask = 0;
        }
        CDXInfoKey CellKey;
        LoadTask* spLoadTask;
    };
};
}  // namespace BGSCombinedCellGeometryDB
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

// src: PC_PDB_2019 0x140363050
template <>
ObjQueueBase<
    PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest, 2048, 0>,
    BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,
    1024,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 1024; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140363050

// @f4 0x140363210
namespace f4m_140363210 {
class NiNode;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BGSCombinedCellGeometryDB {
class LoadTask;
namespace ModelDB {
struct DBTraits {
    struct StorageType {
        NiPointer<NiNode> spNode;
        NiPointer<LoadTask> spOwner;
    };
};
}  // namespace ModelDB
}  // namespace BGSCombinedCellGeometryDB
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

// src: PC_PDB_2019 0x140363210
template <>
ObjQueueBase<
    PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, 16384, 0>,
    BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
    8192,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 8192; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140363210

// @f4 0x1403633d0
namespace f4m_1403633d0 {
struct StreamRequest {
    uint64_t keyHigh, keyLow;
    StreamRequest* left;
    StreamRequest* right;
    StreamRequest** root;
    uintptr_t parentAndBlack;
    StreamRequest** tableSlot;
    void* entry;

    StreamRequest() : keyHigh(~uint64_t(0)), keyLow(~uint64_t(0)), left(0), right(0),
                      root(0), parentAndBlack(0), tableSlot(0), entry(0) {}
};

// Each cursor occupies a separate 128-byte region.
struct PointerQueue {
    __declspec(align(64)) StreamRequest* slots[4];
    char slotIsolation[96];
    volatile unsigned start;
    char startIsolation[124];
    volatile unsigned fetched;
    char fetchedIsolation[124];
    volatile unsigned end;
    char endIsolation[124];
    volatile unsigned allocated;
    char allocatedIsolation[124];

    PointerQueue& reset() {
        memset(slots, 0, sizeof(slots));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
        return *this;
    }
};
extern void FUN_1403679a0(PointerQueue*, StreamRequest*);

struct StreamRequestPool {
    StreamRequest items[2];
    PointerQueue queued, free;
    StreamRequestPool();
};

// src: reasoned from the resource streamer and its free request queue.
StreamRequestPool::StreamRequestPool() {
    queued.reset();
    free.reset();
    for (unsigned i = 0; i < 2; ++i)
        FUN_1403679a0(&free, &items[i]);
}
}   // namespace f4m_1403633d0

// @f4 0x1403635f0
namespace f4m_1403635f0 {
struct _1403635f0_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1403635f0_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1403635f0_Ring {
    void* buf[8192];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1403635f0_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_1400ed090(_1403635f0_Ring* r, _1403635f0_Entry* e);

struct LockFreeEntryMap_1403635f0 {
    _1403635f0_Entry entries[4096];
    _1403635f0_Ring ring1;
    _1403635f0_Ring ring2;

    LockFreeEntryMap_1403635f0();
};

// Initializes the lock-free entry map and enqueues all 4096 free entries.
// src: reasoned name
LockFreeEntryMap_1403635f0::LockFreeEntryMap_1403635f0() {
    for (int i = 0; i < 4096; ++i) {
        FUN_1400ed090(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1403635f0

// @f4 0x1403637e0
namespace f4m_1403637e0 {
// src: REASONED clears the ring storage and resets its indices.
uint32_t* ClearRingStorage4000And4Indices(uint32_t* fields) {
    memset(fields, 0, 0x4000);
    fields[4096] = 0;
    fields[4160] = 0;
    fields[4128] = 0;
    fields[4192] = 0;
    return fields;
}
}   // namespace f4m_1403637e0

// @f4 0x140363820
namespace f4m_140363820 {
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

    Buffers* FUN_140363820();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_140363820()
{
    memset(data, 0, sizeof(data));
    count20000 = 0;
    count20100 = 0;
    count20080 = 0;
    count20180 = 0;
    return this;
}
}   // namespace f4m_140363820

// @f4 0x140363890
namespace f4m_140363890 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x10000];
    uint32_t count10000;
    char unknown10004[0x7c];
    uint32_t count10080;
    char unknown10084[0x7c];
    uint32_t count10100;
    char unknown10104[0x7c];
    uint32_t count10180;

    Buffers* FUN_140363890();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_140363890()
{
    memset(data, 0, sizeof(data));
    count10000 = 0;
    count10100 = 0;
    count10080 = 0;
    count10180 = 0;
    return this;
}
}   // namespace f4m_140363890

// @f4 0x1403638d0
namespace f4m_1403638d0 {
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
struct SlotTable {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable();
};

SlotTable::SlotTable()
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
}   // namespace f4m_1403638d0

// @f4 0x140363930
namespace f4m_140363930 {
void* FUN_141b7db90(uint32_t size);

// A 32-bit value shared between threads; assignment hands back the stored value.
struct AtomicValue {
    volatile uint32_t value;

    AtomicValue(uint32_t initial) : value(initial) {}
    uint32_t operator=(const AtomicValue& other)
    {
        value = other.value;
        return value;
    }
};

struct BucketTable {
    AtomicValue lock;
    void** buckets;
    uint32_t bucketCount;
    uint32_t count;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;

    BucketTable* FUN_140363930();
};

// Sets up an empty table of 64 cleared buckets.
BucketTable* BucketTable::FUN_140363930()
{
    lock = AtomicValue(0);
    buckets = static_cast<void**>(FUN_141b7db90(0x200));
    bucketCount = 0x40;
    count = 0;
    unk18 = 0;
    unk1C = 0x10;
    unk20 = 0;
    memset(buckets, 0, 0x200);
    return this;
}
}   // namespace f4m_140363930

// @f4 0x140363a10
namespace f4m_140363a10 {
class BSFixedString {public:const char* pData;BSFixedString();};
class BGSCombinedCellGeometryDB {public:class Data;struct DBTraits {struct ArgsType {};};};
template<class T>struct BSTAtomicValue {T Value;BSTAtomicValue(T value):Value(value){}operator T()const{return Value;}};
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSTLocklessQueue {
template<class T,unsigned int N,unsigned int Flag>class __declspec(align(128)) PtrMultiProdCons {
 T* QueueA[N];
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueStart;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueFetched;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueEnd;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueAlloced;
};
template<class Queue,class T,unsigned int N,unsigned int Flag>class ObjQueueBase {T ObjectA[N];Queue Queued,Free;ObjQueueBase();template<class,unsigned int,unsigned int>friend class ObjMultiProdCons;};
template<class T,unsigned int N,unsigned int Flag>class ObjMultiProdCons:public ObjQueueBase<PtrMultiProdCons<T,N*2,Flag>,T,N,Flag> {};
}
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T>class EntryDB;
template<class T,class DB>struct EntryDBTraits {struct CArgs {typename T::ArgsType UserArgs;BSFixedString NameText;CArgs():UserArgs(),NameText(){}};};
template<class T,class Args>class Entry;
template<class E,class DB>class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count>struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits>class __declspec(align(128)) REntryCache {
public:
 // bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type.
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0){ppTable=static_cast<typename Traits::EntryType**>(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N>struct StreamerTraits;
template<class T,class Args,class DB,unsigned int N>struct StreamerTraits<RHandleType<Entry<T,Args>,DB>,N> {
 struct StreamRequest {unsigned __int64 KeyHigh,KeyLow;StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;unsigned __int64 ParentAndBlack;StreamRequest** ppTableSlot;Entry<T,Args>* pEntry;StreamRequest():KeyHigh(~0ull),KeyLow(~0ull),pLeft(0),pRight(0),ppRoot(0),ParentAndBlack(0),ppTableSlot(0),pEntry(0){}};
};
template<class Handle,unsigned int N>class Streamer;
template<class T,class Args,class DB,unsigned int N>class __declspec(align(128)) Streamer<RHandleType<Entry<T,Args>,DB>,N> {
 typedef typename StreamerTraits<RHandleType<Entry<T,Args>,DB>,N>::StreamRequest Request;
 Request* pTableA[N*2];
 BSTLocklessQueue::ObjMultiProdCons<Request,N,0> Queue;
 Args CArgsA[N];
 __declspec(align(128)) BSNonReentrantSpinLock SchedProtect;
 __declspec(align(64)) Request RescheduleSearchRequest;
 __declspec(align(128)) BSTAtomicValue<unsigned int> IDGen;
 Request* pRoot;Request* pLowest;Request* pTombstone;unsigned int TableActive;
public:Streamer();
};
extern unsigned char DAT_1436e7ab4;
// src: PC_PDB_2019 0x140363a10
template<>
Streamer<RHandleType<Entry<BGSCombinedCellGeometryDB::Data*,EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs>,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>,2>::Streamer():IDGen(0),pRoot(0),pLowest(0),pTombstone(reinterpret_cast<Request*>(&DAT_1436e7ab4)),TableActive(0) {
 RescheduleSearchRequest.KeyHigh=0;
 RescheduleSearchRequest.KeyLow=0;
 std::memset(pTableA,0,sizeof(pTableA));
}
static_assert(sizeof(Streamer<RHandleType<Entry<BGSCombinedCellGeometryDB::Data*,EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs>,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>,2>)==1920,"Combined streamer layout");
}
}   // namespace f4m_140363a10

// @f4 0x140363c00
namespace f4m_140363c00 {
// Reference: saved FNV semaphore creation wrapper; target IAT identifies CreateSemaphoreA.
struct Semaphore {HANDLE handle;Semaphore* FUN_140363c00(long,long);};
Semaphore* Semaphore::FUN_140363c00(long initialCount,long maximumCount){handle=CreateSemaphoreA(0,initialCount,maximumCount,0);return this;}
}   // namespace f4m_140363c00

// @f4 0x140363c20
namespace f4m_140363c20 {
extern void FUN_141b41ca0(void *);

uint8_t * FUN_140363c20(uint8_t *argument1)
{
  memset(argument1, 0, sizeof(uint8_t));
  FUN_141b41ca0(argument1 + 8);
  return argument1;
}
}   // namespace f4m_140363c20

// @f4 0x140363c40
namespace f4m_140363c40 {
uint64_t FUN_14035c070(uint64_t, uint64_t);
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_140363c40(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_14035c070(arg1, arg3);
    FUN_141b41d70(arg1 + 0x18, arg2);
    return arg1;
}
}   // namespace f4m_140363c40

// @f4 0x140363c80
namespace f4m_140363c80 {
uint64_t FUN_14035c070();
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_140363c80(uint64_t arg1, uint64_t arg2)
{
    FUN_14035c070();
    FUN_141b41d70(arg1 + 0x18, arg2 + 0x18);
    return arg1;
}
}   // namespace f4m_140363c80

// @f4 0x140363cb0
namespace f4m_140363cb0 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BGSCombinedCellGeometryDB::CDX here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// src: RTTI — the vftables stamped into the object identify the CDX view of
// BGSCombinedCellGeometryDB, built over a BSTEventSink<ClearRegistryEvent>.
extern "C" char DAT_142c57290[];
extern "C" char DAT_142c825c0[];
extern "C" void* DAT_1458e3f88;
extern "C" void* FUN_141b10910(void* self);
extern "C" void FUN_141b59d90(void* self, uint32_t count, uint32_t itemSize);
extern "C" uint8_t FUN_141b59db0(void* data, void** out, void* field28, uint32_t* flag);

typedef void* volatile observed_ptr;

struct CombinedCellGeometryView {
    void* vtable;           // 0x00
    uint32_t unk08;         // 0x08
    uint32_t unk0c;         // 0x0c
    uint32_t unk10;         // 0x10
    uint32_t unk14;         // 0x14
    void* volatile field18; // 0x18
    void* volatile field20; // 0x20
    void* field28;          // 0x28
    PairOfUInt32 lock30;      // 0x30
};

void* ConstructCombinedCellGeometryView(CombinedCellGeometryView* self)
{
    self->vtable = &DAT_142c57290;

    void* base = &self->unk08;
    DAT_1458e3f88 = base ? (char*)base - 8 : 0;

    self->vtable = &DAT_142c825c0;
    void* made = FUN_141b10910(&self->unk0c);
    void* store = &self->unk14;
    void* observed = *(observed_ptr*)made;
    (void)observed;
    FUN_141b59d90(store, 1, 0x1000);

    self->field18 = store;
    self->field20 = 0;
    self->lock30.first = 0;
    self->lock30.second = 0;
    void* out;
    uint32_t flag;
    out = 0;
    self->field28 = 0;
    flag = 0;
    uint8_t added = FUN_141b59db0(self->field18, &out, &self->field28, &flag);

    self->field20 = out;
    if (flag)
        ((uint32_t*)out)[0x3ff] = 0x80000000u;
    self->lock30.second += added;
    return self;
}
}   // namespace f4m_140363cb0

// @f4 0x140363db0
namespace f4m_140363db0 {
extern int FUN_14036a690(uint32_t value);

struct PackedPair16 {
    uint64_t lo;
    uint64_t hi;
};

struct PackedSrc12 {
    uint32_t lo;
    uint32_t mid;
    uint32_t hi;
};

PackedPair16 *FUN_140363db0(PackedPair16 *out, const uint64_t *flags, const PackedSrc12 *src)
{
    out->lo = (uint64_t)(int64_t)FUN_14036a690(src->mid) | (*flags & 0xffffffffffffff80ULL);
    out->hi = (uint64_t)src->lo | ((uint64_t)src->hi << 32);
    return out;
}
}   // namespace f4m_140363db0

// @f4 0x140363e40
namespace f4m_140363e40 {
extern "C" uint32_t FUN_1403b1040(void* self);
extern "C" uint32_t FUN_1403b1060(void* self);

struct Cls_140363e40 {
    uint64_t value;
    uint64_t unk08;
};

struct Arg_140363e40 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x28];
    uint8_t flags40;
    uint8_t unk41[0x87];
    void* unk_c8;
};

extern "C" Cls_140363e40* FUN_140363e40(Cls_140363e40* self, Arg_140363e40* arg)
{
    self->unk08 = 0;
    if (arg->flags40 & 1) {
        uint64_t v = static_cast<uint64_t>(arg->unk14) << 32;
        v |= 0x80ULL;
        self->value = v;
        return self;
    }
    void* p = arg->unk_c8;
    if (p != nullptr) {
        uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x14);
        uint32_t a = FUN_1403b1040(arg);
        uint64_t rdi = (static_cast<uint64_t>(ebx) << 12) | (a & 0xfffU);
        rdi <<= 12;
        uint32_t b = FUN_1403b1060(arg);
        uint64_t r = (rdi) | (b & 0xfffU);
        self->value = r << 8;
        return self;
    }
    self->value = 0;
    return self;
}
}   // namespace f4m_140363e40

// @f4 0x140363fb0
namespace f4m_140363fb0 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void FUN_141b41e40(uint8_t* destination, uint8_t* source);

Object* FUN_140363fb0(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    FUN_141b41e40(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_140363fb0
