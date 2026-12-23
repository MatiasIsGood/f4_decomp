// src/f4staging/f4blk_140a80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140a83050
namespace f4m_140a83050 {
// BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal* g_145a65618;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDM::KillSDM()
{
    if (g_145a65618) {
        g_145a65618->~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
        g_145a65618 = nullptr;
    }
}
}   // namespace f4m_140a83050

// @f4 0x140a83080
namespace f4m_140a83080 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal* g_145a65610;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDM::KillSDM()
{
    if (g_145a65610) {
        g_145a65610->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
        g_145a65610 = nullptr;
    }
}
}   // namespace f4m_140a83080

// @f4 0x140a830b0
namespace f4m_140a830b0 {
// BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal* g_145a65618;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>
struct BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDMBase::KillSDM()
{
    if (g_145a65618) {
        g_145a65618->~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
        g_145a65618 = nullptr;
    }
}
}   // namespace f4m_140a830b0

// @f4 0x140a830e0
namespace f4m_140a830e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal* g_145a65610;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDMBase::KillSDM()
{
    if (g_145a65610) {
        g_145a65610->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
        g_145a65610 = nullptr;
    }
}
}   // namespace f4m_140a830e0

// @f4 0x140a83110
namespace f4m_140a83110 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCurrentRadsPercentOfLethalPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCurrentRadsPercentOfLethal*));
}
}   // namespace f4m_140a83110

// @f4 0x140a83140
namespace f4m_140a83140 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*));
}
}   // namespace f4m_140a83140

// @f4 0x140a83170
namespace f4m_140a83170 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a83170Functor {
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
        Unknown140a83170Functor functor;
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

class UnknownEvent140a83170;
class Unknown140a83170;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a83170 {
public:
    virtual ~UnknownSink140a83170();
    virtual int ProcessEvent(const UnknownEvent140a83170* event, Unknown140a83170* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a83170 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a83170*> sinks;
    BSTArray<UnknownSink140a83170*> pendingRegisters;
    BSTArray<UnknownSink140a83170*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a83170(const UnknownEvent140a83170* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a83170::FUN_140a83170(const UnknownEvent140a83170* event)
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
}   // namespace f4m_140a83170

// @f4 0x140a83470
namespace f4m_140a83470 {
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

// src: RTTI (CurrentRadsPercentOfLethal): the event; its value is four bytes.
struct CurrentRadsPercentOfLethal {
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<CurrentRadsPercentOfLethal>, called from its ProcessEvent at 0x140a83510). Stores the value
// sent and marks it changed, under the sink's lock.
void FUN_140a83470(ValueEventSinkFields<CurrentRadsPercentOfLethal>* sink, const OptionalEventValue<CurrentRadsPercentOfLethal>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a83470

// @f4 0x140a83510
namespace f4m_140a83510 {
void FUN_140a83470();

int FUN_140a83510()
{
    FUN_140a83470();
    return 0;
}
}   // namespace f4m_140a83510

// @f4 0x140a83520
namespace f4m_140a83520 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a65618;
void FUN_14002fe80(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int FUN_140a83520(void* source, void*, void* target) {
    FUN_14002fe80(target, source);
    if (DAT_145a65618) {
        DAT_145a65618->Destroy(false);
        DAT_145a65618 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a83520

// @f4 0x140a83560
namespace f4m_140a83560 {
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
struct CurrentRadsPercentOfLethal;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal > >* g_145a65610;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a65610) {
        g_145a65610->~EventSource();
        g_145a65610 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a83560

// @f4 0x140a83670
namespace f4m_140a83670 {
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
void FUN_140a83670(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a83670

// @f4 0x140a83820
namespace f4m_140a83820 {
void FUN_140a83820(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a83820

// @f4 0x140a83880
namespace f4m_140a83880 {
void FUN_140a83880(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a83880

// @f4 0x140a838e0
namespace f4m_140a838e0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a83820(void* array, uint32_t index, uint32_t count);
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

    void FUN_140a838e0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a838e0(BSTEventSink* sink) {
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
            FUN_140a83820(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a838e0

// @f4 0x140a83b30
namespace f4m_140a83b30 {
uint64_t FUN_140a4fa40();
uint64_t FUN_140a22a70(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140a40d40(uint64_t);
uint64_t FUN_140a22ce0(uint64_t);

extern unsigned char DAT_142d180f8[];
extern unsigned char DAT_142d18148[];
extern float DAT_14376bec8;

uint64_t FUN_140a83b30(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_140a4fa40();
    FUN_140a22a70(arg1, arg2, arg3, callResult1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d180f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142d18148);
    FUN_140a40d40(arg1 + 0xf8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x120) = 0;
    FUN_140a22ce0(arg1);
    const float value8 = DAT_14376bec8;
    *reinterpret_cast<float*>(arg1 + 0xe8) = value8;
    return arg1;
}
}   // namespace f4m_140a83b30
