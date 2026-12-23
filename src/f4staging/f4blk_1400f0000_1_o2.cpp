// src/f4staging/f4blk_1400f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1400f1020
#pragma push_macro("MemoryManager_1400f1020")
namespace f4m_1400f1020 {
// addr: 0x1400f1020
// src: public symbol PC_PDB_2019 0x1400f1020, Scaleform allocator realloc

struct SysAllocMalloc_1400f1020;

#define MemoryManager_1400f1020 MemoryManager
class MemoryManager_1400f1020
{
    friend void* FUN_1400f1020(SysAllocMalloc_1400f1020* self, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    void Deallocate(void* p, bool aligned);
    static void* Alloc_1400f1020(unsigned char size, unsigned char align);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1400f1020 DAT_1438cc980;

inline void* MemoryManager_1400f1020::Alloc_1400f1020(unsigned char size, unsigned char align)
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, align, true);
}

struct SysAllocMalloc_1400f1020
{
    void* vtbl;
    void* pad;
};

void* FUN_1400f1020(SysAllocMalloc_1400f1020* self, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align)
{
    if (newSize == oldSize)
        return oldPtr;
    void* p = MemoryManager_1400f1020::Alloc_1400f1020((unsigned char)newSize, (unsigned char)align);
    if (p)
    {
        memcpy(p, oldPtr, oldSize < newSize ? oldSize : newSize);
        if (oldPtr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_1400f1020::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(oldPtr, true);
        }
    }
    return p;
}
}   // namespace f4m_1400f1020
#pragma pop_macro("MemoryManager_1400f1020")

// @f4 0x1400f1100
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1400f1100 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_1400f32f0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1400f1100(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_1400f32f0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1400f1100
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400f1250
namespace f4m_1400f1250 {
class MemoryManager;

struct ReferencedResourceStorage1400f1250 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14066c580(ReferencedResourceStorage1400f1250* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1400f1250(ReferencedResourceStorage1400f1250* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_14066c580(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1400f1250

// @f4 0x1400f12a0
namespace f4m_1400f12a0 {
class MemoryManager;

struct ReferencedResourceStorage1400f12a0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14066bc00(ReferencedResourceStorage1400f12a0* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1400f12a0(ReferencedResourceStorage1400f12a0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_14066bc00(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1400f12a0

// @f4 0x1400f12f0
namespace f4m_1400f12f0 {
class NiTexture;

template <class T>
class NiPointer
{
public:
    T* pObject;
};

namespace BSTextureDB
{
    struct DBTraits
    {
    };
}

namespace BSResource
{
    struct EntryBase
    {
        uint64_t unk00;   // 0x00
        uint64_t unk08;   // 0x08
        uint64_t unk10;   // 0x10
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        Entry* pNext;        // 0x18
        T Data;              // 0x20
        uint32_t UserFlags;  // 0x28
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        E* pHead;       // 0x00
        E** ppTail;     // 0x08
        uint64_t unk10; // 0x10
    };

    // Queues of entries waiting to be released, one per frame slot.
    template <class E, unsigned int N>
    class EntryBucketQueue
    {
    public:
        void Push(E* apEntry)
        {
            unsigned int previous = uiCurrentBucket + (N - 1);
            const unsigned int* pPrevious = &previous;
            Buckets[*pPrevious & (N - 1)].Push(apEntry);
        }

        EntryQueue<E> Buckets[N];   // 0x000
        unsigned int uiCurrentBucket;  // N * 0x18
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        uint64_t unk00;   // 0x00
        uint64_t unk08;   // 0x08
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public BSTextureDB::DBTraits
    {
        typedef Entry<NiPointer<NiTexture>, typename Traits::CArgs> EntryType;

        void Release(EntryType* apEntry);

        // The release queue lives at +0x22600, after the entry cache and the streamer.
        EntryBucketQueue<EntryType, 64>& GetReleaseQueue()
        {
            return *reinterpret_cast<EntryBucketQueue<EntryType, 64>*>(reinterpret_cast<uint8_t*>(this) + 0x22600);
        }
    };

    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > TextureDBTraits;

    // Hands an entry whose last reference went away to the release queue of the previous frame slot.
    // src: PC_PDB_2019 0x1400f12f0
    template <>
    void EntryDBBase<TextureDBTraits>::Release(EntryType* apEntry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            GetReleaseQueue().Push(apEntry);
    }
}
}   // namespace f4m_1400f12f0

// @f4 0x1400f1340
namespace f4m_1400f1340 {
struct EntryNode_1400f1340 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1400f1340* apEntry);
extern "C" void FUN_1400f04e0(void* apQueue, EntryNode_1400f1340* apEntry);

struct QueueSlot_1400f1340 {
    EntryNode_1400f1340* pHead;
    EntryNode_1400f1340** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400f1340* apEntry) {
        FUN_1400f04e0(this, apEntry);
    }
};

struct BucketQueue_1400f1340 {
    QueueSlot_1400f1340 Buckets[4];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400f1340* apEntry) {
        uint32_t s = uiStep + (4U - 1U);
        Buckets[s & (4U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1400f1340 {
    uint64_t aHeader[73920];
    BucketQueue_1400f1340 ReleaseQueue;

    void Release(EntryNode_1400f1340* apEntry);
};

// src: PC_PDB_2019 0x1400f1340
void EntryDBBase_1400f1340::Release(EntryNode_1400f1340* apEntry) {
    if (FUN_141b6e100(apEntry)) {
        ReleaseQueue.Push(apEntry);
    }
}
}   // namespace f4m_1400f1340

// @f4 0x1400f1390
namespace f4m_1400f1390 {
struct EntryNode_1400f1390 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1400f1390* apEntry);
extern "C" void FUN_1400f0620(void* apQueue, EntryNode_1400f1390* apEntry);

struct QueueSlot_1400f1390 {
    EntryNode_1400f1390* pHead;
    EntryNode_1400f1390** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400f1390* apEntry) {
        FUN_1400f0620(this, apEntry);
    }
};

struct BucketQueue_1400f1390 {
    QueueSlot_1400f1390 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400f1390* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1400f1390 {
    uint64_t aHeader[8896];
    BucketQueue_1400f1390 ReleaseQueue;

    void Release(EntryNode_1400f1390* apEntry);
};

// src: PC_PDB_2019 0x1400f1390
void EntryDBBase_1400f1390::Release(EntryNode_1400f1390* apEntry) {
    if (FUN_141b6e100(apEntry)) {
        ReleaseQueue.Push(apEntry);
    }
}
}   // namespace f4m_1400f1390

// @f4 0x1400f1480
namespace f4m_1400f1480 {
struct EntryNode_1400f1480 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1400f1480* apEntry);
extern "C" void FUN_1400f04e0(void* apQueue, EntryNode_1400f1480* apEntry);

struct QueueSlot_1400f1480 {
    EntryNode_1400f1480* pHead;
    EntryNode_1400f1480** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400f1480* apEntry) {
        FUN_1400f04e0(this, apEntry);
    }
};

struct BucketQueue_1400f1480 {
    QueueSlot_1400f1480 Buckets[4];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400f1480* apEntry) {
        uint32_t s = uiStep + (4U - 1U);
        Buckets[s & (4U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1400f1480 {
    uint64_t aHeader[73952];
    BucketQueue_1400f1480 ReleaseQueue;
};

extern "C" EntryDBMgr_1400f1480* DAT_1458d08a8;

// src: PC_PDB_2019 0x1400f1480
void ReleaseHandle_1400f1480(EntryNode_1400f1480* apEntry) {
    if (apEntry) {
        EntryDBMgr_1400f1480* db = DAT_1458d08a8;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_1400f1480

// @f4 0x1400f14e0
namespace f4m_1400f14e0 {
struct EntryNode_1400f14e0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1400f14e0* apEntry);
extern "C" void FUN_1400f0620(void* apQueue, EntryNode_1400f14e0* apEntry);

struct QueueSlot_1400f14e0 {
    EntryNode_1400f14e0* pHead;
    EntryNode_1400f14e0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400f14e0* apEntry) {
        FUN_1400f0620(this, apEntry);
    }
};

struct BucketQueue_1400f14e0 {
    QueueSlot_1400f14e0 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400f14e0* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1400f14e0 {
    uint64_t aHeader[8928];
    BucketQueue_1400f14e0 ReleaseQueue;
};

extern "C" EntryDBMgr_1400f14e0* DAT_1458d08a0;

// src: PC_PDB_2019 0x1400f14e0
void ReleaseHandle_1400f14e0(EntryNode_1400f14e0* apEntry) {
    if (apEntry) {
        EntryDBMgr_1400f14e0* db = DAT_1458d08a0;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_1400f14e0

// @f4 0x1400f1540
namespace f4m_1400f1540 {
struct EntryNode_1400f1540 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1400f1540* apEntry);
extern "C" void FUN_1400f06c0(void* apQueue, EntryNode_1400f1540* apEntry);

struct QueueSlot_1400f1540 {
    EntryNode_1400f1540* pHead;
    EntryNode_1400f1540** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400f1540* apEntry) {
        FUN_1400f06c0(this, apEntry);
    }
};

struct BucketQueue_1400f1540 {
    QueueSlot_1400f1540 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400f1540* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1400f1540 {
    uint64_t aHeader[17632];
    BucketQueue_1400f1540 ReleaseQueue;
};

extern "C" EntryDBMgr_1400f1540* DAT_1458d0800;

// src: PC_PDB_2019 0x1400f1540
void ReleaseHandle_1400f1540(EntryNode_1400f1540* apEntry) {
    if (apEntry) {
        EntryDBMgr_1400f1540* db = DAT_1458d0800;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_1400f1540

// @f4 0x1400f15a0
namespace f4m_1400f15a0 {
extern "C" {
extern char FUN_1436d4358;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall FUN_14035d320(void* entry, void* data);
void __fastcall FUN_14035d2a0(void* data);
void __fastcall FUN_141b6d030(void* entry);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
void __fastcall FUN_1400f0440(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_1400f15a0 {
    volatile long v;
    explicit VolInt_1400f15a0(long x) : v(x) {}
};

struct Entry_1400f15a0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_1400f15a0 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_1400f15a0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_1400f15a0 {
    uint8_t pad00[0x80];
    VolInt_1400f15a0 kLock;
    uint32_t pad84;
    Entry_1400f15a0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x7e4];
    Queue_1400f15a0 aQueues[0x80];

    void ReleaseEntry(Entry_1400f15a0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400f15a0
void EntryDBBase_1400f15a0::ReleaseEntry(Entry_1400f15a0* apEntry, uint32_t auiSlot) {
    VolInt_1400f15a0 desired((long)0x80000000);
    VolInt_1400f15a0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_14035d320(apEntry, apEntry->kData)) {
            VolInt_1400f15a0 des2((long)0x70000000);
            VolInt_1400f15a0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_1400f15a0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_1400f15a0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_1400f15a0*>(&FUN_1436d4358);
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
        VolInt_1400f15a0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_14035d2a0(apEntry->kData);
        if (apEntry) {
            FUN_141b6d030(apEntry);
            if (FUN_1438cce00 != 2) {
                FUN_141b0f450(FUN_1438cc980, &FUN_1438cce00);
            }
            FUN_141b0f2e0(FUN_1438cc980, apEntry, false);
        }
    } else {
        FUN_1400f0440(&aQueues[(auiSlot - 1) & 0x7f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_1400f15a0

// @f4 0x1400f1720
namespace f4m_1400f1720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1436d4100[];

bool FUN_141c8dc20(void*, void*);
void FUN_141c8dbf0(void*);
void FUN_141b6d030(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_14000e6f0(void*, void*);

struct Queue_1400f1720
{
    uint8_t bytes[0x18];
};

struct NiRefObject_1400f1720
{
    virtual void vf0(int);
    virtual void vf1();
    int refCount;
};

struct REntry_1400f1720
{
    uint32_t hash;
    uint8_t pad04[8];
    volatile long state;
    uint8_t pad10[0x10];
    NiRefObject_1400f1720* node;
};

struct EntryDBBase_1400f1720
{
    uint8_t pad00[0x80];
    volatile long lock;
    uint8_t pad84[4];
    REntry_1400f1720** table;
    uint32_t size;
    uint32_t usedCount;
    uint32_t freeCount;
    uint8_t pad9c[0x88600 - 0x9c];
    Queue_1400f1720 queues[512];
};

struct VLong
{
    volatile long v;
};

void FUN_1400f1720(EntryDBBase_1400f1720* apDB, REntry_1400f1720* apEntry, uint32_t auiStep)
{
    VLong exchange;
    exchange.v = (long)0x80000000;
    VLong comparand;
    comparand.v = 0;

    long old = _InterlockedCompareExchange(&apDB->lock, exchange.v, comparand.v);
    if (old == 0)
    {
        _mm_mfence();
        int result = 2;
        
        if (FUN_141c8dc20(apEntry, (uint8_t*)apEntry + 0x20))
        {
            exchange.v = 0x70000000;
            comparand.v = 0x40000000;
            if (_InterlockedCompareExchange(&apEntry->state, exchange.v, comparand.v) == 0x40000000)
            {
                uint32_t size = apDB->size;
                uint32_t idx = apEntry->hash & (size - 1);
                uint32_t mask = size - 1;
                REntry_1400f1720** table = apDB->table;
                result = 3;
                int remaining = (int)((uint32_t)(apDB->size));
                do
                {
                    REntry_1400f1720* p = table[idx];
                    if (p == apEntry)
                    {
                        table[idx] = (REntry_1400f1720*)DAT_1436d4100;
                        ++apDB->usedCount;
                        --apDB->freeCount;
                        result = 0;
                        break;
                    }
                    if (p == 0)
                        remaining = 1;
                    else
                        idx = (idx * 5 + 1) & mask;
                } while (--remaining != 0);
            }
        }
        _mm_mfence();
        exchange.v = 0;
        auto t1 = exchange.v;
        _InterlockedExchange(&apDB->lock, t1);
        if (result == 0 || result == 3)
        {
            FUN_141c8dbf0((uint8_t*)apEntry + 0x20);
            if (apEntry)
            {
                NiRefObject_1400f1720* node = apEntry->node;
                if (node)
                {
                    long newRef = _InterlockedDecrement((long*)&node->refCount);
                    if (newRef == 0)
                        node->vf1();
                }
                FUN_141b6d030(apEntry);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, apEntry, 0);
            }
            return;
        }
    }

    const uint32_t& queueIndex = (auiStep - 1) & 0x1ff;
    FUN_14000e6f0(&apDB->queues[queueIndex], apEntry);
}
}   // namespace f4m_1400f1720

// @f4 0x1400f18b0
namespace f4m_1400f18b0 {
extern "C" {
extern char FUN_1436d4350;
bool __fastcall FUN_14066c100(void* entry, void* data);
void __fastcall FUN_14066c090(void* data);
void* __fastcall FUN_1400ec2b0(void* entry, uint32_t flags);
void __fastcall FUN_1400f0580(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_1400f18b0 {
    volatile long v;
    explicit VolInt_1400f18b0(long x) : v(x) {}
};

struct Entry_1400f18b0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_1400f18b0 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_1400f18b0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_1400f18b0 {
    uint8_t pad00[0x80];
    VolInt_1400f18b0 kLock;
    uint32_t pad84;
    Entry_1400f18b0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x10564];
    Queue_1400f18b0 aQueues[0x20];

    void ReleaseEntry(Entry_1400f18b0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400f18b0
void EntryDBBase_1400f18b0::ReleaseEntry(Entry_1400f18b0* apEntry, uint32_t auiSlot) {
    VolInt_1400f18b0 desired((long)0x80000000);
    VolInt_1400f18b0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_14066c100(apEntry, apEntry->kData)) {
            VolInt_1400f18b0 des2((long)0x70000000);
            VolInt_1400f18b0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_1400f18b0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_1400f18b0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_1400f18b0*>(&FUN_1436d4350);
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
        VolInt_1400f18b0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_14066c090(apEntry->kData);
        if (apEntry) {
            FUN_1400ec2b0(apEntry, 1);
        }
    } else {
        FUN_1400f0580(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_1400f18b0

// @f4 0x1400f1a00
namespace f4m_1400f1a00 {
extern "C" {
extern char DAT_1436d4354;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
bool __fastcall FUN_14035c450(void* entry, void* data);
void __fastcall FUN_14035c3f0(void* data);
void __fastcall FUN_14035c240(void* data);
void __fastcall FUN_141b6d030(void* entry);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
void __fastcall FUN_1400f04e0(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_1400f1a00 {
    volatile long v;
    explicit VolInt_1400f1a00(long x) : v(x) {}
};

struct Entry_1400f1a00 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_1400f1a00 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_1400f1a00 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_1400f1a00 {
    uint8_t pad00[0x80];
    VolInt_1400f1a00 kLock;
    uint32_t pad84;
    Entry_1400f1a00** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x90564];
    Queue_1400f1a00 aQueues[0x4];

    void ReleaseEntry(Entry_1400f1a00* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400f1a00
void EntryDBBase_1400f1a00::ReleaseEntry(Entry_1400f1a00* apEntry, uint32_t auiSlot) {
    VolInt_1400f1a00 desired((long)0x80000000);
    VolInt_1400f1a00 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_14035c450(apEntry, apEntry->kData)) {
            VolInt_1400f1a00 des2((long)0x70000000);
            VolInt_1400f1a00 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_1400f1a00** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_1400f1a00* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_1400f1a00*>(&DAT_1436d4354);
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
        VolInt_1400f1a00 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_14035c3f0(apEntry->kData);
        if (apEntry) {
            FUN_14035c240(apEntry->kData);
            FUN_141b6d030(apEntry);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, apEntry, false);
        }
    } else {
        FUN_1400f04e0(&aQueues[(auiSlot - 1) & 3], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_1400f1a00

// @f4 0x1400f1b80
namespace f4m_1400f1b80 {
extern "C" {
extern char FUN_1436d434c;
bool __fastcall FUN_14066b6c0(void* entry, void* data);
void __fastcall FUN_14066b650(void* data);
void* __fastcall FUN_1400ec360(void* entry, uint32_t flags);
void __fastcall FUN_1400f0620(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_1400f1b80 {
    volatile long v;
    explicit VolInt_1400f1b80(long x) : v(x) {}
};

struct Entry_1400f1b80 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_1400f1b80 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_1400f1b80 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_1400f1b80 {
    uint8_t pad00[0x80];
    VolInt_1400f1b80 kLock;
    uint32_t pad84;
    Entry_1400f1b80** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x11564];
    Queue_1400f1b80 aQueues[0x20];

    void ReleaseEntry(Entry_1400f1b80* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400f1b80
void EntryDBBase_1400f1b80::ReleaseEntry(Entry_1400f1b80* apEntry, uint32_t auiSlot) {
    VolInt_1400f1b80 desired((long)0x80000000);
    VolInt_1400f1b80 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_14066b6c0(apEntry, apEntry->kData)) {
            VolInt_1400f1b80 des2((long)0x70000000);
            VolInt_1400f1b80 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_1400f1b80** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_1400f1b80* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_1400f1b80*>(&FUN_1436d434c);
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
        VolInt_1400f1b80 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_14066b650(apEntry->kData);
        if (apEntry) {
            FUN_1400ec360(apEntry, 1);
        }
    } else {
        FUN_1400f0620(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_1400f1b80

// @f4 0x1400f1f00
namespace f4m_1400f1f00 {
// addr: 0x1400f1f00
// src: PC_PDB_2019 0x1400f1f00
// src: public symbol name, PC_PDB_2019 0x1400f1f00

// BSFixedString
struct BSFixedString_1400f1f00
{
    const char* pData;

    ~BSFixedString_1400f1f00() { FUN_141b41e60(); }

    // release
    void FUN_141b41e60() throw();
};

// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType
struct ArgsType_1400f1f00
{
    uint64_t uiData[3];

    ~ArgsType_1400f1f00() { FUN_14035c100(); }

    // destructor body
    void FUN_14035c100() throw();
};

// BSResource::EntryBase
struct EntryBase_1400f1f00;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_1400f1f00* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1400f1f00
{
    EntryBase_1400f1f00* pHead;
    EntryBase_1400f1f00* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_1400f04e0(EntryBase_1400f1f00* apEntry) throw();
};

// BSResource::EntryDB for combined cell geometry models
struct EntryDB_1400f1f00
{
    uint8_t pad00000[0x90700];
    EntryQueue_1400f1f00 queues[4];
    uint32_t uiQueueIndex;
};

extern EntryDB_1400f1f00* DAT_1458d08a8;

// BSResource::RHandleType
struct RHandle_1400f1f00
{
    EntryBase_1400f1f00* pEntry;

    RHandle_1400f1f00(EntryBase_1400f1f00* apEntry) : pEntry(apEntry) {}

    ~RHandle_1400f1f00()
    {
        EntryBase_1400f1f00* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1400f1f00* pDB = DAT_1458d08a8;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 3;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~3u);
                ((EntryQueue_1400f1f00*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->FUN_1400f04e0(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_1400f1f00
{
    ArgsType_1400f1f00 args;
    BSFixedString_1400f1f00 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_1400f1f00
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint64_t uiPad10;
    StreamRequest_1400f1f00* pNext;
    uint8_t pad20[0x18];
    EntryBase_1400f1f00* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_1400f1f00
{
    StreamRequest_1400f1f00* cells[0x2000];
    uint8_t areas[0x200];

    // Add
    void FUN_1400ed090(StreamRequest_1400f1f00* apObject) throw();
};

// resource streamer with 4096 request slots
struct Streamer_1400f1f00
{
    StreamRequest_1400f1f00* pTable[0x2000];
    StreamRequest_1400f1f00 objects[0x1000];
    PtrMultiProdCons_1400f1f00 freeList;
    PtrMultiProdCons_1400f1f00 queue;
    CArgs_1400f1f00 cargs[0x1000];

    // ReleaseRequest
    void ReleaseRequest(StreamRequest_1400f1f00* apReq)
    {
        RHandle_1400f1f00 kHandle(apReq->pEntry);
        apReq->pEntry = 0;

        cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_1400f1f00();

        queue.FUN_1400ed090(apReq);
    }

    // ReleaseRequestList
    void FUN_1400f1f00(StreamRequest_1400f1f00*& apHead);
};

void Streamer_1400f1f00::FUN_1400f1f00(StreamRequest_1400f1f00*& apHead)
{
    StreamRequest_1400f1f00* pReq = apHead;
    while (pReq)
    {
        StreamRequest_1400f1f00* pNext = pReq->pNext;
        ReleaseRequest(pReq);
        pReq = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_1400f1f00
