// src/f4staging/f4blk_140440000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140448060
namespace f4m_140448060 {
// One sink list of an event source: the array heap allocator and the element count.
// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct WaitStopSinkArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The lock fields are aliased so the pair can be read back whole after the two
// count stores, as the real BSSpinLock's volatile count requires.  src: PDB 1.10.155
struct WaitStopEventSource {
    union {
        BSSpinLock mLock;                    // 0x00
        struct {
            unsigned mOwningThread;
            volatile unsigned mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
    WaitStopSinkArray pSinksA;               // 0x08
    WaitStopSinkArray pPendingRegistersA;    // 0x20
    WaitStopSinkArray pPendingUnregistersA;  // 0x38
    unsigned __int8 cNotifying;              // 0x50
};

BSTArrayBase* FUN_141b10d00(BSTArrayBase* a);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* a);

// BSTEventSource<TESWaitStopEvent>::BSTEventSource<TESWaitStopEvent>.  src: PDB 1.10.155
WaitStopEventSource* FUN_140448060(WaitStopEventSource* self)
{
    WaitStopSinkArray* pSinks = &self->pSinksA;
    self->mLock.owningThread = 0;
    self->mLockCount = 0;
    (void)self->mLockPair;
    FUN_141b10fd0(&pSinks->allocator);
    FUN_141b10d00(&pSinks->base);
    FUN_141b10fd0(&self->pPendingRegistersA.allocator);
    FUN_141b10d00(&self->pPendingRegistersA.base);
    FUN_141b10fd0(&self->pPendingUnregistersA.allocator);
    FUN_141b10d00(&self->pPendingUnregistersA.base);
    self->cNotifying = 0;
    return self;
}
}   // namespace f4m_140448060

// @f4 0x1404480d0
namespace f4m_1404480d0 {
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
struct LockedLists1404480D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404480D0();
};

// Starts unlocked with empty lists.
LockedLists1404480D0::LockedLists1404480D0() : flag(false)
{
}
}   // namespace f4m_1404480d0

// @f4 0x140448140
namespace f4m_140448140 {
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
struct LockedLists140448140 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140448140();
};

// Starts unlocked with empty lists.
LockedLists140448140::LockedLists140448140() : flag(false)
{
}
}   // namespace f4m_140448140

// @f4 0x1404481b0
namespace f4m_1404481b0 {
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
struct LockedLists1404481B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404481B0();
};

// Starts unlocked with empty lists.
LockedLists1404481B0::LockedLists1404481B0() : flag(false)
{
}
}   // namespace f4m_1404481b0

// @f4 0x140448390
namespace f4m_140448390 {
uint64_t FUN_141b41d40(uint64_t, uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint64_t FUN_140448390(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5, uint64_t arg6, uint64_t arg7)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value101;
    const uint64_t value221 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value221 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value221)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1) = value221;
    FUN_141b41d40((arg1 + 8), arg4);
    *reinterpret_cast<float*>(arg1 + 0x10) = arg5;
    const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value601;
    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value671 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value671)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value671;
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = static_cast<uint32_t>(arg6);
    *reinterpret_cast<uint16_t*>(arg1 + 0x24) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg7)));
    return arg1;
}
}   // namespace f4m_140448390

// @f4 0x1404488b0
namespace f4m_1404488b0 {
void FUN_140fbde20();
void FUN_141b41d70(uint64_t, uint64_t);

int64_t FUN_1404488b0(int64_t argument1,int64_t *argument2,int64_t *argument3,uint32_t argument4,
                      uint32_t argument5,uint64_t argument6)

{
  int64_t value1;
  
  FUN_140fbde20();
  *(int64_t *)(argument1 + 0xe0) = *argument2;
  value1 = *argument2;
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 0x28)));
  }
  *(int64_t *)(argument1 + 0xe0) = value1;
  *(int64_t *)(argument1 + 0xe8) = *argument3;
  value1 = *argument3;
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 0x28)));
  }
  *(int64_t *)(argument1 + 0xe8) = value1;
  FUN_141b41d70((uint64_t)(argument1 + 0xf0),(uint64_t)(argument6));
  *(uint32_t *)(argument1 + 0xfc) = argument5;
  *(uint32_t *)(argument1 + 0xf8) = argument4;
  *(uint8_t *)(argument1 + 0x100) = 0;
  return argument1;
}
}   // namespace f4m_1404488b0

// @f4 0x140448950
namespace f4m_140448950 {
// addr: 0x140448950
// src: public symbol (TESHitEvent::TESHitEvent)

extern "C" void* FUN_140fbde80(void* self, const void* other);
extern "C" void* FUN_141b41ca0(void* self);

struct HitData_140448950
{
    HitData_140448950(const HitData_140448950& other) { FUN_140fbde80(this, &other); }
    uint8_t pad[0xe0];
};

template <class T>
struct NiPointer_140448950
{
    NiPointer_140448950(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

struct BSFixedString_140448950
{
    BSFixedString_140448950() { FUN_141b41ca0(this); }
    const char* data;
};

struct TESHitEvent_140448950 : HitData_140448950
{
    NiPointer_140448950<void> target;
    NiPointer_140448950<void> cause;
    BSFixedString_140448950 material;
    uint32_t sourceFormID;
    uint32_t projectileFormID;
    bool usesHitData;

    TESHitEvent_140448950(const HitData_140448950& hitData);
};

TESHitEvent_140448950::TESHitEvent_140448950(const HitData_140448950& hitData)
    : HitData_140448950(hitData)
    , target(0)
    , cause(0)
    , material()
    , sourceFormID(0)
    , projectileFormID(0)
    , usesHitData(true)
{
}
}   // namespace f4m_140448950

// @f4 0x140448d50
namespace f4m_140448d50 {
class Sub_140448d50 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

struct Target_140448d50 {
    char pad[0x20];
    Sub_140448d50 sub;
};

struct Holder_140448d50 {
    float x;
    float y;
    Target_140448d50* p;
};

Holder_140448d50* FUN_140448d50(Holder_140448d50* self, float x, float y, Target_140448d50** src)
{
    Target_140448d50* first = *src;
    self->x = x;
    self->y = y;
    self->p = first;
    Target_140448d50* q = *src;
    if (q) _InterlockedIncrement(&q->sub.ref);
    self->p = q;
    Target_140448d50* r = *src;
    if (r) {
        Sub_140448d50* s = &r->sub;
        if (((_InterlockedExchangeAdd(&s->ref, -1) - 1) & 0x3ff) == 0) s->FUN_Destroy();
    }
    return self;
}
}   // namespace f4m_140448d50

// @f4 0x140448db0
namespace f4m_140448db0 {
class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct Object
{
    uint8_t unknown000[0x20];
    RefCounted refCounted;
};

struct Source
{
    Object* object;
};

struct Result
{
    bool flag;
    uint8_t unknown001[0x7];
    Object* object;
};

Result& FUN_140448db0(Result* result, bool flag, Source* source)
{
    result->flag = flag;
    result->object = source->object;
    Object* object = source->object;
    if (object != NULL)
        _InterlockedIncrement(&object->refCounted.refCount);
    result->object = object;
    if (source->object != NULL)
    {
        RefCounted* counted = &source->object->refCounted;
        long count = _InterlockedDecrement(&counted->refCount);
        if ((count & 0x3ff) == 0)
            counted->unknown008();
    }
    return *result;
}
}   // namespace f4m_140448db0

// @f4 0x140448e90
namespace f4m_140448e90 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    void* data;
};

// Reasoned: constructor (name, value).
struct FUN_140448e90_Entry
{
    FUN_140448e90_Entry(const BSFixedString& name, uint32_t value);

    BSFixedString name;  // 0x00
    uint32_t      value; // 0x08
};

FUN_140448e90_Entry::FUN_140448e90_Entry(const BSFixedString& n, uint32_t v) : name(n), value(v)
{
}
}   // namespace f4m_140448e90
