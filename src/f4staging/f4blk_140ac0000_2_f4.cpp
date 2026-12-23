// src/f4staging/f4blk_140ac0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140ac2bb0
namespace f4m_140ac2bb0 {
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

template <class E>
class BSTValueRequestEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& a_event, void* a_source) = 0;
};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* a_sink);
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

class PlayerCrosshairModeEvent;

enum CrosshairMode {};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >* DAT_145a60588;
extern uint8_t DAT_145a60840[];
extern uint8_t* DAT_1458cec18;

template <class E>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    BSTValueEventSource();
    virtual int ProcessEvent(const BSTValueRequestEvent<E>& a_event, void* a_source);
    void BroadcastEvent();

    BSTOptional<CrosshairMode> OptionalValue;   // +0x08
    BSSpinLock DataLock;                // +0x10
};

// src: PC_PDB_2019 0x140ac2bb0
// Starts with no value, registers itself for value requests with the global event source, then broadcasts.
template <>
BSTValueEventSource<PlayerCrosshairModeEvent>::BSTValueEventSource()
{
    DataLock.owningThread = 0;
    DataLock.lockCount = 0;
    DataLock;   // the game reads the new lock back once (its count is volatile)
    if (!DAT_145a60588) {
        DAT_145a60588 = new (DAT_145a60840) BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >(DAT_1458cec18 + 0x10);
    }
    DAT_145a60588->source.RegisterSink(this);
    BroadcastEvent();
}
}   // namespace f4m_140ac2bb0

// @f4 0x140ac2ca0
namespace f4m_140ac2ca0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDCommmandModeEvent;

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

extern BSTGlobalEvent::EventSource<HUDCommmandModeEvent>* DAT_145a663a0;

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
    class EventSource<HUDCommmandModeEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDCommmandModeEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a663a0 = static_cast<BSTGlobalEvent::EventSource<HUDCommmandModeEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDCommmandModeEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140ac2ca0

// @f4 0x140ac2d50
namespace f4m_140ac2d50 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDReinitializedEvent;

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

extern BSTGlobalEvent::EventSource<HUDReinitializedEvent>* DAT_145a66358;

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
    class EventSource<HUDReinitializedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDReinitializedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66358 = static_cast<BSTGlobalEvent::EventSource<HUDReinitializedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDReinitializedEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140ac2d50

// @f4 0x140ac2e00
namespace f4m_140ac2e00 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct AutoLoadDoorRolloverEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >* DAT_145a66368;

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
    class EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66368 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140ac2e00

// @f4 0x140ac2eb0
namespace f4m_140ac2eb0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDCommmandModeEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent> >* DAT_145a66398;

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
    class EventSource<BSTValueRequestEvent<HUDCommmandModeEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDCommmandModeEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66398 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent> >::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140ac2eb0

// @f4 0x140ac2f60
namespace f4m_140ac2f60 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDReinitializedEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent> >* DAT_145a66360;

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
    class EventSource<BSTValueRequestEvent<HUDReinitializedEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDReinitializedEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66360 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent> >::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140ac2f60
