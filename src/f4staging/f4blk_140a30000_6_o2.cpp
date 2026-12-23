// src/f4staging/f4blk_140a30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <new>

// @f4 0x140a36000
namespace f4m_140a36000 {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a36000

// @f4 0x140a36030
namespace f4m_140a36030 {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDisplayFatigueWarningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a36030

// @f4 0x140a36060
namespace f4m_140a36060 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_140a36060<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_140a36060 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_140a36060::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    FUN_1400244d0(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a36060

// @f4 0x140a36140
namespace f4m_140a36140 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent* g_145a61338;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSingleton::KillSDM()
{
    if (g_145a61338) {
        g_145a61338->~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
        g_145a61338 = nullptr;
    }
}
}   // namespace f4m_140a36140

// @f4 0x140a36170
namespace f4m_140a36170 {
// BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent* g_145a61330;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSingleton::KillSDM()
{
    if (g_145a61330) {
        g_145a61330->~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
        g_145a61330 = nullptr;
    }
}
}   // namespace f4m_140a36170

// @f4 0x140a361a0
namespace f4m_140a361a0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent* g_145a61338;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSDMBase::KillSDM()
{
    if (g_145a61338) {
        g_145a61338->~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
        g_145a61338 = nullptr;
    }
}
}   // namespace f4m_140a361a0

// @f4 0x140a361d0
namespace f4m_140a361d0 {
// BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent* g_145a61330;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>
struct BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSDMBase::KillSDM()
{
    if (g_145a61330) {
        g_145a61330->~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
        g_145a61330 = nullptr;
    }
}
}   // namespace f4m_140a361d0

// @f4 0x140a36200
namespace f4m_140a36200 {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent*));
}
}   // namespace f4m_140a36200

// @f4 0x140a36230
namespace f4m_140a36230 {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDisplayFatigueWarningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDisplayFatigueWarningEvent*));
}
}   // namespace f4m_140a36230

// @f4 0x140a36260
namespace f4m_140a36260 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a36260Functor {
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
        Unknown140a36260Functor functor;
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

class UnknownEvent140a36260;
class Unknown140a36260;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a36260 {
public:
    virtual ~UnknownSink140a36260();
    virtual int ProcessEvent(const UnknownEvent140a36260* event, Unknown140a36260* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a36260 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a36260*> sinks;
    BSTArray<UnknownSink140a36260*> pendingRegisters;
    BSTArray<UnknownSink140a36260*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a36260(const UnknownEvent140a36260* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a36260::FUN_140a36260(const UnknownEvent140a36260* event)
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
}   // namespace f4m_140a36260

// @f4 0x140a36560
namespace f4m_140a36560 {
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

// src: RTTI (DisplayFatigueWarningEvent): the event; its value is one byte.
class DisplayFatigueWarningEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<DisplayFatigueWarningEvent>, called from its ProcessEvent at 0x140a36600). Stores the value
// sent and marks it changed, under the sink's lock.
void FUN_140a36560(ValueEventSinkFields<DisplayFatigueWarningEvent>* sink, const OptionalEventValue<DisplayFatigueWarningEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a36560

// @f4 0x140a36600
namespace f4m_140a36600 {
void FUN_140a36560();

int FUN_140a36600()
{
    FUN_140a36560();
    return 0;
}
}   // namespace f4m_140a36600

// @f4 0x140a36610
namespace f4m_140a36610 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a61338;
void FUN_14002fe80(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int FUN_140a36610(void* source, void*, void* target) {
    FUN_14002fe80(target, source);
    if (DAT_145a61338) {
        DAT_145a61338->Destroy(false);
        DAT_145a61338 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a36610

// @f4 0x140a36650
namespace f4m_140a36650 {
struct GlobalEvents
{
    virtual ~GlobalEvents();
};

struct EventSource;
struct FatigueWarningEvent;

extern GlobalEvents* DAT_145a61330;

void FUN_14002fe80(EventSource* source, GlobalEvents* sink);

uint32_t FUN_140a36650(GlobalEvents* sink, const FatigueWarningEvent*, EventSource* source)
{
    FUN_14002fe80(source, sink);
    if (DAT_145a61330)
    {
        DAT_145a61330->~GlobalEvents();
        DAT_145a61330 = 0;
    }
    return 0;
}
}   // namespace f4m_140a36650

// @f4 0x140a36750
namespace f4m_140a36750 {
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
void FUN_140a36750(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a36750

// @f4 0x140a36900
namespace f4m_140a36900 {
void FUN_140a36900(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a36900

// @f4 0x140a36960
namespace f4m_140a36960 {
void FUN_140a36960(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a36960

// @f4 0x140a369c0
namespace f4m_140a369c0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a36960(void* array, uint32_t index, uint32_t count);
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

    void FUN_140a369c0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a369c0(BSTEventSink* sink) {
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
            FUN_140a36960(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a369c0

// @f4 0x140a36c20
namespace f4m_140a36c20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a36c20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a36c20

// @f4 0x140a36c70
namespace f4m_140a36c70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a36c70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a36c70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a36c70* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140a36c70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a36c70(void* context, Entry140a36c70** item)
{
    EntryManager140a36c70* manager = DAT_1458cd0a0;
    Entry140a36c70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a36c70

// @f4 0x140a36cc0
namespace f4m_140a36cc0 {
struct Object;

struct Memberf8_Object
{
	char data[0x10];
};

struct Member108_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	Memberf8_Object kf8;
	Member108_Object k108;
	unsigned char u110;
};

extern unsigned char DAT_1437825b0;
extern void* DAT_142d15cd8[];
extern void* DAT_142d15d28[];
unsigned __int64 FUN_140a4f8a0();
void FUN_140a22a70(Object*, unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_140a22d40(Object*, unsigned int);

Object* FUN_140a36cc0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_140a4f8a0();
	unsigned __int64 v0 = r0;
	FUN_140a22a70(apThis, auiArg1, auiArg2, v0);
	apThis->pVtable = DAT_142d15cd8;
	apThis->pVtable50 = DAT_142d15d28;
	FUN_141b10fd0(&apThis->kf8);
	FUN_141b10d00(&apThis->k108);
	apThis->u110 = (unsigned char)DAT_1437825b0;
	FUN_140a22d40(apThis, DAT_1437825b0);
	return apThis;
}
}   // namespace f4m_140a36cc0

// @f4 0x140a36d50
namespace f4m_140a36d50 {
extern "C" uint8_t DAT_1437825b0;
extern "C" void FUN_140a22d40(void* self, uint8_t value);
extern "C" void FUN_140a36e10(void* self);
extern "C" void FUN_140a22b10(void* self);

struct Cls_140a36d50 {
    void** vtable;
    uint8_t unk08[0x108];
    uint8_t f110;
};

extern "C" void FUN_140a36d50(Cls_140a36d50* self)
{
    uint8_t value = DAT_1437825b0;
    if (self->f110 != value) {
        self->f110 = value;
        FUN_140a22d40(self, DAT_1437825b0);
    }
    void** vt = self->vtable;
    typedef bool (*Fn38)(void*);
    if (reinterpret_cast<Fn38>(vt[7])(self)) {
        FUN_140a36e10(self);
    }
    FUN_140a22b10(self);
}
}   // namespace f4m_140a36d50

// @f4 0x140a36db0
namespace f4m_140a36db0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a5b50(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->FUN_1420a5b50(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The HUD colors.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum HUDColorTypes {
    HUDColorTypes_0,
    HUDColorTypes_1,
    HUDColorTypes_2,
    HUDColorTypes_3,
    HUDColorTypes_4,
    HUDColorTypes_5
};

// A HUD movie clip whose color follows the HUD color setting.  src: RTTI
class BSGFxShaderFXTarget {
public:
    // BSGFxShaderFXTarget::SetToHUDColor  // src: modding community (Buffout 4 PDB)
    void FUN_1420f1d40(bool useAltColor);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  // src: modding community (Buffout 4 PDB)
    void FUN_1420f1d90(HUDColorTypes color, float strength);

    uint8_t pad000[0xf0];
    bool useAltColor;  // src: reasoned (+0xf0)
    uint8_t pad0f1[0xbf];  // src: reasoned (the size is 0xb0 in the meters)
};

// A BSTArray of HUD clips.  src: modding community (Buffout 4 PDB, name); layout src: shared header
struct FXTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BSGFxShaderFXTarget** begin() { return empty() ? 0 : static_cast<BSGFxShaderFXTarget**>(data); }
    BSGFxShaderFXTarget** end() { return empty() ? 0 : static_cast<BSGFxShaderFXTarget**>(data) + size; }
};

// The quest markers floating over the world.  src: RTTI
class HUDFloatingQuestMarkers {
public:
    // HUDFloatingQuestMarkers::SetColor  // src: modding community (Buffout 4 PDB)
    void SetColor();

    uint8_t pad000[0xf8];  // src: reasoned (the markers start at +0xf8)
    FXTargetArray markers;
};

// Gives every marker the HUD color.
void HUDFloatingQuestMarkers::SetColor()
{
    for (BSGFxShaderFXTarget* marker : markers) {
        marker->FUN_1420f1d40(marker->useAltColor);
    }
}
}   // namespace f4m_140a36db0
