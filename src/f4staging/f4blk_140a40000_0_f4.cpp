// src/f4staging/f4blk_140a40000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a40710
namespace f4m_140a40710 {
// Engine string handle.  src: RTTI (symbol map)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// Two strings and three flag bytes.
struct Entry140a40710 {
    BSFixedString name;
    BSFixedString path;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
};

// Optional value: the entry and a presence flag at +0x18.
struct OptionalEntry140a40710 {
    Entry140a40710 value;
    bool hasValue;

    OptionalEntry140a40710* FUN_140a40710(const OptionalEntry140a40710& other);
};

OptionalEntry140a40710* OptionalEntry140a40710::FUN_140a40710(const OptionalEntry140a40710& other)
{
    hasValue = false;
    if (other.hasValue) {
        ::new (static_cast<void*>(&value)) Entry140a40710(other.value);
        hasValue = true;
    }
    return this;
}
}   // namespace f4m_140a40710

// @f4 0x140a40f10
namespace f4m_140a40f10 {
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

class HasHUDMessagesEvent;

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >* DAT_145a61b70;
extern uint8_t DAT_145a61c30[];
extern uint8_t* DAT_1458cec18;

template <class E>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    BSTValueEventSource();
    virtual int ProcessEvent(const BSTValueRequestEvent<E>& a_event, void* a_source);
    void BroadcastEvent();

    BSTOptional<bool> OptionalValue;   // +0x08
    BSSpinLock DataLock;                // +0xc
};

// src: PC_PDB_2019 0x140a40f10
// Starts with no value, registers itself for value requests with the global event source, then broadcasts.
template <>
BSTValueEventSource<HasHUDMessagesEvent>::BSTValueEventSource()
{
    DataLock.owningThread = 0;
    DataLock.lockCount = 0;
    DataLock;   // the game reads the new lock back once (its count is volatile)
    if (!DAT_145a61b70) {
        DAT_145a61b70 = new (DAT_145a61c30) BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >(DAT_1458cec18 + 0x10);
    }
    DAT_145a61b70->source.RegisterSink(this);
    BroadcastEvent();
}
}   // namespace f4m_140a40f10

// @f4 0x140a40fb0
namespace f4m_140a40fb0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ClearHUDMessagesEvent;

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

extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* DAT_145a61b68;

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
    class EventSource<ClearHUDMessagesEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ClearHUDMessagesEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a61b68 = static_cast<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a40fb0
