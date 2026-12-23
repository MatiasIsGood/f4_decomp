// src/f4staging/f4blk_140a90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x140a9d040
namespace f4m_140a9d040 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a9d040(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a9d040

// @f4 0x140a9d0e0
namespace f4m_140a9d0e0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a9d0e0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a9d0e0

// @f4 0x140a9d180
namespace f4m_140a9d180 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a9d180(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a9d180

// @f4 0x140a9d220
namespace f4m_140a9d220 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a9d220(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a9d220

// @f4 0x140a9d2e0
namespace f4m_140a9d2e0 {
extern "C" {
    void FUN_140a9da60(void* param);
}

void FUN_140a9d2e0(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        FUN_140a9da60(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}
}   // namespace f4m_140a9d2e0

// @f4 0x140a9d300
namespace f4m_140a9d300 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void FUN_140a9d300(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140a9d300

// @f4 0x140a9d4f0
namespace f4m_140a9d4f0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_140a9d4f0();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_140a9d4f0()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140a9d4f0

// @f4 0x140a9d530
namespace f4m_140a9d530 {
struct InlineByteArray128 {
  uint32_t capacityFlags;
  union Storage {
    void *heap;
    uint8_t inlineBytes[128];
  } storage;
  BSTArrayBase elements;
  void *Data() {
    return capacityFlags & 0x80000000 ? storage.inlineBytes : storage.heap;
  }
};
static_assert(offsetof(InlineByteArray128, elements) == 0x88,
              "inline array layout");
extern void FUN_140aa1be0(InlineByteArray128 *array, uint32_t begin,
                          uint32_t end);
extern void FUN_141b11be0(InlineByteArray128 *array);
extern void FUN_141b10fc0(BSTArrayBase *array);
// src: reasoned — destroys the live inline-array range and releases its
// storage.
void DestroyAlternateInlineByteArray128(InlineByteArray128 *array) {
  if (array->Data()) {
    FUN_140aa1be0(array, 0, array->elements.size);
    FUN_141b11be0(array);
    array->elements.size = 0;
  }
  FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_140a9d530

// @f4 0x140a9d5a0
namespace f4m_140a9d5a0 {
struct Inner
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[0x8];
    Inner inner;
};

void FUN_141b11be0(Inner* inner);
void FUN_141b10fc0(uint32_t* value);

void FUN_140a9d5a0(Object* object)
{
    Inner* inner = &object->inner;
    void* target = (inner->flags & 0x80000000) != 0 ? (void*)&inner->pointer : inner->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(inner);
        inner->value = 0;
    }
    FUN_141b10fc0(&inner->value);
}
}   // namespace f4m_140a9d5a0

// @f4 0x140a9d5e0
namespace f4m_140a9d5e0 {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void FUN_141b427e0(void* string);  // BSFixedString's destructor
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)
void FUN_140a8c770(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's reset, written out as a free function). When it holds a value,
// destroys the three strings (last first) and the base part, then marks it empty.
void FUN_140a9d5e0(OptionalStringRecord* optional)
{
    if (optional->present) {
        FUN_141b427e0(&optional->stringA0);
        FUN_141b41e60(&optional->string98);
        FUN_141b427e0(&optional->string90);
        FUN_140a8c770(optional);
        optional->present = false;
    }
}
}   // namespace f4m_140a9d5e0

// @f4 0x140a9d630
namespace f4m_140a9d630 {
struct PipboyActiveSink
{
    const void* volatile dispatch;
    bool active;
    bool hasValue;
};

struct PipboyActiveSource;
struct PipboyEventState
{
    const void* dispatch;
    uint64_t eventState;
    PipboyActiveSource* Source()
    {
        return reinterpret_cast<PipboyActiveSource*>(this + 1);
    }
};

extern PipboyEventState* DAT_145a65b28;
extern const char DAT_142d18ae8;
extern const char DAT_142d18ad0;
void FUN_140aa6a40(PipboyActiveSource* source, PipboyActiveSink* sink);

void FUN_140a9d630(PipboyActiveSink* sink)
{
    sink->dispatch = &DAT_142d18ae8;
    if (PipboyEventState* events = DAT_145a65b28)
        FUN_140aa6a40(events->Source(), sink);
    if (sink->hasValue)
        sink->hasValue = false;
    sink->dispatch = &DAT_142d18ad0;
}
}   // namespace f4m_140a9d630

// @f4 0x140a9d680
namespace f4m_140a9d680 {
extern "C" void* DAT_142d18ab8;
extern "C" void* DAT_142d18aa0;
extern "C" void* DAT_145a5f758;
extern "C" void FUN_140aa6d80(void* self, void* sink);

struct BSTValueEventSink_140a9d680 {
    void* vtable;
    uint8_t unk08[0x30];
    uint8_t f38;
    uint8_t unk39[7];
    uint8_t f40;
};

extern "C" void FUN_140a9d680(BSTValueEventSink_140a9d680* self)
{
    self->vtable = &DAT_142d18ab8;
    void* p = DAT_145a5f758;
    if (p != nullptr) {
        FUN_140aa6d80(reinterpret_cast<uint8_t*>(p) + 0x10, self);
    }
    if (self->f40 != 0) {
        if (self->f38 != 0) {
            self->f38 = 0;
        }
        self->f40 = 0;
    }
    self->vtable = &DAT_142d18aa0;
}
}   // namespace f4m_140a9d680

// @f4 0x140a9d6d0
namespace f4m_140a9d6d0 {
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

// src: RTTI (BlockPipboyOpeningEvent): the event; its value is one byte.
class BlockPipboyOpeningEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<BlockPipboyOpeningEvent>>* DAT_145a65b20;  // where requests come from

void FUN_140aa6560(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140aa0e00(BSTValueEventSource<BlockPipboyOpeningEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<BlockPipboyOpeningEvent>::~BSTValueEventSource()
{
    if (DAT_145a65b20) {
        FUN_140aa6560(DAT_145a65b20->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140aa0e00(this);
    }
}

// src: RTTI (BSTValueEventSource<BlockPipboyOpeningEvent>'s destructor, written out as a free function).
void FUN_140a9d6d0(BSTValueEventSource<BlockPipboyOpeningEvent>* source)
{
    source->BSTValueEventSource<BlockPipboyOpeningEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a9d6d0

// @f4 0x140a9d760
namespace f4m_140a9d760 {
// BSTValueEventSource<QuickContainerStateEvent>::~BSTValueEventSource<QuickContainerStateEvent>
//   src: PC_PDB_2019 0x140a9d760
// Drops the requested value events of a HUD quick container: the source leaves the global request-event
// source, the pending value is cleared, and the class falls back to its base vtable.

// Member destroys that stay out of line in the game.
void FUN_140a8c770(void *items);  // ~BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >
void FUN_141b427e0(void *text);   // ~BSFixedStringCS
void FUN_141b41e60(void *text);   // ~BSFixedString
void FUN_140aa1640(void *source); // BSTValueEventSource<QuickContainerStateEvent>::ClearValue
void FUN_140aa6700(void *source, void *sink); // BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent> >::UnregisterSink

extern const unsigned char DAT_142d18a10[]; // vtable of BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent> >
extern const unsigned char DAT_142d18a28[]; // vtable of BSTValueEventSource<QuickContainerStateEvent>
extern unsigned __int64 DAT_145a65860; // pinstanceS of the global request-event source

struct BSFixedStringCS { // src: PDB 1.10.155
    const char *data;
};

struct QuickContainerStateData { // src: PDB 1.10.155
    unsigned char ItemDataA[0x88]; // BSTSmallArray<InventoryItemDisplayData, 5>
    unsigned int hContainerRef;
    unsigned int hInventoryRef;
    BSFixedStringCS AButtonText;    // 0x98
    BSFixedString ContainerName;    // 0xA0
    BSFixedStringCS PerkButtonText; // 0xA8
    int SelectedClipIndex;          // 0xB0
    int eMode;                      // 0xB4
    bool PerkButtonEnabled;
    bool IsNewContainer;
    bool AddedDroppedItems;
    bool IsLocked;
    bool ButtonAEnabled;
    bool ButtonXEnabled;
    bool RefreshContainerSize;
    bool ContainerActivated;
};

struct BSTOptional { // src: PDB 1.10.155
    union {
        __declspec(align(8)) unsigned char AlignedBuffer[184];
        QuickContainerStateData Value;
    };
    bool hasValue;
};

class BSTValueEventSource { // src: PDB 1.10.155
public:
    void FUN_140a9d760();

    void *__vftable;            // 0x000
    BSTOptional OptionalValue;  // 0x008
    BSSpinLock DataLock;        // 0x0C8
};

void BSTValueEventSource::FUN_140a9d760() {
    BSTOptional *optionalValue = &this->OptionalValue;

    this->__vftable = (void *)DAT_142d18a28;
    if (DAT_145a65860)
        FUN_140aa6700((void *)(DAT_145a65860 + 0x10), this);
    FUN_140aa1640(this);
    if (optionalValue->hasValue) {
        FUN_141b427e0(&optionalValue->Value.PerkButtonText);
        FUN_141b41e60(&optionalValue->Value.ContainerName);
        FUN_141b427e0(&optionalValue->Value.AButtonText);
        FUN_140a8c770(&optionalValue->Value.ItemDataA);
        optionalValue->hasValue = false;
    }
    this->__vftable = (void *)DAT_142d18a10;
}
}   // namespace f4m_140a9d760

// @f4 0x140a9d7f0
namespace f4m_140a9d7f0 {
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

// src: RTTI (RolloverSuppressedEvent): the event; its value is one byte.
class RolloverSuppressedEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<RolloverSuppressedEvent>>* DAT_145a65b18;  // where requests come from

void FUN_140aa68a0(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140aa1050(BSTValueEventSource<RolloverSuppressedEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<RolloverSuppressedEvent>::~BSTValueEventSource()
{
    if (DAT_145a65b18) {
        FUN_140aa68a0(DAT_145a65b18->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140aa1050(this);
    }
}

// src: RTTI (BSTValueEventSource<RolloverSuppressedEvent>'s destructor, written out as a free function).
void FUN_140a9d7f0(BSTValueEventSource<RolloverSuppressedEvent>* source)
{
    source->BSTValueEventSource<RolloverSuppressedEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a9d7f0

// @f4 0x140a9d880
namespace f4m_140a9d880 {
struct RegisteredObject140a9d880 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a9cdc0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b08;

void FUN_140a9d880(RegisteredObject140a9d880* self)
{
    FUN_140a9cdc0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b08 = nullptr;
}
}   // namespace f4m_140a9d880

// @f4 0x140a9d8b0
namespace f4m_140a9d8b0 {
struct RegisteredObject140a9d8b0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a9ce60(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b20;

void FUN_140a9d8b0(RegisteredObject140a9d8b0* self)
{
    FUN_140a9ce60(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b20 = nullptr;
}
}   // namespace f4m_140a9d8b0

// @f4 0x140a9d8e0
namespace f4m_140a9d8e0 {
struct RegisteredObject140a9d8e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a9cf00(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b30;

void FUN_140a9d8e0(RegisteredObject140a9d8e0* self)
{
    FUN_140a9cf00(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b30 = nullptr;
}
}   // namespace f4m_140a9d8e0

// @f4 0x140a9d910
namespace f4m_140a9d910 {
namespace BSTGlobalEvent
{
struct KillSDMEvent;
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

class BehaviorGraphSpecificDataLookupSingleton;
extern BehaviorGraphSpecificDataLookupSingleton* DAT_145a65b18; // singleton instance

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Op>
struct BSTSingletonSDM {
    ~BSTSingletonSDM() { DAT_145a65b18 = nullptr; }
};

struct SpecificDataLookupMap;
void FUN_140a9cfa0(SpecificDataLookupMap* lookup) throw();

struct SpecificDataLookupMap {
    ~SpecificDataLookupMap() { FUN_140a9cfa0(this); }
    void* entries[6];
};

class BehaviorGraphSpecificDataLookupSingleton
    : public BSTSingletonSDM<BehaviorGraphSpecificDataLookupSingleton, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    int ProcessEvent(const BSTGlobalEvent::KillSDMEvent& event, void* source);

    uint64_t unknown08;
    SpecificDataLookupMap lookup;
};

// src: RTTI (BehaviorGraphSpecificDataLookupSingleton, BSTEventSink<BSTGlobalEvent::KillSDMEvent>, BSTSingletonSDM)
void DestroyBehaviorGraphSpecificDataLookupSingleton(BehaviorGraphSpecificDataLookupSingleton* singleton)
{
    singleton->BehaviorGraphSpecificDataLookupSingleton::~BehaviorGraphSpecificDataLookupSingleton();
}
}   // namespace f4m_140a9d910

// @f4 0x140a9d940
namespace f4m_140a9d940 {
struct RegisteredObject140a9d940 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a9d040(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b40;

void FUN_140a9d940(RegisteredObject140a9d940* self)
{
    FUN_140a9d040(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b40 = nullptr;
}
}   // namespace f4m_140a9d940

// @f4 0x140a9d970
namespace f4m_140a9d970 {
struct RegisteredObject140a9d970 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a9d0e0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b28;

void FUN_140a9d970(RegisteredObject140a9d970* self)
{
    FUN_140a9d0e0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b28 = nullptr;
}
}   // namespace f4m_140a9d970

// @f4 0x140a9d9a0
namespace f4m_140a9d9a0 {
struct RegisteredObject140a9d9a0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a9d180(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b10;

void FUN_140a9d9a0(RegisteredObject140a9d9a0* self)
{
    FUN_140a9d180(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b10 = nullptr;
}
}   // namespace f4m_140a9d9a0

// @f4 0x140a9d9d0
namespace f4m_140a9d9d0 {
struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct KillEventSource
{
    const void* sinkVtable;
    void* globalEventSource;
    EventSource source;
};

extern const void* const DAT_142c4b900[];
extern KillEventSource* DAT_145a65b38;
void FUN_140a9d220(EventSource* source);

void FUN_140a9d9d0(KillEventSource* eventSource)
{
    FUN_140a9d220(&eventSource->source);
    eventSource->sinkVtable = DAT_142c4b900;
    DAT_145a65b38 = 0;
}
}   // namespace f4m_140a9d9d0

// @f4 0x140a9da60
namespace f4m_140a9da60 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class RefObj_140a9da60
{
public:
    virtual ~RefObj_140a9da60();
    volatile long refCount;   // 0x08
};

struct Holder_140a9da60
{
    void* buffer;            // 0
    uint64_t pad8;
    RefObj_140a9da60* ref;   // 0x10
    void FUN_140a9da60();
};

void Holder_140a9da60::FUN_140a9da60()
{
    RefObj_140a9da60* r = ref;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        delete r;
    void* mem = buffer;
    if (mem) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, mem, false);
        buffer = 0;
    }
}
}   // namespace f4m_140a9da60

// @f4 0x140a9dad0
namespace f4m_140a9dad0 {
void FUN_140aa1470(void* apArray, bool abClear);              // BSTArray<...>::Clear
void FUN_141b10fc0(BSTArrayBase* apBase);                     // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);       // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void FUN_140a9cd20(void* apThis);                             // BSTEventSource<InvInterfaceStateChangeEvent>::~BSTEventSource

// InventoryUserUIInterface  // src: PDB 1.10.155
struct InventoryUserUIInterface
{
    char base[0x60];                    // BSTEventSource<InvInterfaceStateChangeEvent>
    struct StackedEntriesArray
    {
        BSTArrayHeapAllocator allocator;   // 0x60
        BSTArrayBase arrayBase;            // 0x70
    } StackedEntriesA;
};

// InventoryUserUIInterface::~InventoryUserUIInterface  // src: PDB 1.10.155
void FUN_140a9dad0(InventoryUserUIInterface* apThis)
{
    FUN_140aa1470(&apThis->StackedEntriesA, true);
    FUN_141b10fc0(&apThis->StackedEntriesA.arrayBase);
    FUN_141b11250(&apThis->StackedEntriesA.allocator);
    FUN_140a9cd20(apThis);
}
}   // namespace f4m_140a9dad0

// @f4 0x140a9db10
namespace f4m_140a9db10 {
struct SmallArray;
struct ArrayCount;
void FUN_141b11be0(SmallArray* array);
void FUN_141b10fc0(ArrayCount* count);

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
};

// A small array: capacity with an inline-storage flag, data, count.  src: reasoned name
struct SmallArray {
    uint32_t capacity;
    char unknown004[4];
    void* data;
    ArrayCount count;

    void* Data() { return (capacity & 0x80000000) ? (void*)&data : data; }
    void Destroy()
    {
        if (Data()) {
            FUN_141b11be0(this);
            count.size = 0;
        }
        FUN_141b10fc0(&count);
    }
};

// src: reasoned name
struct Object {
    void** vtable;
    SmallArray array;
};

void FUN_1401a3530(Object* object);

// Frees the array, then runs the base teardown.
void FUN_140a9db10(Object* object)
{
    object->array.Destroy();
    FUN_1401a3530(object);
}
}   // namespace f4m_140a9db10

// @f4 0x140a9db60
namespace f4m_140a9db60 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140a9db60(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140a9db60

// @f4 0x140a9dba0
namespace f4m_140a9dba0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140a9dba0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140a9dba0

// @f4 0x140a9dbe0
namespace f4m_140a9dbe0 {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void FUN_141b427e0(void* string);  // BSFixedString's destructor
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)
void FUN_140a8c770(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's reset, written out as a free function). When it holds a value,
// destroys the three strings (last first) and the base part, then marks it empty.
void FUN_140a9dbe0(OptionalStringRecord* optional)
{
    if (optional->present) {
        FUN_141b427e0(&optional->stringA0);
        FUN_141b41e60(&optional->string98);
        FUN_141b427e0(&optional->string90);
        FUN_140a8c770(optional);
        optional->present = false;
    }
}
}   // namespace f4m_140a9dbe0

// @f4 0x140a9dc50
namespace f4m_140a9dc50 {
extern "C" void FUN_1409e4d20(void* self, void* other);

struct Obj_140a9dc50 {
    uint8_t unk00[0x30];
    uint8_t unk30;
    uint8_t unk31[7];
    uint8_t unk38;
};

extern "C" Obj_140a9dc50* FUN_140a9dc50(Obj_140a9dc50* self, Obj_140a9dc50* other)
{
    if (other != self) {
        if (other->unk38 != 0) {
            FUN_1409e4d20(self, other);
            return self;
        }
        if (self->unk38 != 0) {
            if (self->unk30 != 0) {
                self->unk30 = 0;
            }
            self->unk38 = 0;
        }
    }
    return self;
}
}   // namespace f4m_140a9dc50

// @f4 0x140a9dc90
namespace f4m_140a9dc90 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140a9dc90 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140a9dc90 {
    RefCounted140a9dc90* object;

    SmartPointer140a9dc90* FUN_140a9dc90(const SmartPointer140a9dc90& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140a9dc90* SmartPointer140a9dc90::FUN_140a9dc90(const SmartPointer140a9dc90& other)
{
    RefCounted140a9dc90* newObject = other.object;
    RefCounted140a9dc90* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140a9dc90

// @f4 0x140a9dcd0
namespace f4m_140a9dcd0 {
extern "C" void FUN_140044040(void* self, void* name, uint32_t flags);
extern "C" char DAT_142c4bb83;

struct Cls_140a9dcd0 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

struct RefCounted_140a9dcd0 {
    void** vtable;
    volatile long refCount;
};

extern "C" Cls_140a9dcd0* FUN_140a9dcd0(Cls_140a9dcd0* self, Cls_140a9dcd0* other)
{
    void* rax = other->unk00;
    void* rdx = &DAT_142c4bb83;
    if (rax != nullptr) {
        rdx = rax;
    }
    FUN_140044040(self, rdx, 0);

    void* src = other->unk10;
    void* dst = self->unk10;
    if (src != dst) {
        if (src != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_140a9dcd0*>(src)->refCount);
        }
        self->unk10 = src;
        if (dst != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140a9dcd0*>(dst)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(dst);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(dst, 1);
            }
        }
    }

    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    return self;
}
}   // namespace f4m_140a9dcd0

// @f4 0x140a9dd50
namespace f4m_140a9dd50 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

void FUN_141b42850();

Object* FUN_140a9dd50(Object* apThis, Arg1* apArg1)
{
	FUN_141b42850();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned char)apArg1->u14;
	apThis->u15 = (unsigned char)apArg1->u15;
	apThis->u16 = (unsigned char)apArg1->u16;
	apThis->u17 = (unsigned char)apArg1->u17;
	return apThis;
}
}   // namespace f4m_140a9dd50
