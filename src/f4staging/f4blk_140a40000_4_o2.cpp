// src/f4staging/f4blk_140a40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a44010
namespace f4m_140a44010 {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHasHUDMessagesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHasHUDMessagesEvent*));
}
}   // namespace f4m_140a44010

// @f4 0x140a44050
namespace f4m_140a44050 {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace f4m_140a44050

// @f4 0x140a44160
namespace f4m_140a44160 {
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

extern Manager* DAT_145a61bb8;
extern char DAT_145a62020;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a415e0(void* table, char* name);
void FUN_140a45cc0(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140a44160(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a61bb8)
            DAT_145a61bb8 = FUN_140a415e0(&DAT_145a62020, DAT_1458cec18 + 0x10);
        FUN_140a45cc0(&DAT_145a61bb8->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a61bb8)
            DAT_145a61bb8 = FUN_140a415e0(&DAT_145a62020, DAT_1458cec18 + 0x10);
        FUN_140a45cc0(&DAT_145a61bb8->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a44160

// @f4 0x140a44230
namespace f4m_140a44230 {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkClearHUDMessagesEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44230

// @f4 0x140a44260
namespace f4m_140a44260 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44260

// @f4 0x140a44290
namespace f4m_140a44290 {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44290

// @f4 0x140a442c0
namespace f4m_140a442c0 {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a442c0

// @f4 0x140a442f0
namespace f4m_140a442f0 {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a442f0

// @f4 0x140a44320
namespace f4m_140a44320 {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44320

// @f4 0x140a44350
namespace f4m_140a44350 {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCanDisplayNextHUDMessagePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44350

// @f4 0x140a44380
namespace f4m_140a44380 {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDMessageDisplayDataEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44380

// @f4 0x140a443b0
namespace f4m_140a443b0 {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a443b0

// @f4 0x140a443e0
namespace f4m_140a443e0 {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHasHUDMessagesEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a443e0

// @f4 0x140a44410
namespace f4m_140a44410 {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44410

// @f4 0x140a44440
namespace f4m_140a44440 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void FUN_140a44440(OwnedItemArray* array, bool freeMemory)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140a44440

// @f4 0x140a444c0
namespace f4m_140a444c0 {
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void FUN_140a444c0(OptionalStringPairF18* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a444c0

// @f4 0x140a444f0
namespace f4m_140a444f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a444f0(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a444f0

// @f4 0x140a44510
namespace f4m_140a44510 {
struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct StateEventSource
{
    void* eventSourceVtable;
    uint8_t eventValue;
    bool hasEventValue;
    SpinLock eventLock;

    void FUN_140a44510();
};

void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);
void FUN_140a44090(StateEventSource* source);

void StateEventSource::FUN_140a44510()
{
    SpinLock* lock = &eventLock;
    FUN_1400244d0(lock, 0);
    if (hasEventValue)
        hasEventValue = false;
    FUN_140a44090(this);
    if (lock)
        lock->Unlock();
}
}   // namespace f4m_140a44510

// @f4 0x140a44570
namespace f4m_140a44570 {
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

void FUN_140a44160(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140a44570(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140a44160(source);
}
}   // namespace f4m_140a44570

// @f4 0x140a447e0
namespace f4m_140a447e0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b41d70(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140a447e0(OptionalPlacedF8* optional)
{
    if (optional) {
        FUN_141b41d70(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a447e0

// @f4 0x140a44970
namespace f4m_140a44970 {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void FUN_140a44970(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a44970

// @f4 0x140a449c0
namespace f4m_140a449c0 {
// src: reasoned layout; mangled destructor symbol in the symbol map
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct FixedStringPairSlot {
    BSFixedString first;   // 00
    BSFixedString second;  // 08
    uint64_t extra;        // 10
    bool engaged;          // 18
};

// src: reasoned; no references found, so the placeholder name stays.
// Destroys the two strings in place and marks the slot empty.
void FUN_140a449c0(FixedStringPairSlot* slot)
{
    slot->second.~BSFixedString();
    slot->first.~BSFixedString();
    slot->engaged = false;
}
}   // namespace f4m_140a449c0

// @f4 0x140a449f0
namespace f4m_140a449f0 {
// An object with a byte flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    uint8_t flag;

    void FUN_140a449f0();
};

void FUN_141b41e60(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::FUN_140a449f0()
{
    FUN_141b41e60(this);
    flag = 0;
}
}   // namespace f4m_140a449f0

// @f4 0x140a44a10
namespace f4m_140a44a10 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool FUN_140a44a10(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a44a10

// @f4 0x140a44a90
namespace f4m_140a44a90 {
// BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceClearHUDMessagesEvent* g_145a61b68;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceClearHUDMessagesEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearHUDMessagesEventSingleton::KillSDM()
{
    if (g_145a61b68) {
        g_145a61b68->~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
        g_145a61b68 = nullptr;
    }
}
}   // namespace f4m_140a44a90

// @f4 0x140a44ac0
namespace f4m_140a44ac0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage* g_145a61b78;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSingleton::KillSDM()
{
    if (g_145a61b78) {
        g_145a61b78->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
        g_145a61b78 = nullptr;
    }
}
}   // namespace f4m_140a44ac0

// @f4 0x140a44af0
namespace f4m_140a44af0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent* g_145a61b98;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSingleton::KillSDM()
{
    if (g_145a61b98) {
        g_145a61b98->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
        g_145a61b98 = nullptr;
    }
}
}   // namespace f4m_140a44af0

// @f4 0x140a44b20
namespace f4m_140a44b20 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName* g_145a61b88;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfNameSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfNameSingleton::KillSDM()
{
    if (g_145a61b88) {
        g_145a61b88->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName();
        g_145a61b88 = nullptr;
    }
}
}   // namespace f4m_140a44b20

// @f4 0x140a44b50
namespace f4m_140a44b50 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent* g_145a61b70;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSingleton::KillSDM()
{
    if (g_145a61b70) {
        g_145a61b70->~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
        g_145a61b70 = nullptr;
    }
}
}   // namespace f4m_140a44b50

// @f4 0x140a44b80
namespace f4m_140a44b80 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent* g_145a61ba8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSingleton::KillSDM()
{
    if (g_145a61ba8) {
        g_145a61ba8->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
        g_145a61ba8 = nullptr;
    }
}
}   // namespace f4m_140a44b80

// @f4 0x140a44bb0
namespace f4m_140a44bb0 {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage* g_145a61bb0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSingleton::KillSDM()
{
    if (g_145a61bb0) {
        g_145a61bb0->~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
        g_145a61bb0 = nullptr;
    }
}
}   // namespace f4m_140a44bb0

// @f4 0x140a44be0
namespace f4m_140a44be0 {
// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent* g_145a61b90;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSingleton::KillSDM()
{
    if (g_145a61b90) {
        g_145a61b90->~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
        g_145a61b90 = nullptr;
    }
}
}   // namespace f4m_140a44be0

// @f4 0x140a44c10
namespace f4m_140a44c10 {
// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
};

extern BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName* g_145a61b80;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSingleton::KillSDM()
{
    if (g_145a61b80) {
        g_145a61b80->~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
        g_145a61b80 = nullptr;
    }
}
}   // namespace f4m_140a44c10

// @f4 0x140a44c40
namespace f4m_140a44c40 {
// BSTGlobalEvent::EventSource<HasHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceHasHUDMessagesEvent* g_145a61bb8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHasHUDMessagesEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHasHUDMessagesEventSingleton::KillSDM()
{
    if (g_145a61bb8) {
        g_145a61bb8->~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
        g_145a61bb8 = nullptr;
    }
}
}   // namespace f4m_140a44c40

// @f4 0x140a44c70
namespace f4m_140a44c70 {
// BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent* g_145a61ba0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSingleton::KillSDM()
{
    if (g_145a61ba0) {
        g_145a61ba0->~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
        g_145a61ba0 = nullptr;
    }
}
}   // namespace f4m_140a44c70

// @f4 0x140a44ca0
namespace f4m_140a44ca0 {
// BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceClearHUDMessagesEvent* g_145a61b68;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>>>>
struct BSTGlobalEvent_EventSourceClearHUDMessagesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearHUDMessagesEventSDMBase::KillSDM()
{
    if (g_145a61b68) {
        g_145a61b68->~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
        g_145a61b68 = nullptr;
    }
}
}   // namespace f4m_140a44ca0

// @f4 0x140a44cd0
namespace f4m_140a44cd0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage* g_145a61b78;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSDMBase::KillSDM()
{
    if (g_145a61b78) {
        g_145a61b78->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
        g_145a61b78 = nullptr;
    }
}
}   // namespace f4m_140a44cd0

// @f4 0x140a44d00
namespace f4m_140a44d00 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent* g_145a61b98;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSDMBase::KillSDM()
{
    if (g_145a61b98) {
        g_145a61b98->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
        g_145a61b98 = nullptr;
    }
}
}   // namespace f4m_140a44d00

// @f4 0x140a44d30
namespace f4m_140a44d30 {
struct SingletonObject {
    virtual void Destroy(uint32_t releaseMemory);
};

extern SingletonObject* DAT_145a61b88;

void FUN_140a44d30()
{
    if (DAT_145a61b88) {
        DAT_145a61b88->Destroy(0);
        DAT_145a61b88 = 0;
    }
}
}   // namespace f4m_140a44d30

// @f4 0x140a44d60
namespace f4m_140a44d60 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent* g_145a61b70;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSDMBase::KillSDM()
{
    if (g_145a61b70) {
        g_145a61b70->~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
        g_145a61b70 = nullptr;
    }
}
}   // namespace f4m_140a44d60

// @f4 0x140a44d90
namespace f4m_140a44d90 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent* g_145a61ba8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSDMBase::KillSDM()
{
    if (g_145a61ba8) {
        g_145a61ba8->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
        g_145a61ba8 = nullptr;
    }
}
}   // namespace f4m_140a44d90

// @f4 0x140a44dc0
namespace f4m_140a44dc0 {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage* g_145a61bb0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>>>>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSDMBase::KillSDM()
{
    if (g_145a61bb0) {
        g_145a61bb0->~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
        g_145a61bb0 = nullptr;
    }
}
}   // namespace f4m_140a44dc0

// @f4 0x140a44df0
namespace f4m_140a44df0 {
// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent* g_145a61b90;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>>>>
struct BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSDMBase::KillSDM()
{
    if (g_145a61b90) {
        g_145a61b90->~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
        g_145a61b90 = nullptr;
    }
}
}   // namespace f4m_140a44df0

// @f4 0x140a44e20
namespace f4m_140a44e20 {
// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
};

extern BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName* g_145a61b80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>>>>
struct BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSDMBase::KillSDM()
{
    if (g_145a61b80) {
        g_145a61b80->~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
        g_145a61b80 = nullptr;
    }
}
}   // namespace f4m_140a44e20

// @f4 0x140a44e50
namespace f4m_140a44e50 {
// BSTGlobalEvent::EventSource<HasHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceHasHUDMessagesEvent* g_145a61bb8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>>>>
struct BSTGlobalEvent_EventSourceHasHUDMessagesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHasHUDMessagesEventSDMBase::KillSDM()
{
    if (g_145a61bb8) {
        g_145a61bb8->~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
        g_145a61bb8 = nullptr;
    }
}
}   // namespace f4m_140a44e50

// @f4 0x140a44e80
namespace f4m_140a44e80 {
// BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent* g_145a61ba0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>>>>
struct BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSDMBase::KillSDM()
{
    if (g_145a61ba0) {
        g_145a61ba0->~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
        g_145a61ba0 = nullptr;
    }
}
}   // namespace f4m_140a44e80

// @f4 0x140a44eb0
namespace f4m_140a44eb0 {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkClearHUDMessagesEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkClearHUDMessagesEvent*));
}
}   // namespace f4m_140a44eb0

// @f4 0x140a44ee0
namespace f4m_140a44ee0 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage*));
}
}   // namespace f4m_140a44ee0

// @f4 0x140a44f10
namespace f4m_140a44f10 {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent*));
}
}   // namespace f4m_140a44f10

// @f4 0x140a44f40
namespace f4m_140a44f40 {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName*));
}
}   // namespace f4m_140a44f40

// @f4 0x140a44f70
namespace f4m_140a44f70 {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent*));
}
}   // namespace f4m_140a44f70

// @f4 0x140a44fa0
namespace f4m_140a44fa0 {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace f4m_140a44fa0

// @f4 0x140a44fd0
namespace f4m_140a44fd0 {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCanDisplayNextHUDMessagePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCanDisplayNextHUDMessage*));
}
}   // namespace f4m_140a44fd0
