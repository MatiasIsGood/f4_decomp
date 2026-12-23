// src/f4staging/f4blk_140a80000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a8c2a0
namespace f4m_140a8c2a0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ControlsRemappedEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent> >* DAT_145a65878;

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
    class EventSource<BSTValueRequestEvent<ControlsRemappedEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65878 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent> >::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a8c2a0

// @f4 0x140a8c350
namespace f4m_140a8c350 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class QuickContainerStateEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent> >* DAT_145a65860;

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
    class EventSource<BSTValueRequestEvent<QuickContainerStateEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65860 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent> >::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a8c350

// @f4 0x140a8c400
namespace f4m_140a8c400 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ControlsRemappedEvent;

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

extern BSTGlobalEvent::EventSource<ControlsRemappedEvent>* DAT_145a65870;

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
    class EventSource<ControlsRemappedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ControlsRemappedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65870 = static_cast<BSTGlobalEvent::EventSource<ControlsRemappedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ControlsRemappedEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a8c400

// @f4 0x140a8c4b0
namespace f4m_140a8c4b0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class QuickContainerStateEvent;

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

extern BSTGlobalEvent::EventSource<QuickContainerStateEvent>* DAT_145a65868;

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
    class EventSource<QuickContainerStateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<QuickContainerStateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65868 = static_cast<BSTGlobalEvent::EventSource<QuickContainerStateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<QuickContainerStateEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a8c4b0

// @f4 0x140a8cca0
namespace f4m_140a8cca0 {
// src: RTTI (vtable symbols BSTValueEventSink<QuickContainerStateEvent> and
// BSTEventSink<QuickContainerStateEvent>)

class QuickContainerStateEvent;

template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ReceiveEvent(T* evn, void* source) = 0;
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
	virtual ~BSTValueEventSink();

	T m_value;
};

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Unk90
{
	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
	uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
	uint64_t unk80, unk88;
};

struct Unk8
{
	uint64_t unk00;
};

struct Unk18
{
	uint64_t unk00, unk08, unk10;
};

void FUN_140a8c770(void* object);
void FUN_141b427e0(void* object);
void FUN_140a8f580(void* source, void* sink);

class QuickContainerStateEvent
{
public:
	~QuickContainerStateEvent()
	{
		if (m_flag)
		{
			FUN_141b427e0(&m_c);
			((BSFixedString&)m_s).~BSFixedString();
			FUN_141b427e0(&m_b);
			FUN_140a8c770(&m_a);
			m_flag = false;
		}
	}

	Unk90 m_a;
	Unk8 m_b;
	Unk8 m_s;
	Unk18 m_c;
	bool m_flag;
};

struct GlobalEventSource
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
};

extern GlobalEventSource* DAT_145a65868;

template <class T>
BSTValueEventSink<T>::~BSTValueEventSink()
{
	if (DAT_145a65868)
		FUN_140a8f580(&DAT_145a65868->unk10, this);
}

template class BSTValueEventSink<QuickContainerStateEvent>;
}   // namespace f4m_140a8cca0
