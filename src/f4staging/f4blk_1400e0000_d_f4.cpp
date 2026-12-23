// src/f4staging/f4blk_1400e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1400ed720
namespace f4m_1400ed720 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0800;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? static_cast<void*>(aLocal) : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x1400ed720
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abDeallocate) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abDeallocate) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace f4m_1400ed720

// @f4 0x1400edc60
namespace f4m_1400edc60 {
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);
void FUN_1400804c0(void* object, uint8_t value);

struct LockScope_1400edc60 {
    LockScope_1400edc60(void* lock) : held(lock) {
        FUN_141b109b0(lock);
    }
    ~LockScope_1400edc60() {
        if (held != 0)
            FUN_141b10c00(held);
    }
    void* held;
};

struct Node_1400edc60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t lock;
};

void FUN_1400edc60(Node_1400edc60* self)
{
    LockScope_1400edc60 scope(&self->lock);
    FUN_1400804c0(&self->unk08, 0xd4);
}
}   // namespace f4m_1400edc60

// @f4 0x1400edd10
namespace f4m_1400edd10 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct RingQueue_1400efcc0;
void* RingQueuePop_1400efcc0(RingQueue_1400efcc0* queue);

struct SpinWait
{
    uint32_t count;

    SpinWait() : count(0) {}

    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct SimpleLock
{
    uint32_t value;

    void Lock()
    {
        SpinWait spinWait;
        while (_InterlockedCompareExchange((long*)&value, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&value, 0);
    }
};

struct SimpleLocker
{
    SimpleLock* lock;

    SimpleLocker(SimpleLock* target) : lock(target) { lock->Lock(); }
    ~SimpleLocker()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct Resource_1400edd10
{
    uint32_t unk00;     // 00
    uint32_t unk04;     // 04
    uint32_t unk08;     // 08
    uint32_t flags;     // 0C

    uint32_t GetState() const { return flags & 0x70000000; }
    bool IsReady() const
    {
        uint32_t state = GetState();
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }

};

struct Task_1400edd10
{
    void* unk00;                    // 00
    void* unk08;                    // 08
    void* unk10;                    // 10
    Task_1400edd10* next;           // 18
    void* unk20;                    // 20
    void* unk28;                    // 28
    Task_1400edd10** slot;          // 30
    Resource_1400edd10* resource;   // 38
};

enum
{
    kTableSize = 0x2000,
    kTableMask = kTableSize - 1
};

struct RingQueue_1400efcc0
{
    Task_1400edd10* buffer[kTableSize];         // 00000
    __declspec(align(128)) uint32_t readIndex;  // 10000
    __declspec(align(128)) uint32_t reserved;   // 10080
    __declspec(align(128)) uint32_t writeIndex; // 10100
};

struct Manager_1400edd10
{
    Task_1400edd10* table[kTableSize];      // 00000
    Task_1400edd10* pending[4][kTableSize]; // 10000
    RingQueue_1400efcc0 queue;              // 50000
    Task_1400edd10* unk60180[0x6050];       // 60180
    SimpleLock lock;                        // 90400
    uint32_t unk90404;                      // 90404
    void* unk90408[0x12];                   // 90408
    Task_1400edd10* removed;                // 90498
    uint32_t count;                         // 904A0

    void FUN_1400f30d0(Task_1400edd10* task);
    bool FUN_1400edd10(Task_1400edd10** deferred);
};

bool Manager_1400edd10::FUN_1400edd10(Task_1400edd10** deferred)
{
    SimpleLocker locker(&lock);
    bool inserted = false;
    Task_1400edd10* task = (Task_1400edd10*)RingQueuePop_1400efcc0(&queue);
    while (task) {
        _mm_mfence();
        Resource_1400edd10* resource = task->resource;
        if (resource && resource->IsReady()) {
            FUN_1400f30d0(task);
            uint32_t index = (uint32_t)((uintptr_t)task->resource >> 4) & kTableMask;
            uint32_t found = kTableSize;
            for (uint32_t probes = kTableSize; found == kTableSize && probes; --probes) {
                Task_1400edd10* entry = table[index];
                if (!entry || entry == removed) {
                    found = index;
                }
                index = (index * 5 + 1) & kTableMask;
            }

            inserted = true;
            Task_1400edd10** slot = &table[found];
            task->slot = slot;
            *slot = task;
            ++count;
        } else {
            task->next = *deferred;
            *deferred = task;
        }
        task = (Task_1400edd10*)RingQueuePop_1400efcc0(&queue);
    }
    return inserted;
}
}   // namespace f4m_1400edd10

// @f4 0x1400ede80
namespace f4m_1400ede80 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400ede80 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1400ede80 {
    uint8_t pad00[0x18];
    StreamRequest_1400ede80* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1400ede80** ppSlot;
    Entry_1400ede80* pEntry;
};

struct LightLock_1400ede80 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400ede80 {
    LightLock_1400ede80* pLock;
    explicit AutoLightLock_1400ede80(LightLock_1400ede80& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400ede80() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_1400ede80* FUN_1400efd80(void* queue);
extern void FUN_1400f3160(void* streamer, BSResource::StreamRequest_1400ede80* req);

namespace BSResource {

struct Streamer_1400ede80 {
    StreamRequest_1400ede80* aTable[0x400];
    uint8_t padTable[0x8000];
    uint8_t kQueue[0x7400];
    LightLock_1400ede80 kLock;
    uint8_t padLock[0x94];
    StreamRequest_1400ede80* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_1400ede80** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1400ede80
bool Streamer_1400ede80::ConsumeToSchedule(StreamRequest_1400ede80** appDeadHead) {
    AutoLightLock_1400ede80 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_1400ede80* pReq = FUN_1400efd80(kQueue); pReq != 0; pReq = FUN_1400efd80(kQueue)) {
        _mm_mfence();
        Entry_1400ede80* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_1400f3160(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3ff);
                uint32_t slot = 0x400;
                uint32_t probes = 0x400;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_1400ede80* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3ff;
                    --probes;
                } while (slot == 0x400);
                bScheduled = true;
                StreamRequest_1400ede80** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace f4m_1400ede80

// @f4 0x1400edff0
namespace f4m_1400edff0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400edff0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1400edff0 {
    uint8_t pad00[0x18];
    StreamRequest_1400edff0* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1400edff0** ppSlot;
    Entry_1400edff0* pEntry;
};

struct LightLock_1400edff0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400edff0 {
    LightLock_1400edff0* pLock;
    explicit AutoLightLock_1400edff0(LightLock_1400edff0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400edff0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_1400edff0* FUN_1400efe40(void* queue);
extern void FUN_1400f31f0(void* streamer, BSResource::StreamRequest_1400edff0* req);

namespace BSResource {

struct Streamer_1400edff0 {
    StreamRequest_1400edff0* aTable[0x800];
    uint8_t padTable[0x10000];
    uint8_t kQueue[0xe400];
    LightLock_1400edff0 kLock;
    uint8_t padLock[0x94];
    StreamRequest_1400edff0* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_1400edff0** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1400edff0
bool Streamer_1400edff0::ConsumeToSchedule(StreamRequest_1400edff0** appDeadHead) {
    AutoLightLock_1400edff0 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_1400edff0* pReq = FUN_1400efe40(kQueue); pReq != 0; pReq = FUN_1400efe40(kQueue)) {
        _mm_mfence();
        Entry_1400edff0* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_1400f31f0(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x7ff);
                uint32_t slot = 0x800;
                uint32_t probes = 0x800;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_1400edff0* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7ff;
                    --probes;
                } while (slot == 0x800);
                bScheduled = true;
                StreamRequest_1400edff0** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace f4m_1400edff0
