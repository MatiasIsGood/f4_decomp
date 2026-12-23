// src/f4staging/f4blk_140440000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x14044e000
namespace f4m_14044e000 {
struct TESTriggerLeaveEventSink;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct TESTriggerLeaveEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESTriggerLeaveEvent>
struct TESTriggerLeaveEventSource {
    BSSpinLock lock;
    TESTriggerLeaveEventSinkPtrArray sinks;
    TESTriggerLeaveEventSinkPtrArray pendingRegisters;
    TESTriggerLeaveEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044e000();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESTriggerLeaveEventSource::FUN_14044e000()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e000

// @f4 0x14044e0a0
namespace f4m_14044e0a0 {
struct TESUniqueIDChangeEventSink;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct TESUniqueIDChangeEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESUniqueIDChangeEvent>
struct TESUniqueIDChangeEventSource {
    BSSpinLock lock;
    TESUniqueIDChangeEventSinkPtrArray sinks;
    TESUniqueIDChangeEventSinkPtrArray pendingRegisters;
    TESUniqueIDChangeEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044e0a0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESUniqueIDChangeEventSource::FUN_14044e0a0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e0a0

// @f4 0x14044e140
namespace f4m_14044e140 {
struct TESWaitStartEventSink;  // BSTEventSink<TESWaitStartEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct TESWaitStartEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESWaitStartEvent>
struct TESWaitStartEventSource {
    BSSpinLock lock;
    TESWaitStartEventSinkPtrArray sinks;
    TESWaitStartEventSinkPtrArray pendingRegisters;
    TESWaitStartEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044e140();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESWaitStartEventSource::FUN_14044e140()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e140

// @f4 0x14044e1e0
namespace f4m_14044e1e0 {
struct TESWaitStopEventSink;  // BSTEventSink<TESWaitStopEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct TESWaitStopEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESWaitStopEvent>
struct TESWaitStopEventSource {
    BSSpinLock lock;
    TESWaitStopEventSinkPtrArray sinks;
    TESWaitStopEventSinkPtrArray pendingRegisters;
    TESWaitStopEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044e1e0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESWaitStopEventSource::FUN_14044e1e0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e1e0

// @f4 0x14044e280
namespace f4m_14044e280 {
struct TerminalMenuItemRunEventSink;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct TerminalMenuItemRunEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TerminalMenuItemRunEvent>
struct TerminalMenuItemRunEventSource {
    BSSpinLock lock;
    TerminalMenuItemRunEventSinkPtrArray sinks;
    TerminalMenuItemRunEventSinkPtrArray pendingRegisters;
    TerminalMenuItemRunEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044e280();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TerminalMenuItemRunEventSource::FUN_14044e280()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e280

// @f4 0x14044e320
namespace f4m_14044e320 {
struct WorkshopNPCTransferEventSink;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct WorkshopNPCTransferEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<WorkshopNPCTransferEvent>
struct WorkshopNPCTransferEventSource {
    BSSpinLock lock;
    WorkshopNPCTransferEventSinkPtrArray sinks;
    WorkshopNPCTransferEventSinkPtrArray pendingRegisters;
    WorkshopNPCTransferEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044e320();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void WorkshopNPCTransferEventSource::FUN_14044e320()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e320

// @f4 0x14044e3c0
namespace f4m_14044e3c0 {
struct TESHitEventSink;  // BSTEventSink<TESHitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct TESHitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESHitEvent>
struct TESHitEventSource {
    BSSpinLock lock;
    TESHitEventSinkPtrArray sinks;
    TESHitEventSinkPtrArray pendingRegisters;
    TESHitEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14044e3c0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESHitEventSource::FUN_14044e3c0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e3c0

// @f4 0x14044e600
namespace f4m_14044e600 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void FUN_141b41e60(FixedString* string);

// Reference count embedded in a script object; the low ten bits count references.
class ScriptRefCount
{
public:
    virtual void Slot00();
    virtual void Destroy();

    long count;  // 0x08
};

// Script object; its reference count part is at 0x20.
struct ScriptObject
{
    uint8_t pad00[0x20];
    ScriptRefCount refCount;  // 0x20
};

// Drops one reference; destroys the object when no references remain.
inline void ReleaseObject(ScriptObject* object)
{
    if (object)
    {
        ScriptRefCount* refCount = &object->refCount;
        if (((_InterlockedExchangeAdd(&refCount->count, -1) - 1) & 0x3ff) == 0)
            refCount->Destroy();
    }
}

// A script binding: object, name and a second object.
struct ScriptBinding
{
    ScriptObject* object;       // 0x00
    FixedString name;           // 0x08
    uint64_t unk10;
    ScriptObject* boundObject;  // 0x18

    void FUN_14044e600();
};

// Destructor body: releases the bound object, the name and the object.
void ScriptBinding::FUN_14044e600()
{
    ReleaseObject(boundObject);
    FUN_141b41e60(&name);
    ReleaseObject(object);
}
}   // namespace f4m_14044e600

// @f4 0x14044e670
namespace f4m_14044e670 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044e670(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044e670

// @f4 0x14044e6d0
namespace f4m_14044e6d0 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044e6d0(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044e6d0

// @f4 0x14044e730
namespace f4m_14044e730 {
class Counted_14044e730
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_14044e730
{
    char pad00[0x20];
    Counted_14044e730 counted;  // 0x20
};

struct Pair_14044e730
{
    Target_14044e730* first;    // 0x00
    Target_14044e730* second;   // 0x08

    void FUN_14044e730();
};

void Pair_14044e730::FUN_14044e730()
{
    Target_14044e730* s = second;
    if (s)
    {
        Counted_14044e730* c = &s->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->Destroy();
    }
    Target_14044e730* f = first;
    if (f)
    {
        Counted_14044e730* c = &f->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->Destroy();
    }
}
}   // namespace f4m_14044e730

// @f4 0x14044e820
namespace f4m_14044e820 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044e820(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044e820

// @f4 0x14044e880
namespace f4m_14044e880 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044e880(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044e880

// @f4 0x14044e940
namespace f4m_14044e940 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044e940(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044e940

// @f4 0x14044e9d0
namespace f4m_14044e9d0 {
struct HandleRefObject_14044e9d0
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;
};

struct Reference_14044e9d0
{
    char pad000[0x20];
    HandleRefObject_14044e9d0 handleRef;   // 0x20
};

struct Holder_14044e9d0
{
    Reference_14044e9d0* first;    // 0x00
    Reference_14044e9d0* second;   // 0x08
};

void FUN_14044e9d0(Holder_14044e9d0* self)
{
    Reference_14044e9d0* b = self->second;
    if (b)
    {
        HandleRefObject_14044e9d0* ref = &b->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    Reference_14044e9d0* a = self->first;
    if (a)
    {
        HandleRefObject_14044e9d0* ref = &a->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14044e9d0

// @f4 0x14044ea30
namespace f4m_14044ea30 {
struct ReferenceCountedHandle
{
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceState;

    void Release()
    {
        const uint32_t remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff))
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    std::aligned_storage<0x20, 8>::type objectState;
    ReferenceCountedHandle handle;
};

struct ReferencePointer
{
    ObjectReference* object;

    void Release()
    {
        if (object)
        {
            object->handle.Release();
        }
    }
};

struct ReferencePair
{
    ReferencePointer first;
    ReferencePointer second;
};

void FUN_14044ea30(ReferencePair* references)
{
    references->second.Release();
    references->first.Release();
}
}   // namespace f4m_14044ea30

// @f4 0x14044ebb0
namespace f4m_14044ebb0 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044ebb0(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044ebb0

// @f4 0x14044ec10
namespace f4m_14044ec10 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044ec10(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044ec10

// @f4 0x14044eca0
namespace f4m_14044eca0 {
struct Object2_14044eca0
{
    void* data;
};

void FUN_140fbdef0(void* self);
void FUN_141b41e60(Object2_14044eca0* name);

struct Block_14044eca0
{
    virtual void unk00();
    virtual void unk08();
    uint32_t refCount;
};

struct Holder_14044eca0
{
    uint8_t unk00[0x20];
    Block_14044eca0 block;
};

struct Object_14044eca0
{
    uint8_t unk00[0xe0];
    Holder_14044eca0* holderE0;
    Holder_14044eca0* holderE8;
    Object2_14044eca0 nameF0;
};

static inline void ReleaseHolder_14044eca0(Holder_14044eca0* holder)
{
    if (!holder)
        return;
    Block_14044eca0* block = &holder->block;
    long remaining = _InterlockedDecrement((long*)&block->refCount);
    if ((remaining & 0x3ff) == 0)
        block->unk08();
}

void FUN_14044eca0(Object_14044eca0* self)
{
    FUN_141b41e60(&self->nameF0);
    ReleaseHolder_14044eca0(self->holderE8);
    ReleaseHolder_14044eca0(self->holderE0);
    FUN_140fbdef0(self);
}
}   // namespace f4m_14044eca0

// @f4 0x14044edb0
namespace f4m_14044edb0 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044edb0(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044edb0

// @f4 0x14044ee10
namespace f4m_14044ee10 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044ee10(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044ee10

// @f4 0x14044eed0
namespace f4m_14044eed0 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044eed0(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044eed0

// @f4 0x14044ef60
namespace f4m_14044ef60 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044ef60(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044ef60
