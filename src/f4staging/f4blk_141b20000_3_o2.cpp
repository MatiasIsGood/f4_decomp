// src/f4staging/f4blk_141b20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x141b23010
namespace f4m_141b23010 {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<OtherEventEnabledEvent>*, BSTEventSink<OtherEventEnabledEvent>*>: tells whether two items are the same.
struct BSTEventSinkOtherEventEnabledEventEqualFunctor {
    bool operator()(const BSTEventSinkOtherEventEnabledEvent* a, const BSTEventSinkOtherEventEnabledEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkOtherEventEnabledEventPtrArray& array, BSTEventSinkOtherEventEnabledEvent*& key, BSTEventSinkOtherEventEnabledEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkOtherEventEnabledEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b23010

// @f4 0x141b23070
namespace f4m_141b23070 {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkOtherEventEnabledEventPtrArray& array, BSTEventSinkOtherEventEnabledEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkOtherEventEnabledEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b23070

// @f4 0x141b230d0
namespace f4m_141b230d0 {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<UserEventEnabledEvent>*, BSTEventSink<UserEventEnabledEvent>*>: tells whether two items are the same.
struct BSTEventSinkUserEventEnabledEventEqualFunctor {
    bool operator()(const BSTEventSinkUserEventEnabledEvent* a, const BSTEventSinkUserEventEnabledEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkUserEventEnabledEventPtrArray& array, BSTEventSinkUserEventEnabledEvent*& key, BSTEventSinkUserEventEnabledEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkUserEventEnabledEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b230d0

// @f4 0x141b23130
namespace f4m_141b23130 {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkUserEventEnabledEventPtrArray& array, BSTEventSinkUserEventEnabledEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkUserEventEnabledEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b23130

// @f4 0x141b23190
namespace f4m_141b23190 {
struct SpinLock_141b23190 {
    volatile uint32_t owningThread;
    volatile long lockCount;
};

struct LayerEntry_141b23190 {
    uint32_t userFlags;
    uint32_t otherFlags;
};

struct EventData_141b23190 {
    uint32_t newFlags;
    uint32_t oldFlags;
    uint32_t sender;
    __forceinline EventData_141b23190(uint32_t n, uint32_t o, uint32_t s) : newFlags(n), oldFlags(o), sender(s) {}
};

struct BSInputEnableManager_141b23190 {
    uint8_t pad00[0x08];
    uint8_t userSource[0x58];
    uint8_t otherSource[0xb0];
    SpinLock_141b23190 cacheLock;
    uint32_t cachedUser;
    uint32_t cachedOther;
    uint8_t pad120[0x08];
    SpinLock_141b23190 layerLock;
    LayerEntry_141b23190* layers;
    uint8_t pad138[0x08];
    uint32_t layerCount;
};

struct LayerCtx_141b23190 {
    const uint32_t* index;
    BSInputEnableManager_141b23190* mgr;
};

extern "C" {
void FUN_1400244d0(SpinLock_141b23190* lock, const char* name);
void FUN_141b222a0(BSInputEnableManager_141b23190* mgr);
void FUN_141b24ad0(void* source, const EventData_141b23190& ev);
void FUN_141b247d0(void* source, const EventData_141b23190& ev);
}

struct SpinLockGuard_141b23190 {
    SpinLock_141b23190* lock;
    __forceinline SpinLockGuard_141b23190(SpinLock_141b23190& lk) : lock(&lk) {
        FUN_1400244d0(lock, nullptr);
    }
    __forceinline ~SpinLockGuard_141b23190() {
        if (lock) {
            long cur = lock->lockCount;
            if (cur - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->lockCount, 0, cur);
            } else {
                _InterlockedDecrement(&lock->lockCount);
            }
        }
    }
};

static __forceinline bool ApplyLayerOp_141b23190(const LayerCtx_141b23190* ctx) {
    uint32_t idx = *ctx->index;
    BSInputEnableManager_141b23190* mgr = ctx->mgr;
    bool ok = (idx < mgr->layerCount);
    if (ok) {
        *reinterpret_cast<uint64_t*>(&mgr->layers[idx]) = 0xffffffffffffffffULL;
    }
    return ok;
}

// Resets input enable layer flags under lock, refreshes cached results, and notifies listeners.
// src: PC_PDB_2019 0x141b23190
void ResetInputLayerFlags_141b23190(BSInputEnableManager_141b23190* self, const LayerCtx_141b23190* ctx, uint32_t sender) {
    uint32_t oldUser = 0;
    uint32_t newUser = 0;
    uint32_t oldOther = 0;
    uint32_t newOther = 0;
    {
        SpinLockGuard_141b23190 g1(self->layerLock);
        if (ApplyLayerOp_141b23190(ctx)) {
            SpinLockGuard_141b23190 g2(self->cacheLock);
            oldUser = self->cachedUser;
            oldOther = self->cachedOther;
            FUN_141b222a0(self);
            newUser = self->cachedUser;
            newOther = self->cachedOther;
        }
    }
    if (oldUser != newUser) {
        FUN_141b24ad0(self->userSource, EventData_141b23190(newUser, oldUser, sender));
    }
    if (oldOther != newOther) {
        FUN_141b247d0(self->otherSource, EventData_141b23190(newOther, oldOther, sender));
    }
}
}   // namespace f4m_141b23190

// @f4 0x141b232e0
namespace f4m_141b232e0 {
struct SpinLock_141b232e0 {
    volatile uint32_t owningThread;
    volatile long lockCount;
};

struct LayerEntry_141b232e0 {
    uint32_t userFlags;
    uint32_t otherFlags;
};

struct EventData_141b232e0 {
    uint32_t newFlags;
    uint32_t oldFlags;
    uint32_t sender;
    __forceinline EventData_141b232e0(uint32_t n, uint32_t o, uint32_t s) : newFlags(n), oldFlags(o), sender(s) {}
};

struct BSInputEnableManager_141b232e0 {
    uint8_t pad00[0x08];
    uint8_t userSource[0x58];
    uint8_t otherSource[0xb0];
    SpinLock_141b232e0 cacheLock;
    uint32_t cachedUser;
    uint32_t cachedOther;
    uint8_t pad120[0x08];
    SpinLock_141b232e0 layerLock;
    LayerEntry_141b232e0* layers;
    uint8_t pad138[0x08];
    uint32_t layerCount;
};

struct LayerCtx_141b232e0 {
    const uint32_t* index;
    BSInputEnableManager_141b232e0* mgr;
    const uint32_t* mask;
    const bool* enable;
};

extern "C" {
void FUN_1400244d0(SpinLock_141b232e0* lock, const char* name);
void FUN_141b222a0(BSInputEnableManager_141b232e0* mgr);
void FUN_141b24ad0(void* source, const EventData_141b232e0& ev);
void FUN_141b247d0(void* source, const EventData_141b232e0& ev);
}

struct SpinLockGuard_141b232e0 {
    SpinLock_141b232e0* lock;
    __forceinline SpinLockGuard_141b232e0(SpinLock_141b232e0& lk) : lock(&lk) {
        FUN_1400244d0(lock, nullptr);
    }
    __forceinline ~SpinLockGuard_141b232e0() {
        if (lock) {
            long cur = lock->lockCount;
            if (cur - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->lockCount, 0, cur);
            } else {
                _InterlockedDecrement(&lock->lockCount);
            }
        }
    }
};

static __forceinline bool ApplyLayerOp_141b232e0(const LayerCtx_141b232e0* ctx) {
    uint32_t idx = *ctx->index;
    BSInputEnableManager_141b232e0* mgr = ctx->mgr;
    bool ok = (idx < mgr->layerCount);
    if (ok) {
        uint32_t mask = *ctx->mask;
        LayerEntry_141b232e0* entry = &mgr->layers[idx];
        if (*ctx->enable) {
            entry->userFlags |= mask;
        } else {
            entry->userFlags &= ~mask;
        }
    }
    return ok;
}

// Updates user input enable layer flags under lock, refreshes cached results, and notifies listeners.
// src: PC_PDB_2019 0x141b232e0
void UpdateInputLayerUserFlags_141b232e0(BSInputEnableManager_141b232e0* self, const LayerCtx_141b232e0* ctx, uint32_t sender) {
    uint32_t oldUser = 0;
    uint32_t newUser = 0;
    uint32_t oldOther = 0;
    uint32_t newOther = 0;
    {
        SpinLockGuard_141b232e0 g1(self->layerLock);
        if (ApplyLayerOp_141b232e0(ctx)) {
            SpinLockGuard_141b232e0 g2(self->cacheLock);
            oldUser = self->cachedUser;
            oldOther = self->cachedOther;
            FUN_141b222a0(self);
            newUser = self->cachedUser;
            newOther = self->cachedOther;
        }
    }
    if (oldUser != newUser) {
        FUN_141b24ad0(self->userSource, EventData_141b232e0(newUser, oldUser, sender));
    }
    if (oldOther != newOther) {
        FUN_141b247d0(self->otherSource, EventData_141b232e0(newOther, oldOther, sender));
    }
}
}   // namespace f4m_141b232e0

// @f4 0x141b236e0
namespace f4m_141b236e0 {
struct SpinLock_141b236e0 {
    volatile uint32_t owningThread;
    volatile long lockCount;
};

struct LayerEntry_141b236e0 {
    uint32_t userFlags;
    uint32_t otherFlags;
};

struct EventData_141b236e0 {
    uint32_t newFlags;
    uint32_t oldFlags;
    uint32_t sender;
    __forceinline EventData_141b236e0(uint32_t n, uint32_t o, uint32_t s) : newFlags(n), oldFlags(o), sender(s) {}
};

struct BSInputEnableManager_141b236e0 {
    uint8_t pad00[0x08];
    uint8_t userSource[0x58];
    uint8_t otherSource[0xb0];
    SpinLock_141b236e0 cacheLock;
    uint32_t cachedUser;
    uint32_t cachedOther;
    uint8_t pad120[0x08];
    SpinLock_141b236e0 layerLock;
    LayerEntry_141b236e0* layers;
    uint8_t pad138[0x08];
    uint32_t layerCount;
};

struct LayerCtx_141b236e0 {
    const uint32_t* index;
    BSInputEnableManager_141b236e0* mgr;
    const uint32_t* mask;
    const bool* enable;
};

extern "C" {
void FUN_1400244d0(SpinLock_141b236e0* lock, const char* name);
void FUN_141b222a0(BSInputEnableManager_141b236e0* mgr);
void FUN_141b24ad0(void* source, const EventData_141b236e0& ev);
void FUN_141b247d0(void* source, const EventData_141b236e0& ev);
}

struct SpinLockGuard_141b236e0 {
    SpinLock_141b236e0* lock;
    __forceinline SpinLockGuard_141b236e0(SpinLock_141b236e0& lk) : lock(&lk) {
        FUN_1400244d0(lock, nullptr);
    }
    __forceinline ~SpinLockGuard_141b236e0() {
        if (lock) {
            long cur = lock->lockCount;
            if (cur - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->lockCount, 0, cur);
            } else {
                _InterlockedDecrement(&lock->lockCount);
            }
        }
    }
};

static __forceinline bool ApplyLayerOp_141b236e0(const LayerCtx_141b236e0* ctx) {
    uint32_t idx = *ctx->index;
    BSInputEnableManager_141b236e0* mgr = ctx->mgr;
    bool ok = (idx < mgr->layerCount);
    if (ok) {
        uint32_t mask = *ctx->mask;
        LayerEntry_141b236e0* entry = &mgr->layers[idx];
        if (*ctx->enable) {
            entry->otherFlags |= mask;
        } else {
            entry->otherFlags &= ~mask;
        }
    }
    return ok;
}

// Updates other input enable layer flags under lock, refreshes cached results, and notifies listeners.
// src: PC_PDB_2019 0x141b236e0
void UpdateInputLayerOtherFlags_141b236e0(BSInputEnableManager_141b236e0* self, const LayerCtx_141b236e0* ctx, uint32_t sender) {
    uint32_t oldUser = 0;
    uint32_t newUser = 0;
    uint32_t oldOther = 0;
    uint32_t newOther = 0;
    {
        SpinLockGuard_141b236e0 g1(self->layerLock);
        if (ApplyLayerOp_141b236e0(ctx)) {
            SpinLockGuard_141b236e0 g2(self->cacheLock);
            oldUser = self->cachedUser;
            oldOther = self->cachedOther;
            FUN_141b222a0(self);
            newUser = self->cachedUser;
            newOther = self->cachedOther;
        }
    }
    if (oldUser != newUser) {
        FUN_141b24ad0(self->userSource, EventData_141b236e0(newUser, oldUser, sender));
    }
    if (oldOther != newOther) {
        FUN_141b247d0(self->otherSource, EventData_141b236e0(newOther, oldOther, sender));
    }
}
}   // namespace f4m_141b236e0

// @f4 0x141b23850
namespace f4m_141b23850 {
// FUN_141b23850: initialises an empty heap-allocated BSTArray (allocator block, then element
// count).

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_base);

struct EmptyHeapArray
{
    EmptyHeapArray* FUN_141b23850();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

EmptyHeapArray* EmptyHeapArray::FUN_141b23850()
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_141b23850

// @f4 0x141b23870
namespace f4m_141b23870 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b23870: construct the array allocator and base, then return it.
void* FUN_141b23870(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b23870

// @f4 0x141b23890
namespace f4m_141b23890 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b23890: construct the array allocator and base, then return it.
void* FUN_141b23890(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b23890

// @f4 0x141b238b0
namespace f4m_141b238b0 {
// Constructs an array and fills it through FUN_141b24290 with the two given values (count and initial value).

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // allocator constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // array base constructor

struct FilledArray
{
	FilledArray* FUN_141b238b0(uint32_t a_first, uint32_t a_second);
	void FUN_141b24290(uint32_t a_first, uint32_t a_second);  // fill

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

FilledArray* FilledArray::FUN_141b238b0(uint32_t a_first, uint32_t a_second)
{
	FUN_141b10fd0(&allocator);
	FUN_141b10d00(&base);
	FUN_141b24290(a_first, a_second);
	return this;
}
}   // namespace f4m_141b238b0

// @f4 0x141b23900
namespace f4m_141b23900 {
void FUN_141b24310(void*, int, int);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_141b23900(void* apArg1, int apArg2, int apArg3)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    FUN_141b24310(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_141b23900

// @f4 0x141b23950
namespace f4m_141b23950 {
void FUN_141b243b0(void*, int, int);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_141b23950(void* apArg1, int apArg2, int apArg3)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    FUN_141b243b0(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_141b23950

// @f4 0x141b23a20
namespace f4m_141b23a20 {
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
struct LockedLists141B23A20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B23A20();
};

// Starts unlocked with empty lists.
LockedLists141B23A20::LockedLists141B23A20() : flag(false)
{
}
}   // namespace f4m_141b23a20

// @f4 0x141b23a90
namespace f4m_141b23a90 {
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
struct LockedLists141B23A90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B23A90();
};

// Starts unlocked with empty lists.
LockedLists141B23A90::LockedLists141B23A90() : flag(false)
{
}
}   // namespace f4m_141b23a90

// @f4 0x141b23b00
namespace f4m_141b23b00 {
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
struct LockedLists141B23B00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B23B00();
};

// Starts unlocked with empty lists.
LockedLists141B23B00::LockedLists141B23B00() : flag(false)
{
}
}   // namespace f4m_141b23b00

// @f4 0x141b23bc0
namespace f4m_141b23bc0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_141b23bc0 {
    uint32_t unk00;
    uint32_t pad04;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" BSFixedString_141b23bc0* FUN_141b23bc0(BSFixedString_141b23bc0* self, const BSFixedString_141b23bc0* other)
{
    self->unk00 = other->unk00;
    FUN_141b41d70(&self->unk08, &other->unk08);
    self->unk10 = other->unk10;
    self->unk14 = other->unk14;
    return self;
}
}   // namespace f4m_141b23bc0

// @f4 0x141b23c00
namespace f4m_141b23c00 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct Cls_141b23c00 {
    uint32_t unk00;
    uint32_t pad04;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Cls_141b23c00* FUN_141b23c00(Cls_141b23c00* self, uint32_t value, const void* other, uint32_t arg4, uint32_t arg5)
{
    self->unk00 = value;
    FUN_141b41d70(&self->unk08, other);
    self->unk10 = arg4;
    self->unk14 = arg5;
    return self;
}
}   // namespace f4m_141b23c00

// @f4 0x141b23eb0
namespace f4m_141b23eb0 {
struct StringLeaf_141b23eb0 {
    char* text;                          
};

struct StringMid_141b23eb0 {
    StringLeaf_141b23eb0* leaf;          
};

struct RootObject_141b23eb0 {
    void* unk00;                         
    StringMid_141b23eb0* mid;            
};

struct FixedStringData_141b23eb0 {
    void* unk00;                         
};

extern int DAT_1458d4178;
extern FixedStringData_141b23eb0 DAT_1458d4170;
extern char DAT_142c4bb83[];
extern uint8_t DAT_142b57d10;

extern void FUN_141b41d40(FixedStringData_141b23eb0* self, const char* str);
extern FixedStringData_141b23eb0& FUN_141b41e70(FixedStringData_141b23eb0* self, const char* str);
extern FixedStringData_141b23eb0& FUN_141b41ed0(FixedStringData_141b23eb0* self, const FixedStringData_141b23eb0& other);
extern void FUN_142936bcc(void* target);

FixedStringData_141b23eb0& FUN_141b23eb0(RootObject_141b23eb0* root, FixedStringData_141b23eb0& dest)
{
    char* text = root->mid->leaf->text;
    if (text != 0)
        return FUN_141b41e70(&dest, text);

    int flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    return FUN_141b41ed0(&dest, DAT_1458d4170);
}
}   // namespace f4m_141b23eb0

// @f4 0x141b23f20
namespace f4m_141b23f20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0b660[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b23f20(void** self, uint32_t flags) {
    *self = DAT_142e0b660;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b23f20

// @f4 0x141b23f70
namespace f4m_141b23f70 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141b23f70(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141b23f70(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b23f70

// @f4 0x141b23fd0
namespace f4m_141b23fd0 {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkOtherEventEnabledEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkOtherEventEnabledEventPtrArray::Add(BSTEventSinkOtherEventEnabledEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkOtherEventEnabledEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkOtherEventEnabledEvent**>(data)[index]) BSTEventSinkOtherEventEnabledEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b23fd0
