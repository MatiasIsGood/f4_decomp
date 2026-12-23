// src/f4staging/f4blk_140a00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x140a0c030
namespace f4m_140a0c030 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d13bf8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a0c030(void** self, uint32_t flags) {
    *self = DAT_142d13bf8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a0c030

// @f4 0x140a0c080
namespace f4m_140a0c080 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a0bdc0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a0c080(void* apArg1, int apArg2)
{
    FUN_140a0bdc0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a0c080

// @f4 0x140a0c0e0
namespace f4m_140a0c0e0 {
extern void* DAT_145a60490;
extern const void* const DAT_142c4b900[];
void FUN_140a0bcb0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfEndLoadGameEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfEndLoadGameEvent(void* object, uint32_t flags) {
    FUN_140a0bcb0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60490 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a0c0e0

// @f4 0x140a0c150
namespace f4m_140a0c150 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a0a240(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a0c150(void* apArg1, int apArg2)
{
    FUN_140a0a240(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a0c150

// @f4 0x140a0c1b0
namespace f4m_140a0c1b0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* FUN_140a0c1b0(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a0c1b0

// @f4 0x140a0c230
namespace f4m_140a0c230 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a0c230(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a0c230

// @f4 0x140a0c290
namespace f4m_140a0c290 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_140a0c290(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140a0c290

// @f4 0x140a0c2f0
namespace f4m_140a0c2f0 {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndMode;
    union
    {
        void* heap;
        uint64_t inlineStorage[InlineBytes / sizeof(uint64_t)];
    };

    void* Data()
    {
        if (capacityAndMode & 0x80000000u)
            return inlineStorage;
        return heap;
    }
};

struct RefCountedValue
{
    void* dispatch;
    long references;
};

struct SharedValue
{
    RefCountedValue* value;

    SharedValue(const SharedValue& other) : value(other.value)
    {
        if (other.value)
            _InterlockedIncrement(&other.value->references);
    }
};

struct Entry
{
    SharedValue value;
    uint32_t firstIndex;
    uint32_t secondIndex;
};

struct EntryArray
{
    BSTSmallArrayHeapAllocator<1024> storage;
    BSTArrayBase count;

    uint32_t FUN_140a0c2f0(const Entry& entry);
};

uint32_t EntryArray::FUN_140a0c2f0(const Entry& entry)
{
    const uint32_t capacity = storage.capacityAndMode & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > allocator(&storage);
    const uint32_t index = count.AddUninitialized(allocator, capacity, sizeof(Entry));
    if (index != uint32_t(-1))
        new (static_cast<Entry*>(storage.Data()) + index) Entry(entry);
    return index;
}
}   // namespace f4m_140a0c2f0

// @f4 0x140a0c390
namespace f4m_140a0c390 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a0c390(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a0c390

// @f4 0x140a0c3d0
namespace f4m_140a0c3d0 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140a0c3d0(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a0c3d0

// @f4 0x140a0c410
namespace f4m_140a0c410 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x400 bytes inline (count after the inline space).
struct SmallArray400 : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_140a0c410(SmallArray400* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x10);
}
}   // namespace f4m_140a0c410

// @f4 0x140a0c450
namespace f4m_140a0c450 {
struct Payload_140a0c450 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Entry_140a0c450 {
    Entry_140a0c450() : valid(false) {}

    Payload_140a0c450 payload;
    bool valid;
};

struct Sink_140a0c450 {
    uint32_t unk00;
};

struct Manager_140a0c450 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Sink_140a0c450 sink;
};

struct Owner_140a0c450 {
    uint32_t unk00;
    uint32_t unk04;
    Payload_140a0c450 payload;
    bool enabled;
    uint8_t unk29;
    uint16_t unk2a;
    uint32_t unk2c;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t mode);
Manager_140a0c450* FUN_140a07e50(void* type, void* context);
void FUN_140a0c860(Sink_140a0c450* sink, Entry_140a0c450* entry);

extern char DAT_145a603e0;
extern uint8_t* DAT_1458cec18;
extern Manager_140a0c450* DAT_145a60368;

void FUN_140a0c450(Owner_140a0c450* self)
{
    BSSpinLock* held = &self->lock;
    FUN_1400244d0(held, 0);

    if (self->enabled) {
        Entry_140a0c450 entry;
        memcpy_s(&entry.payload, sizeof(entry.payload), &self->payload, sizeof(self->payload));
        entry.valid = true;
        Manager_140a0c450* manager = DAT_145a60368;
        if (manager == 0) {
            manager = FUN_140a07e50(&DAT_145a603e0, DAT_1458cec18 + 0x10);
            DAT_145a60368 = manager;
        }
        FUN_140a0c860(&manager->sink, &entry);
    } else {
        Entry_140a0c450 entry;
        Manager_140a0c450* manager = DAT_145a60368;
        if (manager == 0) {
            manager = FUN_140a07e50(&DAT_145a603e0, DAT_1458cec18 + 0x10);
            DAT_145a60368 = manager;
        }
        FUN_140a0c860(&manager->sink, &entry);
    }

    if (held != 0) {
        uint32_t previous = held->lockCount;
        uint32_t remaining = previous - 1;
        if (remaining == 0) {
            held->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&held->lockCount, remaining, previous);
        } else {
            _InterlockedDecrement((long*)&held->lockCount);
        }
    }
}
}   // namespace f4m_140a0c450

// @f4 0x140a0c540
namespace f4m_140a0c540 {
struct BSTEventSinkEndLoadGameEvent;  // BSTEventSink<EndLoadGameEvent>

// BSTArray<BSTEventSink<EndLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkEndLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkEndLoadGameEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a0c540

// @f4 0x140a0c570
namespace f4m_140a0c570 {
// src: PC_PDB_2019 0x140a0c570
// void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDActiveEffectsModel.cpp): destroys the entries and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// The effect object an entry holds (reduced: reference count at +8).
class ActiveEffect140a0c570
{
public:
    virtual ~ActiveEffect140a0c570();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (PlayerActiveEffectData, reduced)
struct PlayerActiveEffectData
{
    BSTSmartPointer<ActiveEffect140a0c570, BSTSmartPointerIntrusiveRefCount> spEffect;   // 00
    uint32_t uiFlags;                                                                    // 08
};

template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory);
}   // namespace f4m_140a0c570

// @f4 0x140a0c610
namespace f4m_140a0c610 {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x20-byte held value, its flag at
// +0x28 and the lock at +0x30.
struct ValueSourceFieldsF28L30 {
    void* vtable;            // 00
    char value[0x20];        // 08
    bool present;            // 28
    char pad29[0x7];     // 29
    BSSpinLock lock;         // 30
};

void FUN_140a0c450(ValueSourceFieldsF28L30* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140a0c610(ValueSourceFieldsF28L30* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140a0c450(source);
}
}   // namespace f4m_140a0c610

// @f4 0x140a0c690
namespace f4m_140a0c690 {
struct RefCounted_140a0c690
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct SlotEntry_140a0c690
{
    RefCounted_140a0c690* object;
    uint64_t unk08;
};

struct SlotArrayHeader_140a0c690
{
    uint32_t flags;
    uint32_t unk04;
    SlotEntry_140a0c690* heapEntries;
};

static inline SlotEntry_140a0c690* GetSlotEntries_140a0c690(SlotArrayHeader_140a0c690* header)
{
    if (header->flags & 0x80000000u)
        return reinterpret_cast<SlotEntry_140a0c690*>(reinterpret_cast<uint8_t*>(header) + 8);
    return header->heapEntries;
}

void FUN_140a0c690(SlotArrayHeader_140a0c690* header, uint32_t index, uint32_t count)
{
    SlotEntry_140a0c690* entry = GetSlotEntries_140a0c690(header) + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCounted_140a0c690* object = entry->object;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++entry;
    }
}
}   // namespace f4m_140a0c690

// @f4 0x140a0c6f0
namespace f4m_140a0c6f0 {
// src: reasoned name. The record: flags at +0x70 and a base value at +0xc8.
struct BaseValueRecord {
    char unk00[0x70];
    uint32_t flags;     // 70
    char unk74[0x54];
    float baseValue;    // C8
};

// src: reasoned name. An object with its record at +0x10.
struct RecordedObject {
    char unk00[0x10];
    BaseValueRecord* record;  // 10
};

int32_t FUN_14006d290(RecordedObject* object);  // the whole-number part

// src: reasoned name. The whole-number part plus the record's base value (none when flags 0x600 are set).
float FUN_140a0c6f0(RecordedObject* object)
{
    BaseValueRecord* record = object->record;
    float base;
    if (!(record->flags & 0x600)) {
        base = record->baseValue;
    } else {
        base = 0.0f;
    }
    return (float)FUN_14006d290(object) + base;
}
}   // namespace f4m_140a0c6f0

// @f4 0x140a0c760
namespace f4m_140a0c760 {
// src: reasoned name. A 0x20-byte value that may be absent, its flag at +0x20.
struct OptionalCompared20 {
    char bytes[0x20];  // 00
    bool present;      // 20
};

// src: reasoned name. Whether the optional holds a value equal to the given one.
bool FUN_140a0c760(const OptionalCompared20* optional, const void* value)
{
    if (optional->present && memcmp(optional, value, 0x20) == 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a0c760

// @f4 0x140a0c790
namespace f4m_140a0c790 {
// BSTGlobalEvent::EventSource<EndLoadGameEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceEndLoadGameEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceEndLoadGameEvent();
};

extern BSTGlobalEvent_EventSourceEndLoadGameEvent* g_145a60490;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceEndLoadGameEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceEndLoadGameEventSingleton::KillSDM()
{
    if (g_145a60490) {
        g_145a60490->~BSTGlobalEvent_EventSourceEndLoadGameEvent();
        g_145a60490 = nullptr;
    }
}
}   // namespace f4m_140a0c790

// @f4 0x140a0c7c0
namespace f4m_140a0c7c0 {
// BSTGlobalEvent::EventSource<EndLoadGameEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceEndLoadGameEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceEndLoadGameEvent();
};

extern BSTGlobalEvent_EventSourceEndLoadGameEvent* g_145a60490;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>
struct BSTGlobalEvent_EventSourceEndLoadGameEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceEndLoadGameEventSDMBase::KillSDM()
{
    if (g_145a60490) {
        g_145a60490->~BSTGlobalEvent_EventSourceEndLoadGameEvent();
        g_145a60490 = nullptr;
    }
}
}   // namespace f4m_140a0c7c0

// @f4 0x140a0c7f0
namespace f4m_140a0c7f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a0c7f0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a0c7f0

// @f4 0x140a0c820
namespace f4m_140a0c820 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x400 bytes inline (count after the inline space).
struct SmallArray400 : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x10-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void FUN_140a0c820(SmallArray400* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0x10);
}
}   // namespace f4m_140a0c820

// @f4 0x140a0c860
namespace f4m_140a0c860 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a0c860Functor {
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
        Unknown140a0c860Functor functor;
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

class UnknownEvent140a0c860;
class Unknown140a0c860;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a0c860 {
public:
    virtual ~UnknownSink140a0c860();
    virtual int ProcessEvent(const UnknownEvent140a0c860* event, Unknown140a0c860* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a0c860 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a0c860*> sinks;
    BSTArray<UnknownSink140a0c860*> pendingRegisters;
    BSTArray<UnknownSink140a0c860*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a0c860(const UnknownEvent140a0c860* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a0c860::FUN_140a0c860(const UnknownEvent140a0c860* event)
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
    uint32_t count = lock.lockCount;
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}
}   // namespace f4m_140a0c860

// @f4 0x140a0cc00
namespace f4m_140a0cc00 {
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

struct EndLoadGameEvent;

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

extern BSTGlobalEvent::EventSource<EndLoadGameEvent >* g_145a60490;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<EndLoadGameEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a60490) {
        g_145a60490->~EventSource();
        g_145a60490 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a0cc00

// @f4 0x140a0ccc0
namespace f4m_140a0ccc0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140a0ccc0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a0ccc0

// @f4 0x140a0ce70
namespace f4m_140a0ce70 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140a0ce70(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a0ce70
