// src/f4staging/f4blk_1412a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1412ab8c0
namespace f4m_1412ab8c0 {
extern const char DAT_142d16ecc[];     // "Pipboy"
extern const char DAT_142d22ae0[];     // "QuickStats"
extern unsigned __int64 DAT_145a67390; // PipboyStr.pData
extern unsigned DAT_145a67398;         // PipboyStr init guard
extern unsigned __int64 DAT_145a68310; // QuickStatsStr.pData
extern unsigned DAT_145a68318;         // QuickStatsStr init guard

extern "C" {
    // src: PDB 1.10.155 BSFixedString::BSFixedString
    void FUN_141b41d40(unsigned __int64* str, const char* text);
    // Register a cleanup callback to run at process exit.
    int FUN_142936bcc(void (*cleanup)());
    // src: PDB 1.10.155 dynamic atexit destructors
    void FUN_142bcc7e0();
    void FUN_142bcf1b0();
    // src: PDB 1.10.155 UserEvents::QQuick* accessors
    unsigned __int64* FUN_140b97da0();
    unsigned __int64* FUN_140b97d40();
    unsigned __int64* FUN_140b97e00();
    unsigned __int64* FUN_140b97e60();
}

// src: PDB 1.10.155 PipboyHandler::IsValidPipboyOpenEvent
bool IsValidPipboyOpenEvent(void* thisPtr, const unsigned __int64* arEventName)
{
    int guard = DAT_145a67398;
    if ((guard & 1) == 0)
    {
        DAT_145a67398 = guard | 1;
        FUN_141b41d40(&DAT_145a67390, DAT_142d16ecc);
        FUN_142936bcc(FUN_142bcc7e0);
    }
    if (*arEventName != DAT_145a67390)
    {
        int guard2 = DAT_145a68318;
        if ((guard2 & 1) == 0)
        {
            DAT_145a68318 = guard2 | 1;
            FUN_141b41d40(&DAT_145a68310, DAT_142d22ae0);
            FUN_142936bcc(FUN_142bcf1b0);
        }
        if (*arEventName != DAT_145a68310)
        {
            if (*arEventName != *FUN_140b97da0())
            {
                if (*arEventName != *FUN_140b97d40())
                {
                    if (*arEventName != *FUN_140b97e00())
                    {
                        if (*arEventName != *FUN_140b97e60())
                            return false;
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1412ab8c0

// @f4 0x1412ab990
namespace f4m_1412ab990 {
// BSTGlobalEvent::EventSource<BGSAppPausedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBGSAppPausedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBGSAppPausedEvent();
};

extern BSTGlobalEvent_EventSourceBGSAppPausedEvent* g_145adc2e0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BGSAppPausedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBGSAppPausedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBGSAppPausedEventSDM::KillSDM()
{
    if (g_145adc2e0) {
        g_145adc2e0->~BSTGlobalEvent_EventSourceBGSAppPausedEvent();
        g_145adc2e0 = nullptr;
    }
}
}   // namespace f4m_1412ab990

// @f4 0x1412ab9c0
namespace f4m_1412ab9c0 {
// BSTGlobalEvent::EventSource<BGSAppPausedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBGSAppPausedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBGSAppPausedEvent();
};

extern BSTGlobalEvent_EventSourceBGSAppPausedEvent* g_145adc2e0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>
struct BSTGlobalEvent_EventSourceBGSAppPausedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBGSAppPausedEventSDMBase::KillSDM()
{
    if (g_145adc2e0) {
        g_145adc2e0->~BSTGlobalEvent_EventSourceBGSAppPausedEvent();
        g_145adc2e0 = nullptr;
    }
}
}   // namespace f4m_1412ab9c0

// @f4 0x1412ab9f0
namespace f4m_1412ab9f0 {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSAppPausedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSAppPausedEvent*));
}
}   // namespace f4m_1412ab9f0

// @f4 0x1412aba20
namespace f4m_1412aba20 {
struct BSInputEventUser;  // BSInputEventUser

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSInputEventUserPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSInputEventUser*));
}
}   // namespace f4m_1412aba20

// @f4 0x1412aba50
namespace f4m_1412aba50 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412aba50Functor {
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
        Unknown1412aba50Functor functor;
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

class UnknownEvent1412aba50;
class Unknown1412aba50;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1412aba50 {
public:
    virtual ~UnknownSink1412aba50();
    virtual int ProcessEvent(const UnknownEvent1412aba50* event, Unknown1412aba50* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1412aba50 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1412aba50*> sinks;
    BSTArray<UnknownSink1412aba50*> pendingRegisters;
    BSTArray<UnknownSink1412aba50*> pendingUnregisters;
    int8_t notifying;

    void FUN_1412aba50(const UnknownEvent1412aba50* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1412aba50::FUN_1412aba50(const UnknownEvent1412aba50* event)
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
}   // namespace f4m_1412aba50

// @f4 0x1412abd50
namespace f4m_1412abd50 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412abd50Functor {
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
        Unknown1412abd50Functor functor;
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

class UnknownEvent1412abd50;
class Unknown1412abd50;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1412abd50 {
public:
    virtual ~UnknownSink1412abd50();
    virtual int ProcessEvent(const UnknownEvent1412abd50* event, Unknown1412abd50* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1412abd50 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1412abd50*> sinks;
    BSTArray<UnknownSink1412abd50*> pendingRegisters;
    BSTArray<UnknownSink1412abd50*> pendingUnregisters;
    int8_t notifying;

    void FUN_1412abd50(const UnknownEvent1412abd50* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1412abd50::FUN_1412abd50(const UnknownEvent1412abd50* event)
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
}   // namespace f4m_1412abd50
