// src/f4staging/f4blk_140a70000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a79030
namespace f4m_140a79030 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*));
}
}   // namespace f4m_140a79030

// @f4 0x140a79070
namespace f4m_140a79070 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace f4m_140a79070

// @f4 0x140a790b0
namespace f4m_140a790b0 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingPerkVaultBoyStatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingPerkVaultBoyState*));
}
}   // namespace f4m_140a790b0

// @f4 0x140a790f0
namespace f4m_140a790f0 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a651a8;
extern char DAT_145a65300;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a78040(void* table, char* name);
void FUN_140a79b00(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140a790f0(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a651a8)
            DAT_145a651a8 = FUN_140a78040(&DAT_145a65300, DAT_1458cec18 + 0x10);
        FUN_140a79b00(&DAT_145a651a8->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a651a8)
            DAT_145a651a8 = FUN_140a78040(&DAT_145a65300, DAT_1458cec18 + 0x10);
        FUN_140a79b00(&DAT_145a651a8->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a790f0

// @f4 0x140a791c0
namespace f4m_140a791c0 {
struct VirtualTable_140a791c0
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    int32_t unk28;   
    void* unk30;   
};

void FUN_140a791c0(void* self)
{
    VirtualTable_140a791c0* vtable = static_cast<VirtualTable_140a791c0*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140a791c0

// @f4 0x140a791d0
namespace f4m_140a791d0 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a791d0

// @f4 0x140a79200
namespace f4m_140a79200 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a79200

// @f4 0x140a79230
namespace f4m_140a79230 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a79230

// @f4 0x140a79260
namespace f4m_140a79260 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingPerkVaultBoyStatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a79260

// @f4 0x140a79290
namespace f4m_140a79290 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a79290(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a79290

// @f4 0x140a792b0
namespace f4m_140a792b0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void FUN_140a790f0(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140a792b0(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140a790f0(source);
}
}   // namespace f4m_140a792b0

// @f4 0x140a79580
namespace f4m_140a79580 {
// An object with a byte flag at +0x18.  src: reasoned name
struct Object {
    char unknown000[0x18];
    uint8_t flag;

    void FUN_140a79580();
};

void FUN_141b41e60(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::FUN_140a79580()
{
    FUN_141b41e60(this);
    flag = 0;
}
}   // namespace f4m_140a79580

// @f4 0x140a795c0
namespace f4m_140a795c0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* g_145a651a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSingleton::KillSDM()
{
    if (g_145a651a0) {
        g_145a651a0->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
        g_145a651a0 = nullptr;
    }
}
}   // namespace f4m_140a795c0

// @f4 0x140a795f0
namespace f4m_140a795f0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState* g_145a65190;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSingleton::KillSDM()
{
    if (g_145a65190) {
        g_145a65190->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
        g_145a65190 = nullptr;
    }
}
}   // namespace f4m_140a795f0

// @f4 0x140a79620
namespace f4m_140a79620 {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent* g_145a65198;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSingleton::KillSDM()
{
    if (g_145a65198) {
        g_145a65198->~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
        g_145a65198 = nullptr;
    }
}
}   // namespace f4m_140a79620

// @f4 0x140a79650
namespace f4m_140a79650 {
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceShowingPerkVaultBoyState* g_145a651a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSingleton::KillSDM()
{
    if (g_145a651a8) {
        g_145a651a8->~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
        g_145a651a8 = nullptr;
    }
}
}   // namespace f4m_140a79650

// @f4 0x140a79680
namespace f4m_140a79680 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* g_145a651a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSDMBase::KillSDM()
{
    if (g_145a651a0) {
        g_145a651a0->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
        g_145a651a0 = nullptr;
    }
}
}   // namespace f4m_140a79680

// @f4 0x140a796b0
namespace f4m_140a796b0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState* g_145a65190;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSDMBase::KillSDM()
{
    if (g_145a65190) {
        g_145a65190->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
        g_145a65190 = nullptr;
    }
}
}   // namespace f4m_140a796b0

// @f4 0x140a796e0
namespace f4m_140a796e0 {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent* g_145a65198;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSDMBase::KillSDM()
{
    if (g_145a65198) {
        g_145a65198->~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
        g_145a65198 = nullptr;
    }
}
}   // namespace f4m_140a796e0

// @f4 0x140a79710
namespace f4m_140a79710 {
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceShowingPerkVaultBoyState* g_145a651a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>
struct BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSDMBase::KillSDM()
{
    if (g_145a651a8) {
        g_145a651a8->~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
        g_145a651a8 = nullptr;
    }
}
}   // namespace f4m_140a79710

// @f4 0x140a79740
namespace f4m_140a79740 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace f4m_140a79740

// @f4 0x140a79770
namespace f4m_140a79770 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*));
}
}   // namespace f4m_140a79770

// @f4 0x140a797a0
namespace f4m_140a797a0 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace f4m_140a797a0

// @f4 0x140a797d0
namespace f4m_140a797d0 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingPerkVaultBoyStatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowingPerkVaultBoyState*));
}
}   // namespace f4m_140a797d0

// @f4 0x140a79800
namespace f4m_140a79800 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a79800Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a79800Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a79800;
class Unknown140a79800;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a79800 {
public:
    virtual ~UnknownSink140a79800();
    virtual int ProcessEvent(const UnknownEvent140a79800* event, Unknown140a79800* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a79800 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a79800*> sinks;
    BSTArray<UnknownSink140a79800*> pendingRegisters;
    BSTArray<UnknownSink140a79800*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a79800(const UnknownEvent140a79800* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a79800::FUN_140a79800(const UnknownEvent140a79800* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a79800

// @f4 0x140a79b00
namespace f4m_140a79b00 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a79b00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a79b00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a79b00;
class Unknown140a79b00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a79b00 {
public:
    virtual ~UnknownSink140a79b00();
    virtual int ProcessEvent(const UnknownEvent140a79b00* event, Unknown140a79b00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a79b00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a79b00*> sinks;
    BSTArray<UnknownSink140a79b00*> pendingRegisters;
    BSTArray<UnknownSink140a79b00*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a79b00(const UnknownEvent140a79b00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a79b00::FUN_140a79b00(const UnknownEvent140a79b00* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a79b00

// @f4 0x140a79e20
namespace f4m_140a79e20 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value whose first member is a BSFixedString, flag at +0x18.
struct OptionalStringValue18 {
    char value[0x18];  // 00
    bool present;      // 18
    char pad19[7];     // 19
};

// src: reasoned name. A value-event sink holding such a value, seen as its fields.
struct StringValueSinkFields {
    void* vtable;                 // 00
    OptionalStringValue18 value;  // 08
    bool changed;                 // 28
    char pad29[7];                // 29
    BSSpinLock lock;              // 30
};

void FUN_140a7a720(OptionalStringValue18* value, const OptionalStringValue18* other) throw();  // assigns a held value
void FUN_141b41e60(void* string) throw();  // BSFixedString's destructor (releases the handle)

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void FUN_140a79e20(StringValueSinkFields* sink, const OptionalStringValue18* event)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalStringValue18* held = &sink->value;
    if (event != held) {
        if (event->present) {
            FUN_140a7a720(held, event);
        } else if (held->present) {
            FUN_141b41e60(held->value);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace f4m_140a79e20

// @f4 0x140a79eb0
namespace f4m_140a79eb0 {
void FUN_140a79e20();

int FUN_140a79eb0()
{
    FUN_140a79e20();
    return 0;
}
}   // namespace f4m_140a79eb0

// @f4 0x140a79ec0
namespace f4m_140a79ec0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingPerkVaultBoyState): the event; its value is one byte.
class ShowingPerkVaultBoyState {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ShowingPerkVaultBoyState>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t FUN_140a79ec0(BSTValueEventSource<ShowingPerkVaultBoyState>* source, const BSTValueRequestEvent<ShowingPerkVaultBoyState>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ShowingPerkVaultBoyState>* requester = static_cast<ValueEventReceiver<ShowingPerkVaultBoyState>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<ShowingPerkVaultBoyState>::Send(requester, BSTValueEvent<ShowingPerkVaultBoyState>(source->value.value), 0);
    } else {
        ValueEventReceiver<ShowingPerkVaultBoyState>::Send(requester, BSTValueEvent<ShowingPerkVaultBoyState>(), 0);
    }
    return 0;
}
}   // namespace f4m_140a79ec0

// @f4 0x140a79f60
namespace f4m_140a79f60 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HUDPerkVaultBoySwfDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent > >* g_145a651a0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a651a0) {
        g_145a651a0->~EventSource();
        g_145a651a0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a79f60

// @f4 0x140a79fa0
namespace f4m_140a79fa0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ShowingPerkVaultBoyState;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState > >* g_145a65190;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a65190) {
        g_145a65190->~EventSource();
        g_145a65190 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a79fa0

// @f4 0x140a79fe0
namespace f4m_140a79fe0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDPerkVaultBoySwfDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent >* g_145a65198;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a65198) {
        g_145a65198->~EventSource();
        g_145a65198 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a79fe0
