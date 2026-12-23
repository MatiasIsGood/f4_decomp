// src/f4staging/f4blk_1407a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407a92a0
namespace f4m_1407a92a0 {
struct EntryNode_1407a92a0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407a92a0* apEntry);
extern "C" void FUN_14010b3d0(void* apQueue, EntryNode_1407a92a0* apEntry);

struct QueueSlot_1407a92a0 {
    EntryNode_1407a92a0* pHead;
    EntryNode_1407a92a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a92a0* apEntry) {
        FUN_14010b3d0(this, apEntry);
    }
};

struct BucketQueue_1407a92a0 {
    QueueSlot_1407a92a0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a92a0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a92a0 {
    uint64_t aHeader[10464];
    BucketQueue_1407a92a0 ReleaseQueue;

    void Release(EntryNode_1407a92a0* apEntry) {
        if (FUN_141b6e100(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a92a0* DAT_145a077c8;

struct LockCtx_1407a92a0 {
    void* pArg;
    EntryNode_1407a92a0** ppOutEntry;
};

extern "C" void FUN_1407a9520(void* apLock, LockCtx_1407a92a0* apCtx);

struct CacheOwner_1407a92a0 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a92a0
void CacheOwner_1407a92a0::CachedForEach(void* apArg) {
    EntryNode_1407a92a0* pEntry = 0;
    LockCtx_1407a92a0 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    FUN_1407a9520(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a92a0

// @f4 0x1407a9320
namespace f4m_1407a9320 {
struct EntryNode_1407a9320 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407a9320* apEntry);
extern "C" void FUN_14010b3d0(void* apQueue, EntryNode_1407a9320* apEntry);

struct QueueSlot_1407a9320 {
    EntryNode_1407a9320* pHead;
    EntryNode_1407a9320** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a9320* apEntry) {
        FUN_14010b3d0(this, apEntry);
    }
};

struct BucketQueue_1407a9320 {
    QueueSlot_1407a9320 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a9320* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a9320 {
    uint64_t aHeader[10464];
    BucketQueue_1407a9320 ReleaseQueue;

    void Release(EntryNode_1407a9320* apEntry) {
        if (FUN_141b6e100(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a9320* DAT_145a077c8;

struct LockCtx_1407a9320 {
    void* pArg;
    EntryNode_1407a9320** ppOutEntry;
};

extern "C" void FUN_1407a97e0(void* apLock, LockCtx_1407a9320* apCtx);

struct CacheOwner_1407a9320 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a9320
void CacheOwner_1407a9320::CachedForEach(void* apArg) {
    EntryNode_1407a9320* pEntry = 0;
    LockCtx_1407a9320 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    FUN_1407a97e0(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a9320

// @f4 0x1407a93a0
namespace f4m_1407a93a0 {
struct EntryNode_1407a93a0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407a93a0* apEntry);
extern "C" void FUN_14010b3d0(void* apQueue, EntryNode_1407a93a0* apEntry);

struct QueueSlot_1407a93a0 {
    EntryNode_1407a93a0* pHead;
    EntryNode_1407a93a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a93a0* apEntry) {
        FUN_14010b3d0(this, apEntry);
    }
};

struct BucketQueue_1407a93a0 {
    QueueSlot_1407a93a0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a93a0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a93a0 {
    uint64_t aHeader[10464];
    BucketQueue_1407a93a0 ReleaseQueue;

    void Release(EntryNode_1407a93a0* apEntry) {
        if (FUN_141b6e100(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a93a0* DAT_145a077c8;

struct LockCtx_1407a93a0 {
    void* pArg;
    EntryNode_1407a93a0** ppOutEntry;
};

extern "C" void FUN_1407a95d0(void* apLock, LockCtx_1407a93a0* apCtx);

struct CacheOwner_1407a93a0 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a93a0
void CacheOwner_1407a93a0::CachedForEach(void* apArg) {
    EntryNode_1407a93a0* pEntry = 0;
    LockCtx_1407a93a0 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    FUN_1407a95d0(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a93a0

// @f4 0x1407a9420
namespace f4m_1407a9420 {
struct EntryNode_1407a9420 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407a9420* apEntry);
extern "C" void FUN_14010b3d0(void* apQueue, EntryNode_1407a9420* apEntry);

struct QueueSlot_1407a9420 {
    EntryNode_1407a9420* pHead;
    EntryNode_1407a9420** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a9420* apEntry) {
        FUN_14010b3d0(this, apEntry);
    }
};

struct BucketQueue_1407a9420 {
    QueueSlot_1407a9420 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a9420* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a9420 {
    uint64_t aHeader[10464];
    BucketQueue_1407a9420 ReleaseQueue;

    void Release(EntryNode_1407a9420* apEntry) {
        if (FUN_141b6e100(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a9420* DAT_145a077c8;

struct LockCtx_1407a9420 {
    void* pArg;
    EntryNode_1407a9420** ppOutEntry;
};

extern "C" void FUN_1407a9730(void* apLock, LockCtx_1407a9420* apCtx);

struct CacheOwner_1407a9420 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a9420
void CacheOwner_1407a9420::CachedForEach(void* apArg) {
    EntryNode_1407a9420* pEntry = 0;
    LockCtx_1407a9420 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    FUN_1407a9730(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a9420

// @f4 0x1407a94a0
namespace f4m_1407a94a0 {
struct EntryNode_1407a94a0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407a94a0* apEntry);
extern "C" void FUN_14010b3d0(void* apQueue, EntryNode_1407a94a0* apEntry);

struct QueueSlot_1407a94a0 {
    EntryNode_1407a94a0* pHead;
    EntryNode_1407a94a0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407a94a0* apEntry) {
        FUN_14010b3d0(this, apEntry);
    }
};

struct BucketQueue_1407a94a0 {
    QueueSlot_1407a94a0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407a94a0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407a94a0 {
    uint64_t aHeader[10464];
    BucketQueue_1407a94a0 ReleaseQueue;

    void Release(EntryNode_1407a94a0* apEntry) {
        if (FUN_141b6e100(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_1407a94a0* DAT_145a077c8;

struct LockCtx_1407a94a0 {
    void* pArg;
    EntryNode_1407a94a0** ppOutEntry;
};

extern "C" void FUN_1407a9680(void* apLock, LockCtx_1407a94a0* apCtx);

struct CacheOwner_1407a94a0 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x1407a94a0
void CacheOwner_1407a94a0::CachedForEach(void* apArg) {
    EntryNode_1407a94a0* pEntry = 0;
    LockCtx_1407a94a0 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    FUN_1407a9680(&uiLock, &ctx);
    if (pEntry) {
        DAT_145a077c8->Release(pEntry);
    }
}
}   // namespace f4m_1407a94a0

// @f4 0x1407a9520
namespace f4m_1407a9520 {
struct _1407a9520_VolInt {
    volatile long v;
    _1407a9520_VolInt() {}
    explicit _1407a9520_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a9520_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a9520_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407a9890(_1407a9520_Lock* self, void* arg);
}


struct _1407a9520_Lock {
    _1407a9520_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a9520_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407a9520_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a9520(void* arg);
};


void _1407a9520_Lock::WithReadLock_1407a9520(void* arg) {
    LockRead();
    FUN_1407a9890(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a9520

// @f4 0x1407a95d0
namespace f4m_1407a95d0 {
struct _1407a95d0_VolInt {
    volatile long v;
    _1407a95d0_VolInt() {}
    explicit _1407a95d0_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a95d0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a95d0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407a9980(_1407a95d0_Lock* self, void* arg);
}


struct _1407a95d0_Lock {
    _1407a95d0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a95d0_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407a95d0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a95d0(void* arg);
};


void _1407a95d0_Lock::WithReadLock_1407a95d0(void* arg) {
    LockRead();
    FUN_1407a9980(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a95d0

// @f4 0x1407a9680
namespace f4m_1407a9680 {
struct _1407a9680_VolInt {
    volatile long v;
    _1407a9680_VolInt() {}
    explicit _1407a9680_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a9680_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a9680_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407a9a70(_1407a9680_Lock* self, void* arg);
}


struct _1407a9680_Lock {
    _1407a9680_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a9680_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407a9680_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a9680(void* arg);
};


void _1407a9680_Lock::WithReadLock_1407a9680(void* arg) {
    LockRead();
    FUN_1407a9a70(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a9680

// @f4 0x1407a9730
namespace f4m_1407a9730 {
struct _1407a9730_VolInt {
    volatile long v;
    _1407a9730_VolInt() {}
    explicit _1407a9730_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a9730_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a9730_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407a9b60(_1407a9730_Lock* self, void* arg);
}


struct _1407a9730_Lock {
    _1407a9730_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a9730_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407a9730_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a9730(void* arg);
};


void _1407a9730_Lock::WithReadLock_1407a9730(void* arg) {
    LockRead();
    FUN_1407a9b60(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a9730

// @f4 0x1407a97e0
namespace f4m_1407a97e0 {
struct _1407a97e0_VolInt {
    volatile long v;
    _1407a97e0_VolInt() {}
    explicit _1407a97e0_VolInt(long x) : v(x) {}
};

static __forceinline long _1407a97e0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407a97e0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1407a9c30(_1407a97e0_Lock* self, void* arg);
}


struct _1407a97e0_Lock {
    _1407a97e0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407a97e0_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407a97e0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1407a97e0(void* arg);
};


void _1407a97e0_Lock::WithReadLock_1407a97e0(void* arg) {
    LockRead();
    FUN_1407a9c30(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407a97e0

// @f4 0x1407a9890
namespace f4m_1407a9890 {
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

inline long AtomicCompareExchange_1407a9890(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407a9890(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407a9890(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_1407ab230(void* extra, StatefulObject* object);
uint32_t FUN_1407ab530(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc8;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407a9890(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc8 && TryAcquire_1407a9890(object)) {
            StatefulObject* current = objects->data[i];
            FUN_1407ab230(context->extra, current);
            result = FUN_1407ab530(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407a9890

// @f4 0x1407a9980
namespace f4m_1407a9980 {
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

inline long AtomicCompareExchange_1407a9980(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407a9980(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407a9980(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_1407ab230(void* extra, StatefulObject* object);
uint32_t FUN_1407ab6b0(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc8;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407a9980(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc8 && TryAcquire_1407a9980(object)) {
            StatefulObject* current = objects->data[i];
            FUN_1407ab230(context->extra, current);
            result = FUN_1407ab6b0(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407a9980

// @f4 0x1407a9a70
namespace f4m_1407a9a70 {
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

inline long AtomicCompareExchange_1407a9a70(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407a9a70(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407a9a70(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_1407ab230(void* extra, StatefulObject* object);
uint32_t FUN_1407ab770(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc8;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407a9a70(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc8 && TryAcquire_1407a9a70(object)) {
            StatefulObject* current = objects->data[i];
            FUN_1407ab230(context->extra, current);
            result = FUN_1407ab770(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407a9a70

// @f4 0x1407a9b60
namespace f4m_1407a9b60 {
struct StreamedResource1407a9b60 {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable1407a9b60 {
    void* unk00;
    StreamedResource1407a9b60** slots;
    uint32_t slotCount;

    void CopyLoadedResources_1407a9b60(ResourceSlotTable1407a9b60* target);
};

inline uint32_t AtomicCompareExchange1407a9b60(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource1407a9b60 DAT_1436d4fc8;
extern void FUN_1407ab230(StreamedResource1407a9b60** dest, StreamedResource1407a9b60* resource);

// src: reasoned name
void ResourceSlotTable1407a9b60::CopyLoadedResources_1407a9b60(ResourceSlotTable1407a9b60* target)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource1407a9b60* resource = slots[i];
        if (resource && resource != &DAT_1436d4fc8) {
            StreamedResource1407a9b60* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange1407a9b60(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                FUN_1407ab230(target->slots, slots[i]);
        }
    }
}
}   // namespace f4m_1407a9b60

// @f4 0x1407a9c30
namespace f4m_1407a9c30 {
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

inline long AtomicCompareExchange_1407a9c30(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1407a9c30(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1407a9c30(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_1407ab230(void* extra, StatefulObject* object);
uint32_t FUN_1407ab5f0(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4fc8;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1407a9c30(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4fc8 && TryAcquire_1407a9c30(object)) {
            StatefulObject* current = objects->data[i];
            FUN_1407ab230(context->extra, current);
            result = FUN_1407ab5f0(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1407a9c30

// @f4 0x1407a9d20
namespace f4m_1407a9d20 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_1407a9d20(const uintptr_t* node) {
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
}   // namespace f4m_1407a9d20

// @f4 0x1407a9d90
namespace f4m_1407a9d90 {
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

void FUN_14010c210(void* context, QueueNode* node, uint32_t index);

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
void FUN_1407a9d90(SlotRing* ring, Owner* owner)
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
        FUN_14010c210(owner->context, node, index);
    }
}
}   // namespace f4m_1407a9d90

// @f4 0x1407a9ea0
namespace f4m_1407a9ea0 {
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

extern void FUN_1407aa430(TreeNode** root, TreeNode* node);
extern void FUN_1407aa3c0(TreeNode** root, TreeNode* node);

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
bool FUN_1407a9ea0(TreeNode** root, TreeNode** node, TreeNode** parent)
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
            FUN_1407aa430(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_1407aa3c0(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1407a9ea0

// @f4 0x1407a9fe0
namespace f4m_1407a9fe0 {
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

extern void FUN_1407aa3c0(TreeNode** root, TreeNode* node);
extern void FUN_1407aa430(TreeNode** root, TreeNode* node);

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
bool FUN_1407a9fe0(TreeNode** root, TreeNode** node, TreeNode** parent)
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
            FUN_1407aa3c0(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        FUN_1407aa430(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1407a9fe0
