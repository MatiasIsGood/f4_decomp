// src/f4staging/f4blk_1409e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409e3310
namespace f4m_1409e3310 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ViewCasterUpdateEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >* DAT_145a5f750;

struct EventSinkArray {
    EventSinkArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a5f750 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_1409e3310

// @f4 0x1409e33c0
namespace f4m_1409e33c0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ViewCasterUpdateEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>* DAT_145a5f758;

struct EventSinkArray {
    EventSinkArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ViewCasterUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ViewCasterUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a5f758 = static_cast<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_1409e33c0

// @f4 0x1409e3e80
namespace f4m_1409e3e80 {
template <class T>
struct BSTOptional_1409e3e80 {
    BSTOptional_1409e3e80() {}
    BSTOptional_1409e3e80(const BSTOptional_1409e3e80& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            value = a_other.value;
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

struct ViewCasterData_1409e3e80 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    struct __declspec(align(8)) Status {
        bool unk00;
        BSTOptional_1409e3e80<uint32_t> target;   // +0x04
    } status;                                       // +0x28
};

class ViewCasterUpdateEvent {
public:
    ViewCasterUpdateEvent() : hasValue(false) {}
    explicit ViewCasterUpdateEvent(const ViewCasterData_1409e3e80& a_data) : data(a_data), hasValue(true) {}

    ViewCasterData_1409e3e80 data;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>* DAT_145a5f758;
extern uint8_t DAT_145a5f7d0[];
extern uint8_t* DAT_1458cec18;

inline BSTEventSource<ViewCasterUpdateEvent>* GetEventSource_1409e3e80()
{
    if (!DAT_145a5f758) {
        DAT_145a5f758 = new (DAT_145a5f7d0) BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>(DAT_1458cec18 + 0x10);
    }
    return &DAT_145a5f758->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    ViewCasterData_1409e3e80 value;   // +0x08
    bool hasValue;                    // +0x40
    uint8_t pad41[7];
    BSSpinLock lock;                  // +0x48
};

// src: PC_PDB_2019 0x1409e3e80
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<ViewCasterUpdateEvent>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource_1409e3e80()->Notify(ViewCasterUpdateEvent(value));
    } else {
        GetEventSource_1409e3e80()->Notify(ViewCasterUpdateEvent());
    }
}
}   // namespace f4m_1409e3e80
