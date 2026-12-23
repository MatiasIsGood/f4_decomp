// src/f4staging/f4blk_1409e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include <stdint.h>
#include <type_traits>

// @f4 0x1409e4060
namespace f4m_1409e4060 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
void FUN_1409e3e80(void* object);

struct StateHolder_1409e4060 {
    uint8_t unk000[0x38];
    uint8_t innerFlag;
    uint8_t unk039[0x07];
    uint8_t outerFlag;
    uint8_t unk041[0x07];
    BSSpinLock lock;
};

void FUN_1409e4060(StateHolder_1409e4060* holder)
{
    BSSpinLock* lock = &holder->lock;
    FUN_1400244d0(lock, 0);

    if (holder->outerFlag != 0)
    {
        if (holder->innerFlag != 0)
            holder->innerFlag = 0;
        holder->outerFlag = 0;
    }

    FUN_1409e3e80(holder);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1409e4060

// @f4 0x1409e4260
namespace f4m_1409e4260 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent* g_145a5f750;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSingleton::KillSDM()
{
    if (g_145a5f750) {
        g_145a5f750->~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
        g_145a5f750 = nullptr;
    }
}
}   // namespace f4m_1409e4260

// @f4 0x1409e4290
namespace f4m_1409e4290 {
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceViewCasterUpdateEvent* g_145a5f758;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceViewCasterUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceViewCasterUpdateEventSingleton::KillSDM()
{
    if (g_145a5f758) {
        g_145a5f758->~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
        g_145a5f758 = nullptr;
    }
}
}   // namespace f4m_1409e4290

// @f4 0x1409e42c0
namespace f4m_1409e42c0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent* g_145a5f750;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSDMBase::KillSDM()
{
    if (g_145a5f750) {
        g_145a5f750->~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
        g_145a5f750 = nullptr;
    }
}
}   // namespace f4m_1409e42c0

// @f4 0x1409e42f0
namespace f4m_1409e42f0 {
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceViewCasterUpdateEvent* g_145a5f758;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceViewCasterUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceViewCasterUpdateEventSDMBase::KillSDM()
{
    if (g_145a5f758) {
        g_145a5f758->~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
        g_145a5f758 = nullptr;
    }
}
}   // namespace f4m_1409e42f0

// @f4 0x1409e4320
namespace f4m_1409e4320 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1409e4320(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409e4320

// @f4 0x1409e4350
namespace f4m_1409e4350 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1409e4350(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409e4350

// @f4 0x1409e4380
namespace f4m_1409e4380 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409e4380Functor {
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
        Unknown1409e4380Functor functor;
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

class UnknownEvent1409e4380;
class Unknown1409e4380;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1409e4380 {
public:
    virtual ~UnknownSink1409e4380();
    virtual int ProcessEvent(const UnknownEvent1409e4380* event, Unknown1409e4380* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1409e4380 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1409e4380*> sinks;
    BSTArray<UnknownSink1409e4380*> pendingRegisters;
    BSTArray<UnknownSink1409e4380*> pendingUnregisters;
    int8_t notifying;

    void FUN_1409e4380(const UnknownEvent1409e4380* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1409e4380::FUN_1409e4380(const UnknownEvent1409e4380* event)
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
}   // namespace f4m_1409e4380

// @f4 0x1409e46e0
namespace f4m_1409e46e0 {
struct SpinLock
{
    long owner;
    volatile long count;
};

void FUN_1400244d0(SpinLock* lock, uint32_t spinLimit);

struct ScopedLock
{
    SpinLock* lock;

    void Enter(SpinLock* source)
    {
        lock = source;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long previous = lock->count;
            const long remaining = previous - 1;
            if (!remaining)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, previous);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct StoredRequest
{
    uint32_t sourceId;
    uint32_t targetId;
    uint32_t type;
    uint32_t flags;
    const void* source;
    const void* target;
    uint32_t priority;
    __declspec(align(8)) bool queued;
    uint32_t overridePriority;
    bool hasOverride;

    StoredRequest() {}

    explicit StoredRequest(const StoredRequest& request)
        : sourceId(request.sourceId), targetId(request.targetId),
          type(request.type), flags(request.flags), source(request.source),
          target(request.target), priority(request.priority), queued(request.queued),
          hasOverride(false)
    {
        if (request.hasOverride)
        {
            overridePriority = request.overridePriority;
            hasOverride = true;
        }
    }
};

struct RequestSnapshot
{
    StoredRequest request;
    bool active;

    RequestSnapshot() : active(false) {}

    explicit RequestSnapshot(const StoredRequest& source)
        : request(source), active(true) {}
};
struct RequestSink;
struct SinkDispatch
{
    void (*destroy)(RequestSink*);
    void (*receive)(RequestSink*, const RequestSnapshot*, uint32_t);
};
struct RequestSink
{
    const SinkDispatch* dispatch;
};

struct RequestState
{
    void* dispatch;
    StoredRequest request;
    bool active;
    __declspec(align(8)) SpinLock lock;

    uint32_t FUN_1409e46e0(RequestSink* const& output);
};

uint32_t RequestState::FUN_1409e46e0(RequestSink* const& output)
{
    ScopedLock guard;
    guard.Enter(&lock);
    RequestSink* sink = output;
    if (active)
    {
        RequestSnapshot snapshot(request);
        sink->dispatch->receive(sink, &snapshot, 0);
    }
    else
    {
        RequestSnapshot snapshot;
        sink->dispatch->receive(sink, &snapshot, 0);
    }
    guard.Leave();
    return 0;
}
}   // namespace f4m_1409e46e0

// @f4 0x1409e47c0
namespace f4m_1409e47c0 {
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
struct BSTValueRequestEvent;
struct ViewCasterUpdateEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >* g_145a5f750;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a5f750) {
        g_145a5f750->~EventSource();
        g_145a5f750 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1409e47c0

// @f4 0x1409e4800
namespace f4m_1409e4800 {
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

struct ViewCasterUpdateEvent;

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

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent >* g_145a5f758;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ViewCasterUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a5f758) {
        g_145a5f758->~EventSource();
        g_145a5f758 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1409e4800

// @f4 0x1409e4930
namespace f4m_1409e4930 {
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

// src: reasoned name. An object with a flag at +0x40 guarded by the lock at +0x48.
struct LockedFlagF40L48 {
    char unk00[0x40];
    bool flag;            // 40
    char pad[0x7];
    BSSpinLock lock;      // 48
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool FUN_1409e4930(LockedFlagF40L48* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_1409e4930

// @f4 0x1409e4ab0
namespace f4m_1409e4ab0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_1409e4ab0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_1409e4ab0

// @f4 0x1409e4c60
namespace f4m_1409e4c60 {
void FUN_1409e4c60(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1409e4c60

// @f4 0x1409e4cc0
namespace f4m_1409e4cc0 {
void FUN_1409e4cc0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1409e4cc0

// @f4 0x1409e4d20
namespace f4m_1409e4d20 {
struct OptInt1409e4d20 {
    int32_t value;   // 00
    bool engaged;    // 04
    OptInt1409e4d20(const OptInt1409e4d20& o) : engaged(false)
    {
        if (o.engaged) {
            new (&value) int32_t(o.value);
            engaged = true;
        }
    }
};

struct Data1409e4d20 {
    uint32_t a, b, c, d;  // 00
    uint64_t e;           // 10
    uint64_t f;           // 18
    uint32_t g;           // 20
    uint32_t pad24;
    uint8_t h;            // 28
    OptInt1409e4d20 opt;  // 2c
    Data1409e4d20(const Data1409e4d20& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), opt(o.opt) {}
};

struct Optional1409e4d20 {
    Data1409e4d20 data;   // 00
    bool engaged;         // 38
    void FUN_1409e4d20(const Data1409e4d20& value);
};

void FUN_1409e3a40(Optional1409e4d20* self, const Data1409e4d20& value);

void Optional1409e4d20::FUN_1409e4d20(const Data1409e4d20& value)
{
    if (engaged) {
        FUN_1409e3a40(this, value);
        return;
    }
    new (&data) Data1409e4d20(value);
    engaged = true;
}
}   // namespace f4m_1409e4d20

// @f4 0x1409e4d80
namespace f4m_1409e4d80 {
void FUN_1409e4d80(char* self, const float* val) {
    float* dst = (float*)self;
    if (self[0xC]) {
        dst[0] = val[0];
        dst[1] = val[1];
        dst[2] = val[2];
    } else {
        dst[0] = val[0];
        dst[1] = val[1];
        dst[2] = val[2];
        self[0xC] = 1;
    }
}
}   // namespace f4m_1409e4d80

// @f4 0x1409e4da0
namespace f4m_1409e4da0 {
uint32_t FUN_1409e4da0(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    if (value1 != 0) {
        return value2;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x4) = 1;
    return value2;
}
}   // namespace f4m_1409e4da0

// @f4 0x1409e4db0
namespace f4m_1409e4db0 {
struct TargetStruct
{
    uint32_t unk00;
    uint8_t unk04;
};

extern "C" void FUN_1409e4db0(TargetStruct* self, uint32_t* src)
{
    uint32_t val = *src;
    self->unk00 = val;
    if (self->unk04 == 0)
    {
        self->unk04 = 1;
    }
}
}   // namespace f4m_1409e4db0

// @f4 0x1409e4dc0
namespace f4m_1409e4dc0 {
enum ACTOR_LIFE_STATE
{
	ACTOR_LIFE_STATE_ALIVE = 0
};

template <class T>
class BSTOptional
{
public:
	T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
	const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

	int HasEqualValue(const T& arValue) const
	{
		if (!hasValue)
			return 0;
		return Value().IsEqual(arValue);
	}

	void CopyFrom(const BSTOptional& arOther)
	{
		hasValue = false;
		if (arOther.hasValue)
		{
			T* pValue = &Value();
			*pValue = arOther.Value();
			hasValue = true;
		}
	}

	bool SetValueIfDifferent(const T& arValue);

	typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
	bool hasValue;
};

struct ViewCasterData
{
	uint32_t unk00;
	uint32_t unk04;
	uint32_t unk08;
	uint32_t unk0C;
	uint64_t unk10;
	uint64_t unk18;
	uint32_t unk20;
};

struct ViewCasterUpdateData
{
	ViewCasterUpdateData& operator=(const ViewCasterUpdateData& arOther);

	int IsEqual(const ViewCasterUpdateData& arOther) const
	{
		if (PlayerShouldActivate != arOther.PlayerShouldActivate)
			return 0;
		if (eActorLifeState.hasValue != arOther.eActorLifeState.hasValue)
			return 0;
		if (eActorLifeState.hasValue && eActorLifeState.Value() != arOther.eActorLifeState.Value())
			return 0;
		if (CurrentVCData.unk00 != arOther.CurrentVCData.unk00 || CurrentVCData.unk04 != arOther.CurrentVCData.unk04 ||
			CurrentVCData.unk08 != arOther.CurrentVCData.unk08 || CurrentVCData.unk0C != arOther.CurrentVCData.unk0C ||
			CurrentVCData.unk10 != arOther.CurrentVCData.unk10 || CurrentVCData.unk18 != arOther.CurrentVCData.unk18 ||
			CurrentVCData.unk20 != arOther.CurrentVCData.unk20)
			return 0;
		return 1;
	}

	void CopyFrom(const ViewCasterUpdateData& arOther)
	{
		CurrentVCData.unk00 = arOther.CurrentVCData.unk00;
		CurrentVCData.unk04 = arOther.CurrentVCData.unk04;
		CurrentVCData.unk08 = arOther.CurrentVCData.unk08;
		CurrentVCData.unk0C = arOther.CurrentVCData.unk0C;
		CurrentVCData.unk10 = arOther.CurrentVCData.unk10;
		CurrentVCData.unk18 = arOther.CurrentVCData.unk18;
		CurrentVCData.unk20 = arOther.CurrentVCData.unk20;
		PlayerShouldActivate = arOther.PlayerShouldActivate;
		eActorLifeState.CopyFrom(arOther.eActorLifeState);
	}

	ViewCasterData CurrentVCData;
	bool PlayerShouldActivate;
	BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
};

// src: PC_PDB_2019 0x1409e4dc0
template <>
bool BSTOptional<ViewCasterUpdateData>::SetValueIfDifferent(const ViewCasterUpdateData& arValue)
{
	uint8_t bSame = HasEqualValue(arValue);
	bool bDifferent = bSame == 0;
	if (bDifferent)
	{
		if (hasValue)
		{
			Value() = arValue;
		}
		else
		{
			Value().CopyFrom(arValue);
			hasValue = true;
		}
	}
	return bDifferent;
}
}   // namespace f4m_1409e4dc0

// @f4 0x1409e4eb0
namespace f4m_1409e4eb0 {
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

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x48.
struct LockedValueOwner48 {
    void* vtable;          // 00
    char value[0x40];      // 08
    BSSpinLock lock;       // 48
};

bool FUN_1409e4dc0(void* value, const void* newValue) throw();  // stores the value; whether it changed
void FUN_1409e3e80(LockedValueOwner48* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool FUN_1409e4eb0(LockedValueOwner48* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = FUN_1409e4dc0(owner->value, newValue);
    if (changed) {
        FUN_1409e3e80(owner);
    }
    return changed;
}
}   // namespace f4m_1409e4eb0

// @f4 0x1409e4f40
namespace f4m_1409e4f40 {
extern "C" {
// src: reasoned
void FUN_1400244d0(BSSpinLock* lock, const char* name);
// src: reasoned
void FUN_1409e4c60(void* array, uint32_t index, uint32_t count);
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

// src: modding community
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

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_1409e4f40(BSTEventSink* sink);
};

void BSTEventSource::FUN_1409e4f40(BSTEventSink* sink) {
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
            FUN_1409e4c60(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1409e4f40
