// src/f4staging/f4blk_140a80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a8e020
namespace f4m_140a8e020 {
// src: reasoned name. The fields this function touches.
struct Record_140a8e020 {
    char unk0[0xa0];
    void* part;  // a0
};

int FUN_141b42a90(void* part);  // a count of the part

// src: reasoned name. Whether the part at +0xa0 reports anything.
bool FUN_140a8e020(Record_140a8e020* record)
{
    return FUN_141b42a90(&record->part) != 0;
}
}   // namespace f4m_140a8e020

// @f4 0x140a8e040
namespace f4m_140a8e040 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent* g_145a65878;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEventSDM::KillSDM()
{
    if (g_145a65878) {
        g_145a65878->~BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent();
        g_145a65878 = nullptr;
    }
}
}   // namespace f4m_140a8e040

// @f4 0x140a8e070
namespace f4m_140a8e070 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent* g_145a65860;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEventSDM::KillSDM()
{
    if (g_145a65860) {
        g_145a65860->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent();
        g_145a65860 = nullptr;
    }
}
}   // namespace f4m_140a8e070

// @f4 0x140a8e0a0
namespace f4m_140a8e0a0 {
// BSTGlobalEvent::EventSource<ControlsRemappedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceControlsRemappedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceControlsRemappedEvent();
};

extern BSTGlobalEvent_EventSourceControlsRemappedEvent* g_145a65870;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceControlsRemappedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceControlsRemappedEventSDM::KillSDM()
{
    if (g_145a65870) {
        g_145a65870->~BSTGlobalEvent_EventSourceControlsRemappedEvent();
        g_145a65870 = nullptr;
    }
}
}   // namespace f4m_140a8e0a0

// @f4 0x140a8e0d0
namespace f4m_140a8e0d0 {
// BSTGlobalEvent::EventSource<QuickContainerStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateEvent();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateEvent* g_145a65868;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceQuickContainerStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateEventSDM::KillSDM()
{
    if (g_145a65868) {
        g_145a65868->~BSTGlobalEvent_EventSourceQuickContainerStateEvent();
        g_145a65868 = nullptr;
    }
}
}   // namespace f4m_140a8e0d0

// @f4 0x140a8e100
namespace f4m_140a8e100 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent* g_145a65878;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEventSDMBase::KillSDM()
{
    if (g_145a65878) {
        g_145a65878->~BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent();
        g_145a65878 = nullptr;
    }
}
}   // namespace f4m_140a8e100

// @f4 0x140a8e130
namespace f4m_140a8e130 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent* g_145a65860;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEventSDMBase::KillSDM()
{
    if (g_145a65860) {
        g_145a65860->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent();
        g_145a65860 = nullptr;
    }
}
}   // namespace f4m_140a8e130

// @f4 0x140a8e160
namespace f4m_140a8e160 {
// BSTGlobalEvent::EventSource<ControlsRemappedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceControlsRemappedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceControlsRemappedEvent();
};

extern BSTGlobalEvent_EventSourceControlsRemappedEvent* g_145a65870;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>
struct BSTGlobalEvent_EventSourceControlsRemappedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceControlsRemappedEventSDMBase::KillSDM()
{
    if (g_145a65870) {
        g_145a65870->~BSTGlobalEvent_EventSourceControlsRemappedEvent();
        g_145a65870 = nullptr;
    }
}
}   // namespace f4m_140a8e160

// @f4 0x140a8e190
namespace f4m_140a8e190 {
// BSTGlobalEvent::EventSource<QuickContainerStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateEvent();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateEvent* g_145a65868;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>>>
struct BSTGlobalEvent_EventSourceQuickContainerStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateEventSDMBase::KillSDM()
{
    if (g_145a65868) {
        g_145a65868->~BSTGlobalEvent_EventSourceQuickContainerStateEvent();
        g_145a65868 = nullptr;
    }
}
}   // namespace f4m_140a8e190

// @f4 0x140a8e1c0
namespace f4m_140a8e1c0 {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventControlsRemappedEvent*));
}
}   // namespace f4m_140a8e1c0

// @f4 0x140a8e1f0
namespace f4m_140a8e1f0 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventQuickContainerStateEvent*));
}
}   // namespace f4m_140a8e1f0

// @f4 0x140a8e220
namespace f4m_140a8e220 {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkControlsRemappedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkControlsRemappedEvent*));
}
}   // namespace f4m_140a8e220

// @f4 0x140a8e250
namespace f4m_140a8e250 {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkQuickContainerStateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkQuickContainerStateEvent*));
}
}   // namespace f4m_140a8e250

// @f4 0x140a8e280
namespace f4m_140a8e280 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a8e280Functor {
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
        Unknown140a8e280Functor functor;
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

class UnknownEvent140a8e280;
class Unknown140a8e280;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a8e280 {
public:
    virtual ~UnknownSink140a8e280();
    virtual int ProcessEvent(const UnknownEvent140a8e280* event, Unknown140a8e280* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a8e280 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a8e280*> sinks;
    BSTArray<UnknownSink140a8e280*> pendingRegisters;
    BSTArray<UnknownSink140a8e280*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a8e280(const UnknownEvent140a8e280* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a8e280::FUN_140a8e280(const UnknownEvent140a8e280* event)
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
}   // namespace f4m_140a8e280

// @f4 0x140a8e580
namespace f4m_140a8e580 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a8e580Functor {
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
        Unknown140a8e580Functor functor;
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

class UnknownEvent140a8e580;
class Unknown140a8e580;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a8e580 {
public:
    virtual ~UnknownSink140a8e580();
    virtual int ProcessEvent(const UnknownEvent140a8e580* event, Unknown140a8e580* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a8e580 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a8e580*> sinks;
    BSTArray<UnknownSink140a8e580*> pendingRegisters;
    BSTArray<UnknownSink140a8e580*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a8e580(const UnknownEvent140a8e580* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a8e580::FUN_140a8e580(const UnknownEvent140a8e580* event)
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
}   // namespace f4m_140a8e580

// @f4 0x140a8e8a0
namespace f4m_140a8e8a0 {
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

// src: RTTI (ControlsRemappedEvent): the event; its value is one byte.
class ControlsRemappedEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ControlsRemappedEvent>, called from its ProcessEvent at 0x140a8e9c0). Stores the value
// sent and marks it changed, under the sink's lock.
void FUN_140a8e8a0(ValueEventSinkFields<ControlsRemappedEvent>* sink, const OptionalEventValue<ControlsRemappedEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a8e8a0

// @f4 0x140a8e9c0
namespace f4m_140a8e9c0 {
void FUN_140a8e8a0();

int FUN_140a8e9c0()
{
    FUN_140a8e8a0();
    return 0;
}
}   // namespace f4m_140a8e9c0

// @f4 0x140a8e9d0
namespace f4m_140a8e9d0 {
void FUN_140a8e940();

int FUN_140a8e9d0()
{
    FUN_140a8e940();
    return 0;
}
}   // namespace f4m_140a8e9d0

// @f4 0x140a8e9e0
namespace f4m_140a8e9e0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a65878;
void FUN_14002fe80(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int FUN_140a8e9e0(void* source, void*, void* target) {
    FUN_14002fe80(target, source);
    if (DAT_145a65878) {
        DAT_145a65878->Destroy(false);
        DAT_145a65878 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a8e9e0

// @f4 0x140a8ea20
namespace f4m_140a8ea20 {
// src: PDB 1.10.155
// Kill-event handler of a BSTGlobalEvent event source: it leaves the kill event
// source and destroys the singleton instance of the event source.
// The singleton's vftable slot 0 is its scalar deleting destructor.
class BSTGlobalEventEventSource
{
public:
	virtual ~BSTGlobalEventEventSource() {}
};

extern uint64_t DAT_145a65860;  // src: reasoned - the live event source instance

// BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink
void FUN_14002fe80(void* apEventSource, void* apSink);

// src: PDB 1.10.155 - BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent> >::ProcessEvent
int FUN_140a8ea20(void* apThis, const void* apEvent, void* apEventSource)
{
	FUN_14002fe80(apEventSource, apThis);
	if (DAT_145a65860 != 0)
	{
		reinterpret_cast<BSTGlobalEventEventSource*>(DAT_145a65860)->~BSTGlobalEventEventSource();
		DAT_145a65860 = 0;
	}
	return 0;
}
}   // namespace f4m_140a8ea20

// @f4 0x140a8ea60
namespace f4m_140a8ea60 {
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

class ControlsRemappedEvent;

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

extern BSTGlobalEvent::EventSource<ControlsRemappedEvent >* g_145a65870;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ControlsRemappedEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a65870) {
        g_145a65870->~EventSource();
        g_145a65870 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a8ea60

// @f4 0x140a8eaa0
namespace f4m_140a8eaa0 {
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

class QuickContainerStateEvent;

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

extern BSTGlobalEvent::EventSource<QuickContainerStateEvent >* g_145a65868;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<QuickContainerStateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a65868) {
        g_145a65868->~EventSource();
        g_145a65868 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a8eaa0

// @f4 0x140a8eae0
namespace f4m_140a8eae0 {
extern int DAT_145a65838;
extern unsigned char DAT_145a65830[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcaa20();

void* FUN_140a8eae0()
{
    if ((DAT_145a65838 & 1) == 0)
    {
        DAT_145a65838 = DAT_145a65838 | 1;
        FUN_141b41d40(DAT_145a65830, "Activate");
        FUN_142936bcc(FUN_142bcaa20);
    }
    return DAT_145a65830;
}
}   // namespace f4m_140a8eae0

// @f4 0x140a8ed60
namespace f4m_140a8ed60 {
extern int DAT_145a65848;
extern unsigned char DAT_145a65840[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcaa30();

void* FUN_140a8ed60()
{
    if ((DAT_145a65848 & 1) == 0)
    {
        DAT_145a65848 = DAT_145a65848 | 1;
        FUN_141b41d40(DAT_145a65840, "Jump");
        FUN_142936bcc(FUN_142bcaa30);
    }
    return DAT_145a65840;
}
}   // namespace f4m_140a8ed60

// @f4 0x140a8edc0
namespace f4m_140a8edc0 {
extern int DAT_145a65858;
extern unsigned char DAT_145a65850[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcaa40();

void* FUN_140a8edc0()
{
    if ((DAT_145a65858 & 1) == 0)
    {
        DAT_145a65858 = DAT_145a65858 | 1;
        FUN_141b41d40(DAT_145a65850, "ReadyWeapon");
        FUN_142936bcc(FUN_142bcaa40);
    }
    return DAT_145a65850;
}
}   // namespace f4m_140a8edc0

// @f4 0x140a8ee50
namespace f4m_140a8ee50 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void FUN_141b11a60(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x118-byte elements.
void FUN_140a8ee50(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    FUN_141b11a60(owner->store, first, second, third, fourth, fifth, 0x118);
}
}   // namespace f4m_140a8ee50

// @f4 0x140a8ee80
namespace f4m_140a8ee80 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void FUN_141b11a60(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x118-byte elements.
void FUN_140a8ee80(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    FUN_141b11a60(store, first, second, third, fourth, fifth, 0x118);
}
}   // namespace f4m_140a8ee80

// @f4 0x140a8eeb0
namespace f4m_140a8eeb0 {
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
void FUN_140a8eeb0(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a8eeb0
