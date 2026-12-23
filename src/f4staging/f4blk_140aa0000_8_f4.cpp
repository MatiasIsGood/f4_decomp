// src/f4staging/f4blk_140aa0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140aa8350
namespace f4m_140aa8350 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadsDisplayMagnitude;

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

extern BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>* DAT_145a65ed8;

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
    class EventSource<CurrentRadsDisplayMagnitude> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CurrentRadsDisplayMagnitude> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65ed8 = static_cast<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140aa8350

// @f4 0x140aa8400
namespace f4m_140aa8400 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadsDisplayMagnitude;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >* DAT_145a65ed0;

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
    class EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65ed0 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140aa8400
