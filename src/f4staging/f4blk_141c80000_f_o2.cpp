// src/f4staging/f4blk_141c80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>
#include <atomic>
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x141c8f420
namespace f4m_141c8f420 {
// src: PC_PDB_2019 0x141c8f420
//
// Release an entry from inside a read-locked visit: build a {entry, out} query, run it
// under the holder's read lock so the database resolves the entry, then if one came back
// and the release action accepts it, push it onto the tail of the release queue. Buckets
// are 24 bytes each and the live count follows the 512-bucket array, so the bucket is
// chosen from the count and releases cycle through the ring.

struct Entry;
struct Query;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_14000e6f0(void *apBucket, Entry *apEntry);
extern "C" void FUN_141c8f560(void *apLock, Query *apQuery);

extern "C" void *DAT_1458cd0a0;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];        // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88700];
    EntryBucketQueue ReleaseQueue;      // +0x88700
};

struct Query
{
    Entry  *m_pEntry;                   // +0x00
    Entry **m_ppOut;                    // +0x08
};

struct Lock
{
    char m_pad[0x80];
};

struct HolderA
{
    char  m_pad00[0x80];
    Lock  m_lock;                       // +0x80

    void Release(Entry *apEntry);
};

void HolderA::Release(Entry *apEntry)
{
    Entry *found = 0;

    Query query;
    query.m_pEntry = apEntry;
    query.m_ppOut  = &found;

    FUN_141c8f560(&m_lock, &query);

    if (found)
    {
        Entry *entry = found;
        EntryDBBase *db = (EntryDBBase *)DAT_1458cd0a0;

        if (FUN_141b6e100(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 511;

            Bucket *bucket = &queue.m_Buckets[a[0] & 511];
            FUN_14000e6f0(bucket, entry);
        }
    }
}
}   // namespace f4m_141c8f420

// @f4 0x141c8f4b0
namespace f4m_141c8f4b0 {
struct _141c8f4b0_VolInt {
    volatile long v;
    _141c8f4b0_VolInt() {}
    explicit _141c8f4b0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c8f4b0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c8f4b0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c8f610(_141c8f4b0_Lock* self, void* arg);
}


struct _141c8f4b0_Lock {
    _141c8f4b0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c8f4b0_Cas(&lock.v, cur + 1, cur);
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
            prev = _141c8f4b0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c8f4b0(void* arg);
};


void _141c8f4b0_Lock::WithReadLock_141c8f4b0(void* arg) {
    LockRead();
    FUN_141c8f610(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c8f4b0

// @f4 0x141c8f560
namespace f4m_141c8f560 {
struct _141c8f560_VolInt {
    volatile long v;
    _141c8f560_VolInt() {}
    explicit _141c8f560_VolInt(long x) : v(x) {}
};

static __forceinline long _141c8f560_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c8f560_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c8f700(_141c8f560_Lock* self, void* arg);
}


struct _141c8f560_Lock {
    _141c8f560_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c8f560_Cas(&lock.v, cur + 1, cur);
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
            prev = _141c8f560_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c8f560(void* arg);
};


void _141c8f560_Lock::WithReadLock_141c8f560(void* arg) {
    LockRead();
    FUN_141c8f700(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c8f560

// @f4 0x141c8f610
namespace f4m_141c8f610 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_141c8f610(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_141c8f610(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_141c8f610(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_140195840(void* extra, StatefulObject* object);
uint32_t FUN_141c90470(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4100;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_141c8f610(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4100 && TryAcquire_141c8f610(object)) {
            StatefulObject* current = objects->data[i];
            FUN_140195840(context->extra, current);
            result = FUN_141c90470(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_141c8f610

// @f4 0x141c8f700
namespace f4m_141c8f700 {
struct StreamedResource141c8f700 {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable141c8f700 {
    void* unk00;
    StreamedResource141c8f700** slots;
    uint32_t slotCount;

    void CopyLoadedResources_141c8f700(ResourceSlotTable141c8f700* target);
};

inline uint32_t AtomicCompareExchange141c8f700(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource141c8f700 DAT_1436d4100;
extern void FUN_140195840(StreamedResource141c8f700** dest, StreamedResource141c8f700* resource);

// src: reasoned name
void ResourceSlotTable141c8f700::CopyLoadedResources_141c8f700(ResourceSlotTable141c8f700* target)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource141c8f700* resource = slots[i];
        if (resource && resource != &DAT_1436d4100) {
            StreamedResource141c8f700* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange141c8f700(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                FUN_140195840(target->slots, slots[i]);
        }
    }
}
}   // namespace f4m_141c8f700

// @f4 0x141c8f7d0
namespace f4m_141c8f7d0 {
extern "C" void (__stdcall* const DAT_142c175b8)(unsigned long milliseconds);

struct QueueEntry {  // src: reasoned name from the intrusive next link
    uintptr_t payloadWord0;
    uintptr_t payloadWord1;
    uintptr_t payloadWord2;
    QueueEntry* next;
};

struct WorkQueue {  // src: reasoned name from the lock and linked-list endpoints
    long lock;
    QueueEntry* head;
    QueueEntry** tail;
};

struct WorkQueueRing {  // src: reasoned name from the wrapping queue index
    WorkQueue queues[512];
    unsigned long nextQueue;
};

void FUN_1400f1720(void* context, QueueEntry* entry, unsigned long queueIndex);

// src: reasoned name from draining the next queue in the rotation
void DrainNextWorkQueue(WorkQueueRing* ring, void** context) {
    unsigned long queueIndex;
    do {
        queueIndex = ring->nextQueue;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->nextQueue),
                                         (queueIndex + 1) & 511, queueIndex) != queueIndex);

    WorkQueue& queue = ring->queues[queueIndex];
    QueueEntry* entry = nullptr;
    for (;;) {
        unsigned int attempts = 0;
        while (_InterlockedCompareExchange(&queue.lock, 1, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                DAT_142c175b8(0);
            } else {
                DAT_142c175b8(1);
            }
        }

        _mm_mfence();
        bool removed;
        QueueEntry* head = queue.head;
        if (head) {
            entry = head;
            queue.head = head->next;
            head->next = nullptr;
            removed = true;
            if (!queue.head) {
                queue.tail = &queue.head;
            }
        } else {
            removed = false;
        }
        _mm_mfence();
        _InterlockedExchange(&queue.lock, 0);

        if (!removed) {
            return;
        }
        FUN_1400f1720(*context, entry, queueIndex);
    }
}
}   // namespace f4m_141c8f7d0

// @f4 0x141c8f8d0
namespace f4m_141c8f8d0 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;
        char pad_handle_array[0x18];

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    };
    HandleArray HandlesA;
    uint32_t BusyList;

    uint32_t FUN_141c8f8d0();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* FUN_14000e590(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool FUN_14000e330(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (FUN_14000e590(&streamer, resource, args)) {
                    FUN_14000e330(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* DAT_1458cd0a0;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::FUN_141c8f8d0()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = DAT_1458cd0a0;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace f4m_141c8f8d0

// @f4 0x141c8fa40
namespace f4m_141c8fa40 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_14000eea0(void*, void*, uint32_t);
}
extern void* DAT_1458cd0a0;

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

uint32_t FUN_141c8fa40(Group141c9e280* self, uint32_t* value)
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
                    FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, item2, *value);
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
}   // namespace f4m_141c8fa40

// @f4 0x141c8fc70
namespace f4m_141c8fc70 {
void FUN_141b6cff0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_141c8fc70(void* apArg1)
{
    FUN_141b6cff0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_141c8fc70

// @f4 0x141c8fcd0
namespace f4m_141c8fcd0 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_141c8fd40(void* p);
extern "C" uint8_t DAT_142e2dd98[];

struct _141c8fcd0_Derived;
extern "C" _141c8fcd0_Derived* DAT_1458cd0a0;

struct _141c8fcd0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _141c8fcd0_Base0() { FUN_141b6d0f0(this); }
};

struct _141c8fcd0_Base1 {
    uint8_t pad[0x8b680];
    _141c8fcd0_Base1() { FUN_141c8fd40(this); }
};

struct _141c8fcd0_Base2 {
    uint64_t val;
};

struct _141c8fcd0_Derived : public _141c8fcd0_Base0, public _141c8fcd0_Base1, public _141c8fcd0_Base2 {
    // src: reasoned name
    _141c8fcd0_Derived();
};

_141c8fcd0_Derived::_141c8fcd0_Derived() {
    _141c8fcd0_Base2* b = (_141c8fcd0_Base2*)((char*)this + 0x8b780);
    DAT_1458cd0a0 = b ? (_141c8fcd0_Derived*)((char*)b - 0x8b780) : 0;
    vtbl = DAT_142e2dd98;
}
}   // namespace f4m_141c8fcd0

// @f4 0x141c8fd40
namespace f4m_141c8fd40 {
// src: PC_PDB_2019 0x141c8fd40
// BSResource::EntryDBBase<...BSModelDB...>::EntryDBBase(): builds the entry cache, the streamer and the release queue.

class NiNode;

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    T* pObject;
};

// The cache lock: one volatile 4-byte word, zero when free (reasoned name).
class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock(volatile uint32_t init = 0) : lock(init) {}
    volatile uint32_t lock;
};

namespace BSModelDB {
struct DBTraits {
};
}

namespace BSResource {

struct DAP {
    static void* Allocate(uint32_t size);
};

struct EntryDBBaseUtil {
    EntryDBBaseUtil(bool abFlag) : head(0), maxQueued(8), flag(abFlag) {}
    void* head;           // +0x00
    uint32_t maxQueued;   // +0x08
    bool flag;            // +0x0c (set for the model database)
};

template <class Traits> class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class T, class CArgs>
class Entry {
};

template <class EntryT, class DB>
class RHandleType {
};

template <class HandleT, uint32_t SIZE>
class Streamer {
public:
    Streamer();
    char storage[0x88500];
};

template <class T, class CArgs, class Allocator, uint32_t SIZE>
struct EntryCacheTraits {
};

template <class Traits>
class REntryCache;

template <class T, class CArgs, class Allocator, uint32_t SIZE>
class REntryCache<EntryCacheTraits<T, CArgs, Allocator, SIZE> > {
public:
    REntryCache() : table(static_cast<void**>(Allocator::Allocate(SIZE * sizeof(void*)))), capacity(SIZE), mask(0), count(0), loadFactor(16), used(0)
    {
        memset(table, 0, SIZE * sizeof(void*));
    }
    BSNonReentrantSpinLock lock;   // +0x00
    void** table;                  // +0x08
    uint32_t capacity;             // +0x10
    uint32_t mask;                 // +0x14
    uint32_t count;                // +0x18
    uint32_t loadFactor;           // +0x1c
    uint32_t used;                 // +0x20
};

template <class EntryT, uint32_t SIZE>
class EntryBucketQueue {
public:
    struct Bucket {
        Bucket() : count(0), head(0), tail(&head) {}
        uint32_t count;
        EntryT* head;
        EntryT** tail;
    };
    EntryBucketQueue() : current(0) {}
    Bucket buckets[SIZE];
    uint32_t current;
};

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil, public BSModelDB::DBTraits {
public:
    typedef typename Traits::CArgs CArgs;
    typedef Entry<NiPointer<NiNode>, CArgs> EntryType;
protected:
    EntryDBBase();
public:
    __declspec(align(128)) REntryCache<EntryCacheTraits<NiPointer<NiNode>, CArgs, DAP, 64> > ECache;
    __declspec(align(128)) Streamer<RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >, 4096> EStreamer;
    __declspec(align(128)) EntryBucketQueue<EntryType, 512> ReleaseQueue;
};

template <class Traits>
EntryDBBase<Traits>::EntryDBBase() : EntryDBBaseUtil(true)
{
}

template class EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > >;

}
}   // namespace f4m_141c8fd40

// @f4 0x141c8fe20
namespace f4m_141c8fe20 {
void FUN_141c8fe40(void* apThis);

void* FUN_141c8fe20(void* apThis)
{
	FUN_141c8fe40(apThis);
	return apThis;
}
}   // namespace f4m_141c8fe20

// @f4 0x141c8fe40
namespace f4m_141c8fe40 {
struct _141c8fe40_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _141c8fe40_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _141c8fe40_Ring {
    void* buf[8192];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _141c8fe40_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_14000dc20(_141c8fe40_Ring* r, _141c8fe40_Entry* e);

struct LockFreeEntryMap_141c8fe40 {
    _141c8fe40_Entry entries[4096];
    _141c8fe40_Ring ring1;
    _141c8fe40_Ring ring2;

    LockFreeEntryMap_141c8fe40();
};

// Initializes the lock-free entry map and enqueues all 4096 free entries.
// src: reasoned name
LockFreeEntryMap_141c8fe40::LockFreeEntryMap_141c8fe40() {
    for (int i = 0; i < 4096; ++i) {
        FUN_14000dc20(&ring2, &entries[i]);
    }
}
}   // namespace f4m_141c8fe40
