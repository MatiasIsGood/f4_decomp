// src/f4staging/f4blk_140a20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a20020
namespace f4m_140a20020 {
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingLongSubtitleEvent* g_145a60a38;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingLongSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingLongSubtitleEventSingleton::KillSDM()
{
    if (g_145a60a38) {
        g_145a60a38->~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
        g_145a60a38 = nullptr;
    }
}
}   // namespace f4m_140a20020

// @f4 0x140a20050
namespace f4m_140a20050 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent* g_145a60a40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSDMBase::KillSDM()
{
    if (g_145a60a40) {
        g_145a60a40->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
        g_145a60a40 = nullptr;
    }
}
}   // namespace f4m_140a20050

// @f4 0x140a20080
namespace f4m_140a20080 {
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingLongSubtitleEvent* g_145a60a38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>
struct BSTGlobalEvent_EventSourceShowingLongSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingLongSubtitleEventSDMBase::KillSDM()
{
    if (g_145a60a38) {
        g_145a60a38->~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
        g_145a60a38 = nullptr;
    }
}
}   // namespace f4m_140a20080

// @f4 0x140a200b0
namespace f4m_140a200b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a200b0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a200b0

// @f4 0x140a200e0
namespace f4m_140a200e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a200e0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a200e0

// @f4 0x140a20110
namespace f4m_140a20110 {
// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name (BSTArray<T>::MoveItems for 8-byte items, one instance of the template). Moves count items
// within the array's block.
void FUN_140a20110(ScrapArrayParts* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->base.MoveItems(array->allocator.data, destIndex, srcIndex, count, 8);
}
}   // namespace f4m_140a20110

// @f4 0x140a20140
namespace f4m_140a20140 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a20140Functor {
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
        Unknown140a20140Functor functor;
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

class UnknownEvent140a20140;
class Unknown140a20140;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a20140 {
public:
    virtual ~UnknownSink140a20140();
    virtual int ProcessEvent(const UnknownEvent140a20140* event, Unknown140a20140* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a20140 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a20140*> sinks;
    BSTArray<UnknownSink140a20140*> pendingRegisters;
    BSTArray<UnknownSink140a20140*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a20140(const UnknownEvent140a20140* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a20140::FUN_140a20140(const UnknownEvent140a20140* event)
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
}   // namespace f4m_140a20140

// @f4 0x140a20440
namespace f4m_140a20440 {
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

// src: RTTI (ShowingLongSubtitleEvent): the event; its value is one byte.
class ShowingLongSubtitleEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingLongSubtitleEvent>, called from its ProcessEvent at 0x140a20520). Stores the value
// sent and marks it changed, under the sink's lock.
void FUN_140a20440(ValueEventSinkFields<ShowingLongSubtitleEvent>* sink, const OptionalEventValue<ShowingLongSubtitleEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a20440

// @f4 0x140a20520
namespace f4m_140a20520 {
void FUN_140a20440();

int FUN_140a20520()
{
    FUN_140a20440();
    return 0;
}
}   // namespace f4m_140a20520

// @f4 0x140a20530
namespace f4m_140a20530 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a60a40;
void FUN_14002fe80(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int FUN_140a20530(void* source, void*, void* target) {
    FUN_14002fe80(target, source);
    if (DAT_145a60a40) {
        DAT_145a60a40->Destroy(false);
        DAT_145a60a40 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a20530

// @f4 0x140a20570
namespace f4m_140a20570 {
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

class ShowingLongSubtitleEvent;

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

extern BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent >* g_145a60a38;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a60a38) {
        g_145a60a38->~EventSource();
        g_145a60a38 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a20570

// @f4 0x140a206b0
namespace f4m_140a206b0 {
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
void FUN_140a206b0(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a206b0

// @f4 0x140a20860
namespace f4m_140a20860 {
// A dynamic array of pointers: the heap block followed by the element count.
struct PointerArray_140a20860 : BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

// An object whose array of pointers starts after one word.
struct ArrayOwner_140a20860
{
    void* unk00;
    PointerArray_140a20860 array;
};

// Removes count elements starting at first, shifting the rest down.
void FUN_140a20860(ArrayOwner_140a20860* owner, uint32_t first, uint32_t count)
{
    PointerArray_140a20860* array = &owner->array;
    if (count == array->base.size)
    {
        if (array->data != 0)
            array->base.size = 0;
    }
    else
    {
        array->base.MoveItems(array->data, first, first + count,
                              array->base.size - first - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_140a20860

// @f4 0x140a208d0
namespace f4m_140a208d0 {
class HUDCompassMarker;

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140a208d0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<HUDCompassMarker*> BSTArray<HUDCompassMarker*, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<HUDCompassMarker*>);
}   // namespace f4m_140a208d0

// @f4 0x140a20970
namespace f4m_140a20970 {
void FUN_140a20970(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a20970

// @f4 0x140a209d0
namespace f4m_140a209d0 {
void FUN_140a209d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a209d0

// @f4 0x140a20a30
namespace f4m_140a20a30 {
class ScrapHeap;
class HUDCompassMarker;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<HUDCompassMarker*, BSScrapArrayAllocator> MarkerArray;
typedef BSTArrayIterator<HUDCompassMarker*> MarkerIterator;

template<>
// src: PC_PDB_2019 0x140a20a30
MarkerIterator MarkerArray::RemoveFast(MarkerIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(HUDCompassMarker*));
    --size;
    return MarkerIterator(*this, index);
}
}   // namespace f4m_140a20a30

// @f4 0x140a20ac0
namespace f4m_140a20ac0 {
struct FUN_140a20ac0_Array {
    void* unknown0;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140a20ac0(uint32_t index, uint32_t count);
};

// Removes a range of eight-byte items by moving the trailing items down over it.
void FUN_140a20ac0_Array::FUN_140a20ac0(uint32_t index, uint32_t count)
{
    uint32_t moved = count;
    uint32_t size = base.size;
    uint32_t tail = size - index - count;
    if (tail < count) {
        moved = tail;
    }
    base.MoveItems(allocator.data, index, size - moved, moved, 8);
    base.size -= count;
}
}   // namespace f4m_140a20ac0

// @f4 0x140a20b20
namespace f4m_140a20b20 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_140a20b20 {
    uint8_t items[0xa80];
    Page_140a20b20* next;
};

struct ChunkQueue_140a20b20 {
    uint64_t unk00;
    Page_140a20b20* head;
    Page_140a20b20** tailNext;
    Page_140a20b20* tail;
    Page_140a20b20* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140a20b20(ChunkQueue_140a20b20* queue, bool freePages) {
    Page_140a20b20* cur = queue->head;
    Page_140a20b20* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_140a20b20

// @f4 0x140a20bb0
namespace f4m_140a20bb0 {
struct Pool_140a20bb0;

extern "C" void* FUN_141b138a0(Pool_140a20bb0* pool, unsigned int size);

struct Block_140a20bb0
{
    unsigned char data[0xa80];
    Block_140a20bb0* next;
};

struct Pool_140a20bb0
{
    unsigned char pad_0[0x10];
    Block_140a20bb0** tail;
    Block_140a20bb0* current;
    Block_140a20bb0* recycled;
    unsigned char* cursor;
    Block_140a20bb0* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_140a20bb0(Pool_140a20bb0* pool)
{
    Block_140a20bb0* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0xa80)
    {
        Block_140a20bb0* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_140a20bb0*)FUN_141b138a0(pool, 0xa88);
        }
        if (fresh != 0)
        {
            Block_140a20bb0** link = &fresh->next;
            *link = 0;
            Block_140a20bb0** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x38;
    return result;
}
}   // namespace f4m_140a20bb0

// @f4 0x140a20c40
namespace f4m_140a20c40 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a209d0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a20c40(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a20c40(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a209d0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a20c40

// @f4 0x140a20ec0
namespace f4m_140a20ec0 {
struct Page
{
    uint8_t unknown000[0xa80];
    void* next;
};

struct BufferRange
{
    BufferRange(void* first, void* second) : first(first), second(second) {}

    void* first;
    void* second;
};

struct File
{
    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    void* position;
    void* end;
};

BufferRange* FUN_140a20ec0(File* file, BufferRange* range)
{
    void* end = file->end;
    void* position = file->position;

    *range = end == position
        ? BufferRange(
            file->page
                ? (position >= (void*)&file->page->next
                    ? (file->page->next ? file->page->next : position)
                    : position)
                : position,
            0)
        : BufferRange(file->owner ? end : 0, file->owner);

    return range;
}
}   // namespace f4m_140a20ec0

// @f4 0x140a20f30
namespace f4m_140a20f30 {
// src: reasoned name. A block of a chunked queue: 0xa80 bytes of items, then the link to the next block.
struct QueueBlockA80 {
    char items[0xa80];    // 000
    QueueBlockA80* next;  // a80
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePositionA80 {
    QueuePositionA80(char* item, QueueBlockA80* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlockA80* block;  // 08
};

// src: reasoned name. A chunked queue of 0xa80-byte blocks.
struct ChunkedQueueA80 {
    void* unk00;           // 00
    QueueBlockA80* first;  // 08
    void* unk10;           // 10
    QueueBlockA80* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueA80Reader_140a20f30 : public ChunkedQueueA80 {
public:
    QueuePositionA80 FUN_140a20f30();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePositionA80 ChunkedQueueA80Reader_140a20f30::FUN_140a20f30()
{
    return writePosition == readPosition ? QueuePositionA80(ReadStart(), 0)
                                         : QueuePositionA80(first ? writePosition : 0, first);
}
}   // namespace f4m_140a20f30
