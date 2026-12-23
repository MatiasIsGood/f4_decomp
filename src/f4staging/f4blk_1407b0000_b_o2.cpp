// src/f4staging/f4blk_1407b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407bb050
namespace f4m_1407bb050 {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t readerState; };
struct LookupRequest { const ResourceKey& key; Resource*& found; };
struct DeferredQueue { uint32_t lock; Resource* first; Resource** tail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* DAT_145a40070;
void FUN_1407bb410(ResourceIndex* index, LookupRequest* request);
bool FUN_141b6e100(Resource* resource);
void FUN_14010b510(DeferredQueue* queue, Resource* resource);

struct ResourceCollection {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void FUN_1407bb050(const ResourceKey& key);
};

void ResourceCollection::FUN_1407bb050(const ResourceKey& key) {
    Resource* resource = 0;
    LookupRequest request = {key, resource};
    FUN_1407bb410(&index, &request);
    Resource* found = resource;
    if (found) {
        ResourceManager* manager = DAT_145a40070;
        if (FUN_141b6e100(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            FUN_14010b510(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace f4m_1407bb050

// @f4 0x1407bb0d0
namespace f4m_1407bb0d0 {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t readerState; };
struct LookupRequest { const ResourceKey& key; Resource*& found; };
struct DeferredQueue { uint32_t lock; Resource* first; Resource** tail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* DAT_145a40070;
void FUN_1407bb360(ResourceIndex* index, LookupRequest* request);
bool FUN_141b6e100(Resource* resource);
void FUN_14010b510(DeferredQueue* queue, Resource* resource);

struct ResourceCollection {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void FUN_1407a94a0(const ResourceKey& key);
};

void ResourceCollection::FUN_1407a94a0(const ResourceKey& key) {
    Resource* resource = 0;
    LookupRequest request = {key, resource};
    FUN_1407bb360(&index, &request);
    Resource* found = resource;
    if (found) {
        ResourceManager* manager = DAT_145a40070;
        if (FUN_141b6e100(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            FUN_14010b510(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace f4m_1407bb0d0

// @f4 0x1407bb150
namespace f4m_1407bb150 {
struct _1407bb150_VolInt {
    volatile long v;
    _1407bb150_VolInt() {}
    explicit _1407bb150_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb150_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb150_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407bb4c0(_1407bb150_Lock* self, void* arg);
}


struct _1407bb150_Lock {
    _1407bb150_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb150_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb150_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb150(void* arg);
};


void _1407bb150_Lock::WithReadLock_1407bb150(void* arg) {
    LockRead();
    FUN_1407bb4c0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb150

// @f4 0x1407bb200
namespace f4m_1407bb200 {
struct _1407bb200_VolInt {
    volatile long v;
    _1407bb200_VolInt() {}
    explicit _1407bb200_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb200_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb200_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407bb5c0(_1407bb200_Lock* self, void* arg);
}


struct _1407bb200_Lock {
    _1407bb200_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb200_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb200_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb200(void* arg);
};


void _1407bb200_Lock::WithReadLock_1407bb200(void* arg) {
    LockRead();
    FUN_1407bb5c0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb200

// @f4 0x1407bb2b0
namespace f4m_1407bb2b0 {
struct _1407bb2b0_VolInt {
    volatile long v;
    _1407bb2b0_VolInt() {}
    explicit _1407bb2b0_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb2b0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb2b0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407bb6b0(_1407bb2b0_Lock* self, void* arg);
}


struct _1407bb2b0_Lock {
    _1407bb2b0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb2b0_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb2b0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb2b0(void* arg);
};


void _1407bb2b0_Lock::WithReadLock_1407bb2b0(void* arg) {
    LockRead();
    FUN_1407bb6b0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb2b0

// @f4 0x1407bb360
namespace f4m_1407bb360 {
struct _1407bb360_VolInt {
    volatile long v;
    _1407bb360_VolInt() {}
    explicit _1407bb360_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb360_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb360_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407bb7a0(_1407bb360_Lock* self, void* arg);
}


struct _1407bb360_Lock {
    _1407bb360_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb360_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb360_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb360(void* arg);
};


void _1407bb360_Lock::WithReadLock_1407bb360(void* arg) {
    LockRead();
    FUN_1407bb7a0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb360

// @f4 0x1407bb410
namespace f4m_1407bb410 {
struct _1407bb410_VolInt {
    volatile long v;
    _1407bb410_VolInt() {}
    explicit _1407bb410_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bb410_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bb410_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407bb890(_1407bb410_Lock* self, void* arg);
}


struct _1407bb410_Lock {
    _1407bb410_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bb410_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407bb410_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407bb410(void* arg);
};


void _1407bb410_Lock::WithReadLock_1407bb410(void* arg) {
    LockRead();
    FUN_1407bb890(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407bb410

// @f4 0x1407bb4c0
namespace f4m_1407bb4c0 {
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

struct KeyedObject {
    void* key;
};

struct KeyedObjectHolder {
    KeyedObject* object;
};

struct VisitSource {
    uint8_t unknown00[0x20];
    KeyedObjectHolder* holder;
};

struct VisitExtra {
    VisitSource* source;
};

struct KeyCounter {
    void* key;
    uint32_t count;
};

struct CountingVisitContext {
    KeyCounter* counter;
    VisitExtra* extra;
};

inline long AtomicCompareExchange_1407bb4c0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407bb4c0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407bb4c0(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_1407bcdb0(VisitExtra* extra, StatefulObject* object);
extern StatefulObject DAT_1436d4fc4;

// src: reasoned name (acquires each loaded element, visits it, and counts the visits whose source object has the counter's key)
void CountAcquiredStatefulObjects_1407bb4c0(StatefulObjectArray* objects, CountingVisitContext* context)
{
    for (uint32_t i = 0; i < objects->size; ++i) {
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc4 && TryAcquire_1407bb4c0(object)) {
            FUN_1407bcdb0(context->extra, objects->data[i]);
            KeyCounter* counter = context->counter;
            KeyedObjectHolder* holder = context->extra->source->holder;
            if (holder && holder->object && holder->object->key == counter->key)
                ++counter->count;
        }
    }
}
}   // namespace f4m_1407bb4c0

// @f4 0x1407bb5c0
namespace f4m_1407bb5c0 {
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

inline long AtomicCompareExchange_1407bb5c0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407bb5c0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407bb5c0(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_1407bcdb0(void* extra, StatefulObject* object);
uint32_t FUN_1407bd010(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc4;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407bb5c0(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc4 && TryAcquire_1407bb5c0(object)) {
            StatefulObject* current = objects->data[i];
            FUN_1407bcdb0(context->extra, current);
            result = FUN_1407bd010(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407bb5c0

// @f4 0x1407bb6b0
namespace f4m_1407bb6b0 {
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

inline long AtomicCompareExchange_1407bb6b0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407bb6b0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407bb6b0(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_1407bcdb0(void* extra, StatefulObject* object);
uint32_t FUN_1407bd190(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc4;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407bb6b0(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc4 && TryAcquire_1407bb6b0(object)) {
            StatefulObject* current = objects->data[i];
            FUN_1407bcdb0(context->extra, current);
            result = FUN_1407bd190(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407bb6b0

// @f4 0x1407bb7a0
namespace f4m_1407bb7a0 {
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

inline long AtomicCompareExchange_1407bb7a0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407bb7a0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407bb7a0(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_1407bcdb0(void* extra, StatefulObject* object);
uint32_t FUN_1407bd250(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc4;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407bb7a0(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc4 && TryAcquire_1407bb7a0(object)) {
            StatefulObject* current = objects->data[i];
            FUN_1407bcdb0(context->extra, current);
            result = FUN_1407bd250(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407bb7a0

// @f4 0x1407bb890
namespace f4m_1407bb890 {
struct StreamedResource1407bb890 {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable1407bb890 {
    void* unk00;
    StreamedResource1407bb890** slots;
    uint32_t slotCount;

    void CopyLoadedResources_1407bb890(ResourceSlotTable1407bb890* target);
};

inline uint32_t AtomicCompareExchange1407bb890(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource1407bb890 DAT_1436d4fc4;
extern void FUN_1407bcdb0(StreamedResource1407bb890** dest, StreamedResource1407bb890* resource);

// src: reasoned name
void ResourceSlotTable1407bb890::CopyLoadedResources_1407bb890(ResourceSlotTable1407bb890* target)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource1407bb890* resource = slots[i];
        if (resource && resource != &DAT_1436d4fc4) {
            StreamedResource1407bb890* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange1407bb890(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                FUN_1407bcdb0(target->slots, slots[i]);
        }
    }
}
}   // namespace f4m_1407bb890

// @f4 0x1407bb960
namespace f4m_1407bb960 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_1407bb960(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_1407bb960

// @f4 0x1407bb9d0
namespace f4m_1407bb9d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_14010c390(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_1407bb9d0(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_14010c390(owner->context, node, index);
    }
}
}   // namespace f4m_1407bb9d0

// @f4 0x1407bbac0
namespace f4m_1407bbac0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_1407bc050(TreeNode** root, TreeNode* node);
extern void FUN_1407bbfe0(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool FUN_1407bbac0(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_1407bc050(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_1407bbfe0(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1407bbac0

// @f4 0x1407bbc00
namespace f4m_1407bbc00 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_1407bbfe0(TreeNode** root, TreeNode* node);
extern void FUN_1407bc050(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool FUN_1407bbc00(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_1407bbfe0(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        FUN_1407bc050(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1407bbc00

// @f4 0x1407bbd40
namespace f4m_1407bbd40 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool FUN_1407bbd40(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1407bbd40

// @f4 0x1407bbe90
namespace f4m_1407bbe90 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool FUN_1407bbe90(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1407bbe90

// @f4 0x1407bbfe0
namespace f4m_1407bbfe0 {
struct TaggedTreeNode1407bbfe0 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode1407bbfe0* left;
    TaggedTreeNode1407bbfe0* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_1407bbfe0(TaggedTreeNode1407bbfe0*& root, TaggedTreeNode1407bbfe0* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode1407bbfe0* pivot = node->right;
    TaggedTreeNode1407bbfe0* parent = reinterpret_cast<TaggedTreeNode1407bbfe0*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode1407bbfe0* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_1407bbfe0
