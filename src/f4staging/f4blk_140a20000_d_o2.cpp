// src/f4staging/f4blk_140a20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a2d020
namespace f4m_140a2d020 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a2d020(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a2d020

// @f4 0x140a2d080
namespace f4m_140a2d080 {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent*));
}
}   // namespace f4m_140a2d080

// @f4 0x140a2d0c0
namespace f4m_140a2d0c0 {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDEnemyHealthDisplayEvent*));
}
}   // namespace f4m_140a2d0c0

// @f4 0x140a2d100
namespace f4m_140a2d100 {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2d100

// @f4 0x140a2d130
namespace f4m_140a2d130 {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2d130

// @f4 0x140a2d160
namespace f4m_140a2d160 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a2d160(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a2d160

// @f4 0x140a2d270
namespace f4m_140a2d270 {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* handle;                    // 0x00
};

// A copyable record with a fixed string and a few tags.  src: reasoned name
struct Record {
    BSFixedString name;              // 0x00
    uint32_t a;                      // 0x08
    uint32_t b;                      // 0x0C
    uint8_t c;                       // 0x10
    uint8_t d;                       // 0x11
    uint8_t e;                       // 0x12
    uint8_t pad13[5];                // 0x13
    volatile uint8_t flag;           // 0x18
};

// Copies the record into the given storage and marks it ready.
// src: reasoned name
void FUN_140a2d270(Record* dest, const Record* src)
{
    if (dest) {
        new (&dest->name) BSFixedString(src->name);
        dest->a = src->a;
        dest->b = src->b;
        dest->c = src->c;
        dest->d = src->d;
        dest->e = src->e;
    }

    dest->flag = 1;
}
}   // namespace f4m_140a2d270

// @f4 0x140a2d310
namespace f4m_140a2d310 {
struct CachedName
{
    const char* name;
    const void* owner;
    uint64_t state;
    bool valid;

    void FUN_140a2d310();
};

void FUN_141b41e60(const char** name);

void CachedName::FUN_140a2d310()
{
    FUN_141b41e60(&name);
    valid = false;
}
}   // namespace f4m_140a2d310

// @f4 0x140a2d330
namespace f4m_140a2d330 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent* g_145a60fe8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSingleton::KillSDM()
{
    if (g_145a60fe8) {
        g_145a60fe8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
        g_145a60fe8 = nullptr;
    }
}
}   // namespace f4m_140a2d330

// @f4 0x140a2d360
namespace f4m_140a2d360 {
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent* g_145a60fe0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSingleton::KillSDM()
{
    if (g_145a60fe0) {
        g_145a60fe0->~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
        g_145a60fe0 = nullptr;
    }
}
}   // namespace f4m_140a2d360

// @f4 0x140a2d390
namespace f4m_140a2d390 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent* g_145a60fe8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSDMBase::KillSDM()
{
    if (g_145a60fe8) {
        g_145a60fe8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
        g_145a60fe8 = nullptr;
    }
}
}   // namespace f4m_140a2d390

// @f4 0x140a2d3c0
namespace f4m_140a2d3c0 {
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent* g_145a60fe0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSDMBase::KillSDM()
{
    if (g_145a60fe0) {
        g_145a60fe0->~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
        g_145a60fe0 = nullptr;
    }
}
}   // namespace f4m_140a2d3c0

// @f4 0x140a2d3f0
namespace f4m_140a2d3f0 {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent*));
}
}   // namespace f4m_140a2d3f0

// @f4 0x140a2d420
namespace f4m_140a2d420 {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDEnemyHealthDisplayEvent*));
}
}   // namespace f4m_140a2d420

// @f4 0x140a2d450
namespace f4m_140a2d450 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a2d450Functor {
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
        Unknown140a2d450Functor functor;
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

class UnknownEvent140a2d450;
class Unknown140a2d450;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a2d450 {
public:
    virtual ~UnknownSink140a2d450();
    virtual int ProcessEvent(const UnknownEvent140a2d450* event, Unknown140a2d450* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a2d450 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a2d450*> sinks;
    BSTArray<UnknownSink140a2d450*> pendingRegisters;
    BSTArray<UnknownSink140a2d450*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a2d450(const UnknownEvent140a2d450* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a2d450::FUN_140a2d450(const UnknownEvent140a2d450* event)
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
}   // namespace f4m_140a2d450

// @f4 0x140a2d770
namespace f4m_140a2d770 {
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

void FUN_140a2dc30(OptionalStringValue18* value, const OptionalStringValue18* other) throw();  // assigns a held value
void FUN_141b41e60(void* string) throw();  // BSFixedString's destructor (releases the handle)

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void FUN_140a2d770(StringValueSinkFields* sink, const OptionalStringValue18* event)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalStringValue18* held = &sink->value;
    if (event != held) {
        if (event->present) {
            FUN_140a2dc30(held, event);
        } else if (held->present) {
            FUN_141b41e60(held->value);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace f4m_140a2d770

// @f4 0x140a2d800
namespace f4m_140a2d800 {
void FUN_140a2d770();

int FUN_140a2d800()
{
    FUN_140a2d770();
    return 0;
}
}   // namespace f4m_140a2d800

// @f4 0x140a2d810
namespace f4m_140a2d810 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a60fe8;
void FUN_14002fe80(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int FUN_140a2d810(void* source, void*, void* target) {
    FUN_14002fe80(target, source);
    if (DAT_145a60fe8) {
        DAT_145a60fe8->Destroy(false);
        DAT_145a60fe8 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a2d810

// @f4 0x140a2d850
namespace f4m_140a2d850 {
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

class HUDEnemyHealthDisplayEvent;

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

extern BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent >* g_145a60fe0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a60fe0) {
        g_145a60fe0->~EventSource();
        g_145a60fe0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a2d850

// @f4 0x140a2d9c0
namespace f4m_140a2d9c0 {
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
void FUN_140a2d9c0(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a2d9c0

// @f4 0x140a2db70
namespace f4m_140a2db70 {
void FUN_140a2db70(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a2db70

// @f4 0x140a2dbd0
namespace f4m_140a2dbd0 {
void FUN_140a2dbd0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a2dbd0

// @f4 0x140a2dc30
namespace f4m_140a2dc30 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledFixedString {
    void* handle;  // 00
};

void FUN_141b41d70(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's copy constructor
void FUN_141b41ed0(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's assignment

// src: reasoned name. The value kept by the optional, as its members are copied.
struct SetValue_s0_48_4c_110_111_112 {
    PooledFixedString field00;  // 00
    uint32_t field08;  // 08
    uint32_t field0C;  // 0C
    uint8_t field10;  // 10
    uint8_t field11;  // 11
    uint8_t field12;  // 12
    char unk13[0x5];
};

// Constructs the value in place from the other one, member by member.
inline void ConstructCopy(SetValue_s0_48_4c_110_111_112* self, const SetValue_s0_48_4c_110_111_112* other)
{
    FUN_141b41d70(&self->field00, &other->field00);
    self->field08 = other->field08;
    self->field0C = other->field0C;
    self->field10 = other->field10;
    self->field11 = other->field11;
    self->field12 = other->field12;
}

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_SetValue_s0_48_4c_110_111_112 {
    SetValue_s0_48_4c_110_111_112 value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional template, written out). Assigns the value member by member when
// one is held; otherwise constructs it member by member and marks it held.
void FUN_140a2dc30(Optional_SetValue_s0_48_4c_110_111_112* optional, const SetValue_s0_48_4c_110_111_112* value)
{
    if (optional->present) {
        FUN_141b41ed0(&optional->value.field00, &value->field00);
        optional->value.field08 = value->field08;
        optional->value.field0C = value->field0C;
        optional->value.field10 = value->field10;
        optional->value.field11 = value->field11;
        optional->value.field12 = value->field12;
    } else {
        ConstructCopy(&optional->value, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a2dc30

// @f4 0x140a2dcb0
namespace f4m_140a2dcb0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a2dbd0(void* array, uint32_t index, uint32_t count);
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

    void FUN_140a2dcb0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a2dcb0(BSTEventSink* sink) {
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
            FUN_140a2dbd0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a2dcb0

// @f4 0x140a2df00
namespace f4m_140a2df00 {
extern "C" void FUN_141b41d40(void* self, const char* str);

struct Cls_140a2df00 {
    void* field00;
    void* field08;
    uint8_t field10;
    uint8_t field11;
    uint8_t field12;
};

extern "C" Cls_140a2df00* FUN_140a2df00(Cls_140a2df00* self, const char* a, const char* b, uint8_t c, uint8_t d, uint8_t e)
{
    FUN_141b41d40(self, a);
    FUN_141b41d40(&self->field08, b);
    self->field11 = d;
    self->field10 = c;
    self->field12 = e;
    return self;
}
}   // namespace f4m_140a2df00

// @f4 0x140a2df60
namespace f4m_140a2df60 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void FUN_141b41d70(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
extern uint32_t DAT_143761c10;  // the current tick count, in milliseconds

// src: reasoned name. A named timer: its name, two times in seconds and a started flag.
struct NamedTimer {
    PooledStringHandle name;  // 00
    float start;              // 08
    float last;               // 0C
    bool started;             // 10
};

// src: reasoned name. Names the timer and starts it at the current time.
NamedTimer* FUN_140a2df60(NamedTimer* timer, const char* name)
{
    FUN_141b41d70(&timer->name, name);
    float now = (float)(uint64_t)DAT_143761c10 * 0.001f;
    timer->started = true;
    timer->start = now;
    timer->last = now;
    return timer;
}
}   // namespace f4m_140a2df60

// @f4 0x140a2dfb0
namespace f4m_140a2dfb0 {
// src: reasoned name. A name with a pair of equal floats and a flag.
struct NamedScale {
    void* name;     // 00
    float first;    // 08
    float second;   // 0C
    bool present;   // 10
};

extern float DAT_142c4b194;  // the scale per unit

void FUN_141b41d70(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name, scales the count into both floats and marks
// the value present; returns the object.
NamedScale* FUN_140a2dfb0(NamedScale* object, const void* source, uint32_t count)
{
    FUN_141b41d70(&object->name, source);
    object->present = true;
    float scaled = static_cast<float>(count) * DAT_142c4b194;
    object->first = scaled;
    object->second = scaled;
    return object;
}
}   // namespace f4m_140a2dfb0
