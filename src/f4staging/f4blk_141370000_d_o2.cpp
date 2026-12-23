// src/f4staging/f4blk_141370000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x14137d260
namespace f4m_14137d260 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer
{
public:
    T* ptr;
};

namespace GameScript
{
class DelayFunctor;
}

template <class T, int N> class BSTStaticFreeList
{
public:
    struct Entry
    {
        Entry() throw() : next(0) {}
        char storage[sizeof(T)];
        Entry* next;
    };

    BSTStaticFreeList() throw();
    virtual ~BSTStaticFreeList() throw() {}

    volatile long lock;
    Entry* head;
    Entry entries[N];
};

template <class T, int N> BSTStaticFreeList<T, N>::BSTStaticFreeList() throw() : lock(0), head(0)
{
    head = &entries[0];
    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
    }
    _mm_mfence();
    Entry* it = &entries[0];
    for (int i = 0; i < N - 1; ++i)
    {
        it->next = it + 1;
        ++it;
    }
    it->next = 0;
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}

template class BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>;
}   // namespace f4m_14137d260

// @f4 0x14137d2f0
namespace f4m_14137d2f0 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* FUN_14137d2f0(void* self)
{
    return self;
}
}   // namespace f4m_14137d2f0

// @f4 0x14137d300
namespace f4m_14137d300 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* FUN_14137d300(void* self)
{
    return self;
}
}   // namespace f4m_14137d300

// @f4 0x14137d310
namespace f4m_14137d310 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* FUN_14137d310(void* self)
{
    return self;
}
}   // namespace f4m_14137d310

// @f4 0x14137d320
namespace f4m_14137d320 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* FUN_14137d320(void* self)
{
    return self;
}
}   // namespace f4m_14137d320

// @f4 0x14137d330
namespace f4m_14137d330 {
extern char DAT_142d93488;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14137d330(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93488;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d330

// @f4 0x14137d370
namespace f4m_14137d370 {
extern char DAT_142d933e0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14137d370(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d933e0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d370

// @f4 0x14137d3b0
namespace f4m_14137d3b0 {
extern char DAT_142d93410;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14137d3b0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93410;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d3b0

// @f4 0x14137d3f0
namespace f4m_14137d3f0 {
extern char DAT_142d933f8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14137d3f0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d933f8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d3f0

// @f4 0x14137d430
namespace f4m_14137d430 {
extern char DAT_142d93458;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14137d430(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93458;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d430

// @f4 0x14137d470
namespace f4m_14137d470 {
extern char DAT_142d93428;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14137d470(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93428;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d470

// @f4 0x14137d4b0
namespace f4m_14137d4b0 {
extern char DAT_142d93440;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14137d4b0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93440;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d4b0

// @f4 0x14137d4f0
namespace f4m_14137d4f0 {
extern char DAT_142d934a0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14137d4f0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d934a0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d4f0

// @f4 0x14137d530
namespace f4m_14137d530 {
extern char DAT_142d93470;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_14137d530(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93470;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d530

// @f4 0x14137d680
namespace f4m_14137d680 {
uint64_t FUN_141b41d70();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_14137d680(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    FUN_141b41d70();
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg6);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg6);
    if (value7 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value7)->value);
    return arg1;
}
}   // namespace f4m_14137d680

// @f4 0x14137d6e0
namespace f4m_14137d6e0 {
extern const unsigned char DAT_142d929a8[];
extern const unsigned char DAT_142d92a18[];

// Intrusively reference-counted callback held by the adapter.  src: PDB 1.10.155
struct EventCallback {
    const void* vftable;
    volatile long refCount;
};

// Smart pointer that keeps the callback alive.  src: PDB 1.10.155
struct CallbackSmartPointer {
    EventCallback* ptr;
};

// Base of the callback adapters: a ref count, a spin lock, and the return value.  src: PDB 1.10.155
struct BaseCallbackAdapter {
    const void* volatile vftable;        // 0x00
    volatile uint32_t uiRefCount;        // 0x08
    union {
        BSSpinLock dataLock;             // 0x10
        struct {
            volatile uint32_t dataLockOwner;
            volatile uint32_t dataLockCount;
        };
        volatile uint64_t dataLockPair;
    };
    volatile uint32_t waitingCalls;      // 0x18
    union {
        volatile uint64_t complexTypeInfo; // 0x20
        volatile uint32_t rawType;         // 0x20
    } varType;
    volatile uint64_t returnValue;       // 0x28
};

// Adapter that forwards an event callback to the script stack.  src: PDB 1.10.155
struct EventCallbackAdapter : BaseCallbackAdapter {
    CallbackSmartPointer callback;       // 0x30
};

// src: PDB 1.10.155 (EventCallbackAdapter constructor)
EventCallbackAdapter* FUN_14137d6e0(EventCallbackAdapter* adapter, const CallbackSmartPointer* aspCallback)
{
    adapter->uiRefCount = 0;
    adapter->vftable = DAT_142d929a8;
    adapter->dataLock.owningThread = 0;
    adapter->dataLockCount = 0;
    (void)adapter->dataLockPair;
    adapter->waitingCalls = 0;
    adapter->varType.complexTypeInfo = 0;
    adapter->varType.rawType = 0;
    adapter->returnValue = 0;
    adapter->vftable = DAT_142d92a18;
    adapter->callback.ptr = aspCallback->ptr;
    if (aspCallback->ptr != nullptr)
        _InterlockedIncrement(&aspCallback->ptr->refCount);
    return adapter;
}
}   // namespace f4m_14137d6e0

// @f4 0x14137d730
namespace f4m_14137d730 {
extern const void* const DAT_142d929a8;  // src: RTTI, BaseCallbackAdapter dispatch table
extern const void* const DAT_142d92a18;  // src: RTTI, EventCallbackAdapter dispatch table

namespace
{
// src: modding community
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : referenceCount(0) {}

    uint32_t referenceCount;
};

// src: reasoned name for the common callback object header
struct CallbackAdapterHeader
{
    CallbackAdapterHeader()
    {
        dispatchTable = &DAT_142d929a8;
    }

    const void* dispatchTable;
    BSIntrusiveRefCounted reference;
};

// src: reasoned name for a lock initialized for the callback queue
struct CallbackLock : BSSpinLock
{
    CallbackLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: reasoned name for the queue's allocation state
union CallbackAllocation
{
    CallbackAllocation() : reserved(0) { capacity = 0; }

    uint64_t reserved;
    uint32_t capacity;
};

// src: reasoned name for the callback array
struct CallbackQueue
{
    CallbackQueue() : count(0), storage(), callbacks(0) {}

    uint32_t count;
    CallbackAllocation storage;
    uint64_t callbacks;
};

// src: RTTI
class BaseCallbackAdapter : protected CallbackAdapterHeader
{
protected:
    explicit BaseCallbackAdapter(const void* adapterTable) : lock(CallbackLock()), queue()
    {
        dispatchTable = adapterTable;
    }

private:
    CallbackLock lock;
    CallbackQueue queue;
};

// src: reasoned name for an optional script event reference
struct ScriptEventReference
{
    ScriptEventReference() : event(0) {}

    void* event;
};

// src: RTTI
class EventCallbackAdapter : public BaseCallbackAdapter
{
public:
    EventCallbackAdapter();

private:
    ScriptEventReference eventSource;
};

// src: PC_PDB_2019 0x14137d730
EventCallbackAdapter::EventCallbackAdapter() : BaseCallbackAdapter(&DAT_142d92a18)
{
}
}
}   // namespace f4m_14137d730

// @f4 0x14137d770
namespace f4m_14137d770 {
void FUN_141b41d70(BSFixedString* self, const BSFixedString& other);

extern const void* DAT_142d92af0[];

struct RefCountedTarget
{
    const void* const* vtable;
    long refCount;
};

struct TargetPointer
{
    RefCountedTarget* object;
};

// Alias functor that relays a named event; holds the event name, four context values and a
// counted reference to the target.  src: RTTI (EventRelayFunctor, base TESObjectREFRDef::IAliasFunctor)
struct EventRelayFunctor
{
    const void* const* vtable;
    BSFixedString eventName;
    const void* unk10;
    const void* unk18;
    const void* unk20;
    const void* unk28;
    TargetPointer target;

    EventRelayFunctor* FUN_14137d770(const BSFixedString& name, const void* a, const void* b, const void* c,
                                     const void* d, const TargetPointer& relayTarget);
};

EventRelayFunctor* EventRelayFunctor::FUN_14137d770(const BSFixedString& name, const void* a, const void* b,
                                                    const void* c, const void* d, const TargetPointer& relayTarget)
{
    vtable = DAT_142d92af0;
    FUN_141b41d70(&eventName, name);
    unk10 = a;
    unk18 = b;
    unk20 = c;
    unk28 = d;
    target.object = relayTarget.object;
    if (relayTarget.object)
        _InterlockedIncrement(&relayTarget.object->refCount);
    return this;
}
}   // namespace f4m_14137d770

// @f4 0x14137d810
namespace f4m_14137d810 {
extern uint32_t DAT_14381517c;
extern uint32_t DAT_14380b260;
extern uint32_t DAT_143815180;
extern uint32_t DAT_143815184;
extern uint32_t DAT_143815188;
extern uint32_t DAT_14381518c;
extern uint32_t DAT_143815190;

#pragma pack(push, 4)
// src: reasoned
struct FragMap {
    uint32_t pad00, pad04, pad08;
    uint64_t counts;
    uint32_t freeIdx;
    const uint32_t* pEol;
    uint64_t pAlloc;
    uint64_t pEntries;
    void Init(const uint32_t* eol) { pEol = eol; counts = 0; freeIdx = 0; pEntries = 0; }
};
// src: reasoned
struct LockInit { union { struct { volatile uint32_t owningThread; volatile uint32_t lockCount; } f; volatile uint64_t q; }; void Init() { f.owningThread = 0; f.lockCount = 0; uint64_t t = q; (void)t; } };
#pragma pack(pop)

namespace GameScript {
struct FragmentSystem {
    FragMap m0;
    LockInit l0;
    FragMap m1;
    LockInit l1;
    FragMap m2;
    LockInit l2;
    FragMap m3;
    LockInit l3;
    FragMap m4;
    LockInit l4;
    FragMap m5;
    LockInit l5;
    FragMap m6;
    LockInit l6;
};
}
GameScript::FragmentSystem* FUN_14137d810(GameScript::FragmentSystem* self) {
    self->m0.Init(&DAT_14381517c);
    self->l0.Init();
    self->m1.Init(&DAT_14380b260);
    self->l1.Init();
    self->m2.Init(&DAT_143815180);
    self->l2.Init();
    self->m3.Init(&DAT_143815184);
    self->l3.Init();
    self->m4.Init(&DAT_143815188);
    self->l4.Init();
    self->m5.Init(&DAT_14381518c);
    self->l5.Init();
    self->m6.Init(&DAT_143815190);
    self->l6.Init();
    return self;
}
}   // namespace f4m_14137d810

// @f4 0x14137d960
namespace f4m_14137d960 {
extern "C" const unsigned char DAT_142d924a8[];
extern "C" unsigned char DAT_143815174[];
extern "C" unsigned char DAT_14380b2ac[];
extern "C" unsigned char DAT_1436cdad4[];

namespace GameScript {
namespace {

// Recursive spin lock: the owner id and the count, plus the combined value
// read back after the two halves are published.
union SpinLock {
    struct {
        volatile uint32_t owningThread;
        volatile uint32_t lockCount;
    };
    volatile uint64_t combined;
};

// BSTHashMap's scatter-table storage in this build. The count fields, the
// terminator pointer and the table pointer are published independently.
#pragma pack(push, 1)
struct ScatterTable {
    uint8_t reserved00[12];
    volatile uint64_t uiSizeAndFree;
    volatile uint32_t uiLastFree;
    void* volatile pTerminator;
    uint8_t reserved20[8];
    void* volatile pTable;
};

struct ScatterTableChanged {
    uint8_t reserved00[12];
    volatile uint64_t uiSizeAndFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint8_t reserved20[8];
    void* pTable;
};
#pragma pack(pop)

class HandlePolicy {
public:
    HandlePolicy();

private:
    const unsigned char* vftable;
    SpinLock kPersistLock;
    ScatterTable kPersistRefCount;
    ScatterTable kQueuedPromotes;
    SpinLock remapLock;
    ScatterTableChanged changedFormIDs;
};

} // namespace
} // namespace GameScript

// src: PC_PDB_2019 0x14137d960
GameScript::HandlePolicy::HandlePolicy()
{
    vftable = DAT_142d924a8;

    kPersistLock.owningThread = 0;
    kPersistLock.lockCount = 0;
    static_cast<void>(kPersistLock.combined);

    kPersistRefCount.uiSizeAndFree = 0;
    kPersistRefCount.uiLastFree = 0;
    kPersistRefCount.pTable = nullptr;
    kPersistRefCount.pTerminator = DAT_143815174;

    kQueuedPromotes.uiSizeAndFree = 0;
    kQueuedPromotes.uiLastFree = 0;
    kQueuedPromotes.pTable = nullptr;
    kQueuedPromotes.pTerminator = DAT_14380b2ac;

    remapLock.owningThread = 0;
    remapLock.lockCount = 0;
    static_cast<void>(remapLock.combined);

    changedFormIDs.uiSizeAndFree = 0;
    changedFormIDs.pTerminator = DAT_1436cdad4;
    changedFormIDs.uiLastFree = 0;
    changedFormIDs.pTable = nullptr;
}
}   // namespace f4m_14137d960

// @f4 0x14137d9e0
namespace f4m_14137d9e0 {
struct DispatchObject14137d9e0 { const void* dispatch; };
extern const char DAT_142d92450[];

DispatchObject14137d9e0* FUN_14137d9e0(DispatchObject14137d9e0* self)
{
    self->dispatch = DAT_142d92450;
    return self;
}
}   // namespace f4m_14137d9e0

// @f4 0x14137d9f0
namespace f4m_14137d9f0 {
struct DispatchObject14137d9f0 { const void* dispatch; };
extern const char DAT_142d92298[];

DispatchObject14137d9f0* FUN_14137d9f0(DispatchObject14137d9f0* self)
{
    self->dispatch = DAT_142d92298;
    return self;
}
}   // namespace f4m_14137d9f0

// @f4 0x14137da00
namespace f4m_14137da00 {
struct DispatchObject14137da00 { const void* dispatch; };
extern const char DAT_142d92368[];

DispatchObject14137da00* FUN_14137da00(DispatchObject14137da00* self)
{
    self->dispatch = DAT_142d92368;
    return self;
}
}   // namespace f4m_14137da00

// @f4 0x14137da10
namespace f4m_14137da10 {
struct DispatchObject14137da10 { const void* dispatch; };
extern const char DAT_142d92490[];

DispatchObject14137da10* FUN_14137da10(DispatchObject14137da10* self)
{
    self->dispatch = DAT_142d92490;
    return self;
}
}   // namespace f4m_14137da10

// @f4 0x14137da20
namespace f4m_14137da20 {
extern void* DAT_142d92328[];

void** FUN_14137da20(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_142d92328;
	return apThis;
}
}   // namespace f4m_14137da20

// @f4 0x14137da40
namespace f4m_14137da40 {
struct DispatchObject14137da40 { const void* dispatch; };
extern const char DAT_142d92470[];

DispatchObject14137da40* FUN_14137da40(DispatchObject14137da40* self)
{
    self->dispatch = DAT_142d92470;
    return self;
}
}   // namespace f4m_14137da40

// @f4 0x14137da50
namespace f4m_14137da50 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
};
extern void* DAT_142d912a8[];

Object* FUN_14137da50(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->pVtable = DAT_142d912a8;
	return apThis;
}
}   // namespace f4m_14137da50

// @f4 0x14137da70
namespace f4m_14137da70 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14137da70(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14137da70

// @f4 0x14137da80
namespace f4m_14137da80 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_14137da80(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_14137da80

// @f4 0x14137daa0
namespace f4m_14137daa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* volatile m0; // +0x0
    volatile uint32_t m8; // +0x8
    uint8_t padc[0x4]; // +0xc
    union {
        volatile uint64_t wide10; // +0x10
        struct {
            volatile uint32_t m10; // +0x10
            uint32_t m14; // +0x14
        } pair;
    };
    uint32_t m18; // +0x18
    uint8_t pad1c[4]; // +0x1c
    void* __restrict m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint32_t m38; // +0x38
    uint8_t m3c; // +0x3c
};

struct Object2
{
    Object3* __restrict m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    uint32_t m8; // +0x8
};

extern unsigned char DAT_142d929a8[];
extern unsigned char DAT_142d92a88[];

Object* FUN_14137daa0(Object* apArg1, Object2* apArg2, uint32_t apArg3)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142d929a8;
    apArg1->pair.m10 = 0;
    (&apArg1->pair.m14)[0] = 0;
    apArg1->wide10;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (*(uint32_t*)&apArg1->m20) = 0;
    apArg1->m28 = 0;
    apArg1->m0 = DAT_142d92a88;
    apArg1->m30 = apArg2->m0;
    if ((&apArg2->m0)[0] != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->m8);
    }
    apArg1->m38 = apArg3;
    apArg1->m3c = 1;
    return apArg1;
}
}   // namespace f4m_14137daa0

// @f4 0x14137db00
namespace f4m_14137db00 {
// src: PC_PDB_2019 0x14137db00 (`anonymous namespace'::LatentCallback::LatentCallback, Game/Script/BGSGameVM.cpp)
// The vftables of the file's anonymous-namespace classes are stored by address: their decorated names carry
// the original translation unit's namespace hash.

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;   // 00
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IVirtualMachine, reduced: BSIntrusiveRefCounted count after the vftable)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();

        volatile long uiRefCount;   // 08
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
    class TypeInfo
    {
    public:
        TypeInfo() : uiRawType(0) {}

        union
        {
            unsigned int eType;
            unsigned __int64 uiRawType;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable, reduced)
    class Variable
    {
    public:
        Variable()
        {
            varType.eType = 0;
            pValue = 0;
        }

        TypeInfo varType;   // 00
        void* pValue;       // 08
    };

    // src: PC_PDB_2019 (BSScript::IStackCallbackFunctor, reduced)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        IStackCallbackFunctor(const void* const* apVftable)
        {
            *reinterpret_cast<const void* const**>(this) = apVftable;
        }
        virtual ~IStackCallbackFunctor();
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (arPointer.pPtr)
            _InterlockedIncrement(&arPointer.pPtr->uiRefCount);
    }

    T* pPtr;
};

// A spin lock that starts unlocked.  Reasoned name.
struct ConstructedSpinLock : BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern const void* const DAT_142d929a8[];   // `anonymous namespace'::BaseCallbackAdapter vftable
extern const void* const DAT_142d92a88[];   // `anonymous namespace'::LatentCallback vftable

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::BaseCallbackAdapter)
    class __declspec(novtable) BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        // apVftable: the most derived class's vftable, set once this part is built.
        BaseCallbackAdapter(const void* const* apVftable) : IStackCallbackFunctor(DAT_142d929a8), uiCount(0)
        {
            *reinterpret_cast<const void* const**>(this) = apVftable;
        }

        ConstructedSpinLock kLock;          // 10
        unsigned int uiCount;               // 18
        BSScript::Variable kReturnValue;    // 20
    };

    // src: PC_PDB_2019 (`anonymous namespace'::LatentCallback)
    class __declspec(novtable) LatentCallback : public BaseCallbackAdapter
    {
    public:
        struct NoReturnValueTag
        {
        };

        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& aspVM, unsigned int aStackID, NoReturnValueTag);

        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;   // 30
        unsigned int uiStackID;                                                               // 38
        bool bHasReturnValue;                                                                 // 3c
    };

    LatentCallback::LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& aspVM, unsigned int aStackID, NoReturnValueTag) :
        BaseCallbackAdapter(DAT_142d92a88),
        spVM(aspVM),
        uiStackID(aStackID),
        bHasReturnValue(false)
    {
    }
}
}   // namespace f4m_14137db00

// @f4 0x14137db60
namespace f4m_14137db60 {
extern const void* const DAT_142d929a8[];
extern const void* const DAT_142d92a88[];

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    long uiRefCount;
};

template <class T>
class SmartPtr {
public:
    T* pObject;

    SmartPtr() : pObject(0) {}

    SmartPtr& operator=(const SmartPtr& rhs) {
        T* pNew = rhs.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew) {
                _InterlockedIncrement(&pNew->uiRefCount);
            }
            pObject = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount)) {
                delete pOld;
            }
        }
        return *this;
    }
};

class GameVM {
public:
    uint64_t m00, m08, m10, m18, m20, m28, m30, m38;
    uint64_t m40, m48, m50, m58, m60, m68, m70, m78;
    uint64_t m80, m88, m90, m98, mA0, mA8;
    SmartPtr<IVirtualMachine> spVM;
};

extern GameVM* DAT_1458d3308;

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t type;
    };

    TypeInfo() {
        raw = 0;
        type = 0;
    }
};

struct ScriptVariable {
    TypeInfo varType;
    uint64_t value;

    ScriptVariable() : varType(), value(0) {}
};

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;

    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

class IStackCallbackFunctor {
public:
    const void* const* vtable;
    BSIntrusiveRefCounted refCount;

    IStackCallbackFunctor()
        : refCount()
    {
        vtable = DAT_142d929a8;
    }
};

namespace {

class BaseCallbackAdapter : public IStackCallbackFunctor {
public:
    SpinLockInit lock;
    uint32_t state;
    ScriptVariable result;

    explicit BaseCallbackAdapter(const void* const* derivedVtable)
        : IStackCallbackFunctor()
        , lock()
        , state(0)
        , result()
    {
        vtable = derivedVtable;
    }
};

class LatentCallback : public BaseCallbackAdapter {
public:
    SmartPtr<IVirtualMachine> spVM;
    uint32_t stackId;
    bool active;

    LatentCallback();
};

// src: PC_PDB_2019 0x14137db60
LatentCallback::LatentCallback()
    : BaseCallbackAdapter(DAT_142d92a88)
    , spVM()
    , stackId(0)
    , active(true)
{
    spVM = DAT_1458d3308->spVM;
}

} // anonymous namespace
}   // namespace f4m_14137db60

// @f4 0x14137dbf0
namespace f4m_14137dbf0 {
extern "C" void FUN_14270a160(void* self);
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void* DAT_142d8f788;

struct Logger_14137dbf0 {
    void* vtable;
    uint8_t unk08[0x98];
    void* unkA0;
    uint64_t unkA8;
};

extern "C" Logger_14137dbf0* FUN_14137dbf0(Logger_14137dbf0* self, const char* name, const char* name2)
{
    FUN_14270a160(self);
    self->vtable = &DAT_142d8f788;
    FUN_141b41d40(&self->unkA0, name2);
    self->unkA8 = 0;
    return self;
}
}   // namespace f4m_14137dbf0

// @f4 0x14137dc70
namespace f4m_14137dc70 {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// The empty-table sentinels of three scatter table instantiations.
extern uint32_t DAT_143815170;
extern uint32_t DAT_143815178;
extern uint32_t DAT_1436cfe80;

// A spin lock that starts unlocked (the game's BSSpinLock has this inline default constructor).
struct UnlockedSpinLock : BSSpinLock {
    UnlockedSpinLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

// The storage of a scatter table (BSTHashMap / BSTSet), constructed empty.
struct ScatterTable {
    ScatterTable(void* sentinel) {
        capacity = 0;
        free = 0;
        good = 0;
        eol = sentinel;
        entries = 0;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;   // +0x0c
    uint32_t free;       // +0x10
    uint32_t good;       // +0x14
    void* eol;           // +0x18
    uint64_t pad20;
    void* entries;       // +0x28
};

// BSTArray<uint64_t, BSTArrayHeapAllocator>.
struct HandleArray {
    HandleArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSScript {
class ObjectBindPolicy {
public:
    ObjectBindPolicy() : kObjectsTable(&DAT_143815170) {}
    virtual void EnsureBaseDataLoaded(uint64_t handle);

    uint64_t pad08;
    uint64_t pad10;
    UnlockedSpinLock kLock;          // +0x18
    ScatterTable kObjectsTable;      // +0x20
};
}  // namespace BSScript

namespace GameScript {
class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    ObjectBindPolicy();

    UnlockedSpinLock kQueueLock;             // +0x50
    bool bResolveCalled;                     // +0x58
    bool bIgnoringClear;                     // +0x59
    bool bInitialLoadDone;                   // +0x5a
    ScatterTable kQueuedObjects;             // +0x60
    HandleArray kQueuedAliases;              // +0x90
    ScatterTable kInitiallyLoadedObjects;    // +0xa8
};

// src: PC_PDB_2019 0x14137dc70
ObjectBindPolicy::ObjectBindPolicy()
    : bResolveCalled(false),
      bIgnoringClear(false),
      bInitialLoadDone(false),
      kQueuedObjects(&DAT_143815178),
      kInitiallyLoadedObjects(&DAT_1436cfe80) {}
}  // namespace GameScript
}   // namespace f4m_14137dc70

// @f4 0x14137dd60
namespace f4m_14137dd60 {
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);

extern uint8_t DAT_143815194;
extern uint8_t DAT_143815198;
extern uint8_t DAT_14381519c;

class BSTimer {
protected:
    void Init(uint32_t unk);
public:
    BSTimer() { Init(0); }
    uint8_t pad[0x20];
};

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Scatter30 {
    uint32_t pad00[3];
    uint32_t a0;
    uint32_t a1;
    uint32_t b;
    void* sent;
    uint64_t pad20;
    uint64_t c;

    explicit Scatter30(void* s)
        : a0(0), a1(0), b(0), sent(s), c(0)
    {
    }
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

namespace GameScript {
    class Profiler {
    public:
        Profiler();
        virtual void Dummy();

        SpinLockInit lock08;
        uint64_t unk10;
        Scatter30 t1;
        Scatter30 t2;
        Scatter30 t3;
        ArrWrap arrA8;
        BSTimer timerC0;
    };

    Profiler::Profiler()
        : lock08()
        , unk10(0)
        , t1(&DAT_143815194)
        , t2(&DAT_143815198)
        , t3(&DAT_14381519c)
        , arrA8()
        , timerC0()
    {
    }
}
}   // namespace f4m_14137dd60

// @f4 0x14137de90
namespace f4m_14137de90 {
struct BSFixedString;
void FUN_141b41ca0(BSFixedString* string) throw();
void FUN_141b41e60(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString() throw() { FUN_141b41ca0(this); }
    ~BSFixedString() throw() { FUN_141b41e60(this); }

    void* data;
};

// The base of the script stores: a counted object with its own state.
class ScriptStoreBase {
public:
    ScriptStoreBase() throw() : refCount(0), unk10(0), unk18(false) {}
    virtual ~ScriptStoreBase() throw();

    uint32_t refCount;
    void* unk10;
    bool unk18;
};

// A pointer that starts out null.
struct OwnedPointer {
    OwnedPointer() throw() : pointer(0) {}

    void* pointer;
};

// A store that scripts are read from: the base with one more pointer.
class IStore : public ScriptStoreBase {
public:
    IStore() throw() : unk20(0) {}
    virtual ~IStore() throw();

    void* unk20;
};

namespace GameScript {

// The store the game's scripts are loaded from.  src: RTTI
class Store : public IStore {
public:
    Store() throw();
    virtual ~Store() throw();

    OwnedPointer unk28;
    BSFixedString unk30;
    bool unk38;
    bool unk39;
};

// Starts out with nothing open.
Store::Store() throw() : unk38(false), unk39(true)
{
}

}  // namespace GameScript
}   // namespace f4m_14137de90

// @f4 0x14137def0
namespace f4m_14137def0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned) throw();

// Allocator for memory storage buffers on the game heap.  src: RTTI (class key)
class BSMemStorageHeapAllocator
{
public:
    static void Free(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

// In-memory storage stream; its teardown runs out of line.
class MemStorage
{
public:
    virtual void Read();

    uint8_t pad08[0x28];
    void* buffer;  // 0x30
};

void FUN_141b58f10(MemStorage* storage) throw();

// Memory storage that owns its buffer, freed through Allocator.  src: RTTI
template <class Allocator>
class BSMemStorageAllocated : public MemStorage
{
public:
    virtual ~BSMemStorageAllocated() { Allocator::Free(buffer); }
};

// Owned heap storage.
class HeapMemStorage : public BSMemStorageAllocated<BSMemStorageHeapAllocator>
{
public:
    void FUN_14137def0();
};

// Destructor: frees the buffer and tears down the storage.
void HeapMemStorage::FUN_14137def0()
{
    this->BSMemStorageAllocated<BSMemStorageHeapAllocator>::~BSMemStorageAllocated();
    FUN_141b58f10(this);
}
}   // namespace f4m_14137def0

// @f4 0x14137df50
namespace f4m_14137df50 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Entry_14137df50
{
    uint64_t key;                           // 0x00
    BSFixedString_FUN_141b41e60 name;       // 0x08
};

// Allocator with its own header word; its destructor is FUN_141b114b0.
class Allocator_14137df50
{
public:
    void FUN_141b114b0() throw();

    void* header;                           // 0x00
    Entry_14137df50* data;                  // 0x08
    uint32_t capacity;                      // 0x10
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class EntryArray_14137df50 : public Allocator_14137df50, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~EntryArray_14137df50() throw();
};

EntryArray_14137df50::~EntryArray_14137df50() throw()
{
    if (data)
    {
        uint32_t n = size;
        if (n != 0)
        {
            Entry_14137df50* p = data;
            for (uint64_t i = n; i != 0; --i)
            {
                p->name.~BSFixedString_FUN_141b41e60();
                ++p;
            }
        }
        FUN_141b114b0();
        size = 0;
    }
}
}   // namespace f4m_14137df50

// @f4 0x14137dfb0
namespace f4m_14137dfb0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14137dfb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_14137dfb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14137dfb0

// @f4 0x14137dff0
namespace f4m_14137dff0 {
extern "C" void __fastcall FUN_141b114b0(void* arr);
extern "C" void __fastcall FUN_141b10fc0(void* base);

extern "C" void __fastcall FUN_141b41e60(void* p);

struct _14137dff0_Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct _14137dff0_Arr {
    uint64_t pad0;
    _14137dff0_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _14137dff0_Arr::Clear() {
    _14137dff0_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b41e60(&p[i].name);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_14137dff0
