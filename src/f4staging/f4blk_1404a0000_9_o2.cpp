// src/f4staging/f4blk_1404a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1404a90e0
namespace f4m_1404a90e0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

extern "C" void FUN_1404a90e0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_142936d38(p + 0x20, 0, 0xC50);
    FUN_142936d38(p + 0xC70, 0, 0x18A);
}
}   // namespace f4m_1404a90e0

// @f4 0x1404a9120
namespace f4m_1404a9120 {
struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t type;

    bool IsLinked() const { return ((flags >> 3) & 1) != 0; }
};

struct DefaultObject : Form
{
    Form* object;
};

union DefaultObjectLink
{
    uint32_t formId;
    Form* form;
};

const uint32_t defaultObjectCount = 394;

struct DefaultObjectDescription
{
    uint8_t type;
    uint32_t category;
    const char* description;
    const char* editorId;
    const char* displayName;
};

struct DefaultObjectManager : Form
{
    DefaultObjectLink objects[defaultObjectCount];
    bool resolved[defaultObjectCount];

    void FUN_1404a9120();
};

struct DefaultObjectBindings;

extern DefaultObjectDescription DAT_1436ebc58[defaultObjectCount];
Form* FUN_140152c90(uint32_t formId);
Form* FUN_140152eb0(const char* editorId);
Form* FUN_14082f6b0(uint32_t formId);
void FUN_140153d70(Form* form, bool linked);
DefaultObjectBindings* FUN_1404a92a0();
struct BindingChanges
{
    bool changed;
};

void FUN_1404a9860(DefaultObjectBindings* bindings, BindingChanges* changes);

void DefaultObjectManager::FUN_1404a9120()
{
    if (!IsLinked())
    {
        const DefaultObjectDescription* descriptions = DAT_1436ebc58;
        for (size_t index = 0; index < defaultObjectCount; ++index, ++descriptions)
        {
            if (!resolved[index])
            {
                DefaultObjectLink& object = objects[index];
                const DefaultObjectDescription& description = *descriptions;
                Form* form = object.form = FUN_140152c90(object.formId);
                if (form && form->type != description.type)
                {
                    if (form->type == 0x12)
                        object.form = FUN_14082f6b0(form->formId);
                    else
                        object.form = 0;
                }

                resolved[index] = true;
                if (description.editorId)
                {
                    Form* binding = FUN_140152eb0(description.editorId);
                    if (binding && binding->type == 0x6f && binding->formId == 0)
                        static_cast<DefaultObject*>(binding)->object = object.form;
                }
            }
        }

        FUN_140153d70(this, true);
        BindingChanges changes = {};
        FUN_1404a9860(FUN_1404a92a0(), &changes);
    }
}
}   // namespace f4m_1404a9120

// @f4 0x1404a92a0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404a92a0 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d99f0;
extern uint32_t DAT_1459d9a48;
extern void FUN_142b6b8a0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404a92a0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9a48 & initialized) == 0) {
        DAT_1459d9a48 |= initialized;
        DAT_1459d99f0.Initialize();
        FUN_142936bcc(&FUN_142b6b8a0);
    }
    return &DAT_1459d99f0;
}
}   // namespace f4m_1404a92a0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404a9370
namespace f4m_1404a9370 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTEventSink<DefaultObjectsReadyEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDefaultObjectsReadyEvent_Event* a, const BSTEventSinkDefaultObjectsReadyEvent_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1404a9370(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& array, BSTEventSinkDefaultObjectsReadyEvent_Event*& key, uint32_t start, BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1404a9370

// @f4 0x1404a93c0
namespace f4m_1404a93c0 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1404a93c0(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& array, BSTEventSinkDefaultObjectsReadyEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1404a93c0

// @f4 0x1404a9410
namespace f4m_1404a9410 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTEventSink<DefaultObjectsReadyEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDefaultObjectsReadyEvent_Event* a, const BSTEventSinkDefaultObjectsReadyEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1404a9410(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& array, BSTEventSinkDefaultObjectsReadyEvent_Event*& key, BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404a9410

// @f4 0x1404a9470
namespace f4m_1404a9470 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404a9470(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& array, BSTEventSinkDefaultObjectsReadyEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404a9470

// @f4 0x1404a94d0
namespace f4m_1404a94d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1404a94d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1404a94d0

// @f4 0x1404a9510
namespace f4m_1404a9510 {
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
struct LockedLists1404A9510 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404A9510();
};

// Starts unlocked with empty lists.
LockedLists1404A9510::LockedLists1404A9510() : flag(false)
{
}
}   // namespace f4m_1404a9510

// @f4 0x1404a9590
namespace f4m_1404a9590 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1404a9590();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::FUN_1404a9590()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1404a9590

// @f4 0x1404a95f0
namespace f4m_1404a95f0 {
struct DefaultObjectsReadyEvent_EventSink;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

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

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct DefaultObjectsReadyEvent_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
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

// BSTEventSource<DefaultObjectsReadyEvent::Event>
struct DefaultObjectsReadyEvent_EventSource {
    BSSpinLock lock;
    DefaultObjectsReadyEvent_EventSinkPtrArray sinks;
    DefaultObjectsReadyEvent_EventSinkPtrArray pendingRegisters;
    DefaultObjectsReadyEvent_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_1404a95f0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void DefaultObjectsReadyEvent_EventSource::FUN_1404a95f0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1404a95f0

// @f4 0x1404a96f0
namespace f4m_1404a96f0 {
extern const void* const DAT_142c8ebc8[];
void FUN_140152030(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BGSDefaultObjectManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSDefaultObjectManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8ebc8;
    FUN_140152030(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a96f0

// @f4 0x1404a9750
namespace f4m_1404a9750 {
struct Item;

// A BSTArray of item pointers: the heap block, its capacity and the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer to the array; returns its index, or UINT32_MAX when no slot could be added.
uint32_t FUN_1404a9750(ItemArray* array, Item* const& item)
{
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                             sizeof(Item*));
    if (index != UINT32_MAX)
    {
        Item** slot = static_cast<Item**>(array->data) + index;
        if (slot)
        {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1404a9750

// @f4 0x1404a97b0
namespace f4m_1404a97b0 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDefaultObjectsReadyEvent_Event*));
}
}   // namespace f4m_1404a97b0

// @f4 0x1404a97f0
namespace f4m_1404a97f0 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1404a97f0

// @f4 0x1404a9820
namespace f4m_1404a9820 {
// Does nothing (an empty override or callback).
void FUN_1404a9820()
{
}
}   // namespace f4m_1404a9820

// @f4 0x1404a9830
namespace f4m_1404a9830 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDefaultObjectsReadyEvent_Event*));
}
}   // namespace f4m_1404a9830

// @f4 0x1404a9860
namespace f4m_1404a9860 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404a9860Functor {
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
        Unknown1404a9860Functor functor;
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

class UnknownEvent1404a9860;
class Unknown1404a9860;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1404a9860 {
public:
    virtual ~UnknownSink1404a9860();
    virtual int ProcessEvent(const UnknownEvent1404a9860* event, Unknown1404a9860* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1404a9860 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1404a9860*> sinks;
    BSTArray<UnknownSink1404a9860*> pendingRegisters;
    BSTArray<UnknownSink1404a9860*> pendingUnregisters;
    int8_t notifying;

    void FUN_1404a9860(const UnknownEvent1404a9860* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1404a9860::FUN_1404a9860(const UnknownEvent1404a9860* event)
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
}   // namespace f4m_1404a9860

// @f4 0x1404a9b60
namespace f4m_1404a9b60 {
struct TrackedObject;

struct TrackedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TrackedObjectSets {
    BSSpinLock lock;
    TrackedObjectArray primaryObjects;
    TrackedObjectArray secondaryObjects;
    TrackedObjectArray removalObjects;
    uint8_t useSecondary;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);

void FUN_1404a9b60(TrackedObjectSets* sets, TrackedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&sets->lock, NULL);

    if (sets->useSecondary > 0) {
        TrackedObjectArray& secondary = sets->secondaryObjects;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < secondary.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TrackedObject**>(secondary.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&secondary.allocator);
            uint32_t slot = secondary.base.AddUninitialized(functor, secondary.allocator.capacity, sizeof(TrackedObject*));
            if (slot != 0xFFFFFFFF) {
                TrackedObject** entry = &static_cast<TrackedObject**>(secondary.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        TrackedObjectArray& primary = sets->primaryObjects;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < primary.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TrackedObject**>(primary.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&primary.allocator);
            uint32_t slot = primary.base.AddUninitialized(functor, primary.allocator.capacity, sizeof(TrackedObject*));
            if (slot != 0xFFFFFFFF) {
                TrackedObject** entry = &static_cast<TrackedObject**>(primary.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    }
    TrackedObjectArray& removal = sets->removalObjects;
    uint32_t removeIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < removal.base.size && removeIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<TrackedObject**>(removal.allocator.data)[j] == object) {
            removeIndex = j;
        }
    }
    if (removeIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = removal.base.size - removeIndex - 1;
        if (tail < count) {
            count = tail;
        }
        removal.base.MoveItems(removal.allocator.data, removeIndex, removal.base.size - count, count, sizeof(TrackedObject*));
        --removal.base.size;
    }

    uint32_t lockCount = sets->lock.lockCount;
    if (lockCount - 1 == 0) {
        sets->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&sets->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&sets->lock.lockCount);
    }
}
}   // namespace f4m_1404a9b60

// @f4 0x1404a9d10
namespace f4m_1404a9d10 {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1404a9d10(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::FUN_1404a9d10(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkDefaultObjectsReadyEvent_Event*));
    size -= count;
}
}   // namespace f4m_1404a9d10

// @f4 0x1404a9d70
namespace f4m_1404a9d70 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_1404a9d10(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_1404a9d70(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_1404a9d10(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1404a9d70

// @f4 0x1404a9f80
namespace f4m_1404a9f80 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1404a9f80(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404a9f80

// @f4 0x1404a9fe0
namespace f4m_1404a9fe0 {
// FUN_1404a9fe0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1404a9fe0;

class Checker_1404a9fe0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1404a9fe0* a_item);  // 20
};

struct Callback_1404a9fe0 {
    bool*              result;   // 00
    Checker_1404a9fe0* checker;  // 08

    uint32_t FUN_1404a9fe0(void* a_key, Item_1404a9fe0* a_item);
};

uint32_t Callback_1404a9fe0::FUN_1404a9fe0(void* a_key, Item_1404a9fe0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1404a9fe0
