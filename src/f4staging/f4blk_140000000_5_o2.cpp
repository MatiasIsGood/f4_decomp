// src/f4staging/f4blk_140000000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x140005140
namespace f4m_140005140 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_140005140 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_140005140* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_140005140 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_140005140* head;         // +0x08
    LinkNode_140005140** tail;        // +0x10 slot the next node is linked into
};

void FUN_140005140(LinkQueue_140005140* queue, LinkNode_140005140* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_140005140

// @f4 0x1400051e0
namespace f4m_1400051e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400051e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400051e0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400051e0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400051e0* head;         // +0x08
    LinkNode_1400051e0** tail;        // +0x10 slot the next node is linked into
};

void FUN_1400051e0(LinkQueue_1400051e0* queue, LinkNode_1400051e0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400051e0

// @f4 0x140005280
namespace f4m_140005280 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_140005280 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_140005280* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_140005280 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_140005280* head;         // +0x08
    LinkNode_140005280** tail;        // +0x10 slot the next node is linked into
};

void FUN_140005280(LinkQueue_140005280* queue, LinkNode_140005280* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_140005280

// @f4 0x140005320
namespace f4m_140005320 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_140005320 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_140005320* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_140005320 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_140005320* head;         // +0x08
    LinkNode_140005320** tail;        // +0x10 slot the next node is linked into
};

void FUN_140005320(LinkQueue_140005320* queue, LinkNode_140005320* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_140005320

// @f4 0x140005480
namespace f4m_140005480 {
// src: PC_PDB_2019 0x140005480
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IAIWorldLocation>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IAIWorldLocation;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436cb100;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436cb100), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> WorldLocationFactory;

extern unsigned int DAT_1438cce10;
extern uint32_t DAT_1438ccfc8;
extern WorldLocationFactory DAT_1438cce20;
void FUN_142b515d0();

template <>
WorldLocationFactory& BSTSingletonImplicit<WorldLocationFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1438cce10;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1438cce10, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1438cce10;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1438ccfc8 & 1))
    {
        DAT_1438ccfc8 |= 1;
        new (&DAT_1438cce20) WorldLocationFactory;
        atexit(FUN_142b515d0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1438cce10 = 2;
    }
    return DAT_1438cce20;
}
}   // namespace f4m_140005480

// @f4 0x1400058f0
namespace f4m_1400058f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1427acfe0();
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);

void FUN_1400058f0(uint32_t* self)
{
    if (!self) return;
    if (_InterlockedDecrement((long*)self) != 0) return;
    FUN_1427acfe0();
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, self, 0);
}
}   // namespace f4m_1400058f0

// @f4 0x140005980
namespace f4m_140005980 {
// BSResource::EntryDBBase<...>::FUN_140005980
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_140005140(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];         // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x240600];
    EntryBucketQueue ReleaseQueue;      // +0x240600

    void FUN_140005980(Entry *apEntry);
};

void EntryDBBase::FUN_140005980(Entry *apEntry)
{
    if (!FUN_141b6e100(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 511;

    Bucket *bucket = &queue.m_Buckets[a[0] & 511];
    FUN_140005140(bucket, apEntry);
}
}   // namespace f4m_140005980

// @f4 0x1400059d0
namespace f4m_1400059d0 {
struct EntryNode_1400059d0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1400059d0* apEntry);
extern "C" void FUN_140005280(void* apQueue, EntryNode_1400059d0* apEntry);

struct QueueSlot_1400059d0 {
    EntryNode_1400059d0* pHead;
    EntryNode_1400059d0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400059d0* apEntry) {
        FUN_140005280(this, apEntry);
    }
};

struct BucketQueue_1400059d0 {
    QueueSlot_1400059d0 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400059d0* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1400059d0 {
    uint64_t aHeader[17600];
    BucketQueue_1400059d0 ReleaseQueue;

    void Release(EntryNode_1400059d0* apEntry);
};

// src: PC_PDB_2019 0x1400059d0
void EntryDBBase_1400059d0::Release(EntryNode_1400059d0* apEntry) {
    if (FUN_141b6e100(apEntry)) {
        ReleaseQueue.Push(apEntry);
    }
}
}   // namespace f4m_1400059d0

// @f4 0x140005a20
namespace f4m_140005a20 {
extern bool FUN_141b6e100(const void *value);
extern uint8_t *DAT_1438ccfd8;

struct RingSlot_140005a20 {
  void FUN_140005140(const void *value);
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
};

struct IdxBits_140005a20 {
  uint32_t idx : 9;
  uint32_t rest : 23;
};

// addr: 0x140005a20
// src: reasoned update of the previous occupied slot in a pointer ring.
void FUN_140005a20(const void *value) {
  if (!value) return;
  uint8_t *data;
  data = DAT_1438ccfd8;
  if (!FUN_141b6e100(value)) return;
  unsigned int cur;
  cur = *(const uint32_t*)(0x243700 + data);
  uint64_t t = cur + 0x1ff;
  uint64_t idx;
  IdxBits_140005a20 *b = (IdxBits_140005a20*)&t;
  idx = b->idx;
  RingSlot_140005a20 *slot = (RingSlot_140005a20*)(((uint64_t*)(0x240700 + data)) + idx*3);
  slot->FUN_140005140(value);
}
}   // namespace f4m_140005a20

// @f4 0x140005a80
namespace f4m_140005a80 {
struct EntryNode_140005a80 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_140005a80* apEntry);
extern "C" void FUN_140005280(void* apQueue, EntryNode_140005a80* apEntry);

struct QueueSlot_140005a80 {
    EntryNode_140005a80* pHead;
    EntryNode_140005a80** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140005a80* apEntry) {
        FUN_140005280(this, apEntry);
    }
};

struct BucketQueue_140005a80 {
    QueueSlot_140005a80 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140005a80* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_140005a80 {
    uint64_t aHeader[17632];
    BucketQueue_140005a80 ReleaseQueue;
};

extern "C" EntryDBMgr_140005a80* DAT_1438ccfd0;

// src: PC_PDB_2019 0x140005a80
void ReleaseHandle_140005a80(EntryNode_140005a80* apEntry) {
    if (apEntry) {
        EntryDBMgr_140005a80* db = DAT_1438ccfd0;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_140005a80

// @f4 0x140005ae0
namespace f4m_140005ae0 {
extern "C" {
extern char FUN_1436cb104;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall FUN_1407cbd20(void* entry, void* data);
void __fastcall FUN_1407cbca0(void* data);
void __fastcall FUN_141b6d030(void* entry);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
void __fastcall FUN_1400051e0(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140005ae0 {
    volatile long v;
    explicit VolInt_140005ae0(long x) : v(x) {}
};

struct Entry_140005ae0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140005ae0 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_140005ae0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140005ae0 {
    uint8_t pad00[0x80];
    VolInt_140005ae0 kLock;
    uint32_t pad84;
    Entry_140005ae0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue_140005ae0 aQueues[0x80];

    void ReleaseEntry(Entry_140005ae0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140005ae0
void EntryDBBase_140005ae0::ReleaseEntry(Entry_140005ae0* apEntry, uint32_t auiSlot) {
    VolInt_140005ae0 desired((long)0x80000000);
    VolInt_140005ae0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_1407cbd20(apEntry, apEntry->kData)) {
            VolInt_140005ae0 des2((long)0x70000000);
            VolInt_140005ae0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140005ae0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140005ae0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140005ae0*>(&FUN_1436cb104);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140005ae0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_1407cbca0(apEntry->kData);
        if (apEntry) {
            FUN_141b6d030(apEntry);
            if (FUN_1438cce00 != 2) {
                FUN_141b0f450(FUN_1438cc980, &FUN_1438cce00);
            }
            FUN_141b0f2e0(FUN_1438cc980, apEntry, false);
        }
    } else {
        FUN_1400051e0(&aQueues[(auiSlot - 1) & 0x7f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140005ae0

// @f4 0x140005c60
namespace f4m_140005c60 {
extern "C" {
    extern char DAT_1436cb110;
    extern uint8_t DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    bool __fastcall FUN_141c81770(void* entry, void* data);
    void __fastcall FUN_141c816f0(void* data);
    void __fastcall FUN_141b6d030(void* entry);
    void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
    void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
    void __fastcall FUN_140005140(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140005c60 {
    volatile long v;
    explicit VolInt_140005c60(long x) : v(x) {}
};

struct Entry_140005c60 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140005c60 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_140005c60 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140005c60 {
    uint8_t pad00[0x80];
    VolInt_140005c60 kLock;
    uint32_t pad84;
    Entry_140005c60** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x240564];
    Queue_140005c60 aQueues[0x200];

    void ReleaseEntry(Entry_140005c60* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140005c60
void EntryDBBase_140005c60::ReleaseEntry(Entry_140005c60* apEntry, uint32_t auiSlot) {
    VolInt_140005c60 desired((long)0x80000000);
    VolInt_140005c60 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_141c81770(apEntry, apEntry->kData)) {
            VolInt_140005c60 des2((long)0x70000000);
            VolInt_140005c60 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140005c60** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140005c60* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140005c60*>(&DAT_1436cb110);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140005c60 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_141c816f0(apEntry->kData);
        if (apEntry) {
            FUN_141b6d030(apEntry);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, apEntry, false);
        }
    } else {
        FUN_140005140(&aQueues[(auiSlot - 1) & 0x1ffu], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140005c60

// @f4 0x140005de0
namespace f4m_140005de0 {
extern "C" {
extern char FUN_1436cb108;
bool __fastcall FUN_1427b6730(void* entry, void* data);
void __fastcall FUN_1427b66c0(void* data);
void* __fastcall FUN_1400034d0(void* entry, uint32_t flags);
void __fastcall FUN_140005320(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140005de0 {
    volatile long v;
    explicit VolInt_140005de0(long x) : v(x) {}
};

struct Entry_140005de0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140005de0 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_140005de0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140005de0 {
    uint8_t pad00[0x80];
    VolInt_140005de0 kLock;
    uint32_t pad84;
    Entry_140005de0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue_140005de0 aQueues[0x20];

    void ReleaseEntry(Entry_140005de0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140005de0
void EntryDBBase_140005de0::ReleaseEntry(Entry_140005de0* apEntry, uint32_t auiSlot) {
    VolInt_140005de0 desired((long)0x80000000);
    VolInt_140005de0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_1427b6730(apEntry, apEntry->kData)) {
            VolInt_140005de0 des2((long)0x70000000);
            VolInt_140005de0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140005de0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140005de0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140005de0*>(&FUN_1436cb108);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140005de0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_1427b66c0(apEntry->kData);
        if (apEntry) {
            FUN_1400034d0(apEntry, 1);
        }
    } else {
        FUN_140005320(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140005de0

// @f4 0x140005f30
namespace f4m_140005f30 {
extern "C" {
extern char FUN_1436cb10c;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall FUN_1414a61c0(void* entry, void* data);
void __fastcall FUN_1414a60f0(void* data);
void __fastcall FUN_141b6d030(void* entry);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
void __fastcall FUN_140005280(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140005f30 {
    volatile long v;
    explicit VolInt_140005f30(long x) : v(x) {}
};



struct Entry_140005f30 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140005f30 uiState;
    uint8_t pad10[0x10];
    void* kData;
};

struct Queue_140005f30 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140005f30 {
    uint8_t pad00[0x80];
    VolInt_140005f30 kLock;
    uint32_t pad84;
    Entry_140005f30** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x22564];
    Queue_140005f30 aQueues[0x20];

    void ReleaseEntry(Entry_140005f30* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or pushes it onto a release queue when locked.
// src: PC_PDB_2019 0x140005f30
void EntryDBBase_140005f30::ReleaseEntry(Entry_140005f30* apEntry, uint32_t auiSlot) {
    VolInt_140005f30 desired((long)0x80000000);
    VolInt_140005f30 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_1414a61c0(apEntry, apEntry->kData)) {
            VolInt_140005f30 des2((long)0x70000000);
            VolInt_140005f30 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140005f30** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140005f30* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140005f30*>(&FUN_1436cb10c);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140005f30 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_1414a60f0(&apEntry->kData);
        if (apEntry) {
            FUN_141b6d030(apEntry);
            if (FUN_1438cce00 != 2) {
                FUN_141b0f450(FUN_1438cc980, &FUN_1438cce00);
            }
            FUN_141b0f2e0(FUN_1438cc980, apEntry, false);
        }
    } else {
        FUN_140005280(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140005f30
