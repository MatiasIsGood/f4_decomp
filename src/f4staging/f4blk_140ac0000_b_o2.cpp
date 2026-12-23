// src/f4staging/f4blk_140ac0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140acb150
namespace f4m_140acb150 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

struct EventSource {
    void* unk00;
    void* unk08;
    char unk10;
};

struct StateEvent {
    uint32_t value;
    bool active;
};

EventSource* FUN_140a12b30(void* slot, char* name);
void FUN_140acf870(char* dispatcher, StateEvent* evt);

extern void* DAT_145a607d0;
extern char* DAT_1458cec18;
extern EventSource* DAT_145a60580;

static EventSource* GetEventSource()
{
    EventSource* source = DAT_145a60580;
    if (!source) {
        source = FUN_140a12b30(&DAT_145a607d0, DAT_1458cec18 + 0x10);
        DAT_145a60580 = source;
    }
    return source;
}

struct StateHolder {
    void* unk00;
    uint32_t value;
    bool active;
    BSSpinLock lock;

    void FUN_140acb150();
};

void StateHolder::FUN_140acb150()
{
    BSSpinLock* guard = &lock;
    FUN_1400244d0(guard, 0);
    if (active) {
        StateEvent evt;
        evt.active = true;
        evt.value = value;
        FUN_140acf870(&GetEventSource()->unk10, &evt);
    } else {
        StateEvent evt;
        evt.active = false;
        FUN_140acf870(&GetEventSource()->unk10, &evt);
    }
    if (guard) {
        uint32_t count = guard->lockCount;
        if (count - 1 == 0) {
            guard->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&guard->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&guard->lockCount);
        }
    }
}
}   // namespace f4m_140acb150

// @f4 0x140acb220
namespace f4m_140acb220 {
struct BSTEventSinkHUDCommmandModeEvent;  // BSTEventSink<HUDCommmandModeEvent>

// BSTArray<BSTEventSink<HUDCommmandModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDCommmandModeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb220

// @f4 0x140acb250
namespace f4m_140acb250 {
struct BSTEventSinkHUDReinitializedEvent;  // BSTEventSink<HUDReinitializedEvent>

// BSTArray<BSTEventSink<HUDReinitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDReinitializedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb250

// @f4 0x140acb280
namespace f4m_140acb280 {
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb280

// @f4 0x140acb2b0
namespace f4m_140acb2b0 {
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent;  // BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb2b0

// @f4 0x140acb2e0
namespace f4m_140acb2e0 {
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEvent;  // BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb2e0

// @f4 0x140acb310
namespace f4m_140acb310 {
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent;  // BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb310

// @f4 0x140acb340
namespace f4m_140acb340 {
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabled;  // BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb340

// @f4 0x140acb370
namespace f4m_140acb370 {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb370

// @f4 0x140acb3a0
namespace f4m_140acb3a0 {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb3a0

// @f4 0x140acb3d0
namespace f4m_140acb3d0 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb3d0

// @f4 0x140acb400
namespace f4m_140acb400 {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb400

// @f4 0x140acb430
namespace f4m_140acb430 {
struct BSTEventSinkPipboyLightEvent;  // BSTEventSink<PipboyLightEvent>

// BSTArray<BSTEventSink<PipboyLightEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPipboyLightEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb430

// @f4 0x140acb460
namespace f4m_140acb460 {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerCommandTypeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb460

// @f4 0x140acb490
namespace f4m_140acb490 {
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

// src: reasoned name. A value-event sink holding an optional BSFixedString value, seen as its fields.
struct StringValueSinkFields28 {
    void* vtable;      // 00
    char unk08[8];     // 08
    void* string;      // 10 (a BSFixedString)
    bool present;      // 18
    char pad19[7];     // 19
    bool changed;      // 20
    char pad21[7];     // 21
    BSSpinLock lock;   // 28
};

void FUN_141b427e0(void* string) throw();  // BSFixedString's destructor

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, releases the held string value and clears both the value and the changed flag.
void FUN_140acb490(StringValueSinkFields28* sink)
{
    BSAutoSpinLock locker(&sink->lock);
    if (sink->present) {
        FUN_141b427e0(&sink->string);
        sink->present = false;
    }
    sink->changed = false;
}
}   // namespace f4m_140acb490

// @f4 0x140acb560
namespace f4m_140acb560 {
extern "C" {
    void FUN_141b427e0(void* param);
}

struct TargetObject {
    uint8_t field_00[8];
    uint8_t flag_08;
    uint8_t field_09[7];
    uint8_t flag_10;
};

void FUN_140acb560(TargetObject* self) {
    if (self->flag_10 != 0) {
        if (self->flag_08 != 0) {
            FUN_141b427e0(self);
            self->flag_08 = 0;
        }
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140acb560

// @f4 0x140acb590
namespace f4m_140acb590 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b427e0(NiAVObject* object);

void FUN_140acb590(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b427e0(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140acb590

// @f4 0x140acb5b0
namespace f4m_140acb5b0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void FUN_140acb5b0(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace f4m_140acb5b0

// @f4 0x140acb6a0
namespace f4m_140acb6a0 {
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

void FUN_140acada0(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140acb6a0(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140acada0(source);
}
}   // namespace f4m_140acb6a0

// @f4 0x140acb700
namespace f4m_140acb700 {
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

void FUN_140acae70(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140acb700(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140acae70(source);
}
}   // namespace f4m_140acb700

// @f4 0x140acb7f0
namespace f4m_140acb7f0 {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void FUN_140acb080(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140acb7f0(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140acb080(source);
}
}   // namespace f4m_140acb7f0

// @f4 0x140acb850
namespace f4m_140acb850 {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void FUN_140acb150(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140acb850(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140acb150(source);
}
}   // namespace f4m_140acb850

// @f4 0x140acb8b0
namespace f4m_140acb8b0 {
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

// src: reasoned name. An object with a pending flag at +0x9 kept under its spin lock at +0xc.
struct LockedPendingOwner_c_9 {
    char unk000[0x9];
    bool pending;  // 9
    char unk00A[0x2];
    BSSpinLock lock;  // C
};

void FUN_140acae70(LockedPendingOwner_c_9* owner) throw();  // handles the pending work

// src: reasoned name (one instance of a template). Under the object's lock, clears the pending flag and handles the
// work when it was set.
void FUN_140acb8b0(LockedPendingOwner_c_9* owner)
{
    BSAutoSpinLock locker(&owner->lock);
    if (owner->pending) {
        owner->pending = false;
        FUN_140acae70(owner);
    }
}
}   // namespace f4m_140acb8b0

// @f4 0x140acb9a0
namespace f4m_140acb9a0 {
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

// src: reasoned name. An object with a pending flag at +0xc kept under its spin lock at +0x10.
struct LockedPendingOwner_10_c {
    char unk000[0xc];
    bool pending;  // C
    char unk00D[0x3];
    BSSpinLock lock;  // 10
};

void FUN_140acb080(LockedPendingOwner_10_c* owner) throw();  // handles the pending work

// src: reasoned name (one instance of a template). Under the object's lock, clears the pending flag and handles the
// work when it was set.
void FUN_140acb9a0(LockedPendingOwner_10_c* owner)
{
    BSAutoSpinLock locker(&owner->lock);
    if (owner->pending) {
        owner->pending = false;
        FUN_140acb080(owner);
    }
}
}   // namespace f4m_140acb9a0

// @f4 0x140acba90
namespace f4m_140acba90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct Holder {
    uint64_t field_00;
    uint8_t first;
    uint8_t flag;
    uint8_t third;
    uint8_t field_0b;
    BSSpinLock lock;
};

struct Pair3 {
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// Copies the holder's fields into the result under the holder's lock.
Pair3* FUN_140acba90(Holder* holder, Pair3* result)
{
    AutoLock guard(&holder->lock);
    result->second = 0;
    if (holder->flag != 0) {
        uint8_t* p = &result->first;
        *p = holder->first;
        p[1] = 1;
    }
    result->third = holder->third;
    return result;
}
}   // namespace f4m_140acba90

// @f4 0x140acbb20
namespace f4m_140acbb20 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) T(other.value);
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class MultiActivateUseRolloverEvent;

// The value type an event carries.  src: reasoned (4 bytes, from the copy)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<MultiActivateUseRolloverEvent> {
    typedef uint32_t Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<MultiActivateUseRolloverEvent>::BSTEventValueData BSTValueEventSink<MultiActivateUseRolloverEvent>::CopyEventData()
{
    BSAutoLock locker(dataLock);
    return eventData;
}
}   // namespace f4m_140acbb20

// @f4 0x140acbba0
namespace f4m_140acbba0 {
enum COMMAND_TYPE {};

template <class T>
class BSTOptional
{
public:
    BSTOptional() throw() : bHasValue(false) {}
    BSTOptional(const BSTOptional& aRhs) throw() : bHasValue(false)
    {
        if (aRhs.bHasValue)
        {
            new (&Value) T(aRhs.Value);
            bHasValue = true;
        }
    }

    T Value;
    bool bHasValue;
};

struct BSAutoLock_140acbba0
{
    explicit BSAutoLock_140acbba0(BSSpinLock* apLock) throw() : pLock(apLock) { pLock->Lock(); }
    ~BSAutoLock_140acbba0() throw()
    {
        if (pLock)
            pLock->Unlock();
    }

    BSSpinLock* pLock;
};

class PlayerCommandTypeEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<COMMAND_TYPE> OptionalValue;  // 0x00
        bool EventReceived;                         // 0x08
    };

    BSTEventValueData CopyEventData() const;

    BSTEventValueData EventDataStruct;  // 0x08
    mutable BSSpinLock DataLock;        // 0x14
};

// src: PC_PDB_2019 0x140acbba0
template <>
BSTValueEventSink<PlayerCommandTypeEvent>::BSTEventValueData BSTValueEventSink<PlayerCommandTypeEvent>::CopyEventData() const
{
    BSAutoLock_140acbba0 lock(&DataLock);
    return EventDataStruct;
}
}   // namespace f4m_140acbba0

// @f4 0x140acbc20
namespace f4m_140acbc20 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct Holder {
    uint64_t field_00;
    uint8_t first;
    uint8_t flag;
    uint8_t third;
    uint8_t field_0b;
    BSSpinLock lock;
};

struct Pair3 {
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// Copies the holder's fields into the result under the holder's lock.
Pair3* FUN_140acbc20(Holder* holder, Pair3* result)
{
    AutoLock guard(&holder->lock);
    result->second = 0;
    if (holder->flag != 0) {
        uint8_t* p = &result->first;
        *p = holder->first;
        p[1] = 1;
    }
    result->third = holder->third;
    return result;
}
}   // namespace f4m_140acbc20

// @f4 0x140acbcb0
namespace f4m_140acbcb0 {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct EventOut {
    uint32_t a, b, c, d;
    uint64_t e, f;
    uint32_t g;
    uint32_t pad0;
    uint8_t h;
    uint32_t i;
    uint8_t j;
    uint8_t pad1[7];
    uint8_t l;
    uint8_t pad2[7];
    uint8_t m;
};


uint32_t * FUN_140acbcb0(int64_t argument1,uint32_t *argument2)
{
  uint32_t *value1;
  EventOut *out = (EventOut *)argument2;
  uint8_t *flagOut = &out->j;

  value1 = (uint32_t *)(argument1 + 0x50);
  SpinLockGuard guard((BSSpinLock *)(value1));
  out->l = 0;
  if (*(char *)(argument1 + 0x40) != '\0') {
    out->a = *(uint32_t *)(argument1 + 8);
    out->b = *(uint32_t *)(argument1 + 0xc);
    out->c = *(uint32_t *)(argument1 + 0x10);
    out->d = *(uint32_t *)(argument1 + 0x14);
    out->e = *(uint64_t *)(argument1 + 0x18);
    out->f = *(uint64_t *)(argument1 + 0x20);
    out->g = *(uint32_t *)(argument1 + 0x28);
    out->h = *(uint8_t *)(argument1 + 0x30);
    *flagOut = 0;
    if (*(char *)(argument1 + 0x38) != '\0') {
      out->i = *(uint32_t *)(argument1 + 0x34);
      *flagOut = 1;
    }
    out->l = 1;
  }
  out->m = *(uint8_t *)(argument1 + 0x48);

  return argument2;
}
}   // namespace f4m_140acbcb0

// @f4 0x140acbe30
namespace f4m_140acbe30 {
extern "C" void FUN_141b42770(void* self);

struct FUN_140acbe30_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" void FUN_140acbe30(FUN_140acbe30_Struct* self, FUN_140acbe30_Struct* other)
{
    if (self != nullptr) {
        self->unk08 = 0;
        if (other->unk08 != 0) {
            FUN_141b42770(self);
            self->unk08 = 1;
            self->unk10 = 1;
            return;
        }
    }
    self->unk10 = 1;
}
}   // namespace f4m_140acbe30

// @f4 0x140acbe70
namespace f4m_140acbe70 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b42770(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140acbe70(OptionalPlacedF8* optional)
{
    if (optional) {
        FUN_141b42770(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140acbe70

// @f4 0x140acbea0
namespace f4m_140acbea0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x10.
struct OptionalPlacedF10 {
    char value[0x10];  // 00
    bool present;       // 10
};

void FUN_1402f7bf0(OptionalPlacedF10* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140acbea0(OptionalPlacedF10* optional)
{
    if (optional) {
        FUN_1402f7bf0(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140acbea0
