// src/f4staging/f4blk_140a40000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a4a660
namespace f4m_140a4a660 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDInventoryChangeMessageEvent;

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

extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>* DAT_145a620d0;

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
    class EventSource<HUDInventoryChangeMessageEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDInventoryChangeMessageEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a620d0 = static_cast<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a4a660

// @f4 0x140a4a710
namespace f4m_140a4a710 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ShowHUDMessageEvent;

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

extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent>* DAT_145a620d8;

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
    class EventSource<ShowHUDMessageEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowHUDMessageEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a620d8 = static_cast<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a4a710

// @f4 0x140a4ab30
namespace f4m_140a4ab30 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a4ab30 {
    BSFixedString first;
    BSFixedString second;
    uint64_t payload[1];
};

struct QueuePage_140a4ab30 {
    QueueElem_140a4ab30 items[8];
    QueuePage_140a4ab30* next;
};

struct PagedQueue_140a4ab30 {
    QueuePage_140a4ab30* headPage;
    QueuePage_140a4ab30** tailNextPtr;
    QueuePage_140a4ab30* tailPage;
    QueuePage_140a4ab30* freePages;
    QueueElem_140a4ab30* writePtr;
    QueueElem_140a4ab30* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140a4ab30* queue, QueuePage_140a4ab30* page);

inline void PagedQueue_140a4ab30::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a4ab30* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy dual-BSFixedString paged queue entries and release all pages)
void DestroyPagedQueue_140a4ab30(PagedQueue_140a4ab30* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a4ab30();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140a4ab30* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140a4ab30

// @f4 0x140a4ae70
namespace f4m_140a4ae70 {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

// The value a HUD message source holds: two strings and a third field (layout from this destructor).
class HUDMessageDisplayDataEvent
{
public:
	BSFixedString m_text;
	BSFixedString m_title;
	void* m_unk10;
};

template <class T>
class BSTValueRequestEvent
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};

// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	~BSTOptional() { Reset(); }

	void Reset()
	{
		if (m_hasValue)
		{
			reinterpret_cast<T*>(m_storage)->~T();
			m_hasValue = false;
		}
	}

	__declspec(align(8)) char m_storage[sizeof(T)];
	bool m_hasValue;
};

// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* DAT_145a61b98;

void FUN_140a4dc90(void* a_sinks, void* a_sink);
void FUN_140a4bc30(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock at +0x28).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VHUDMessageDisplayDataEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through FUN_140a4bc30, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<HUDMessageDisplayDataEvent>::~BSTValueEventSource()
{
	if (DAT_145a61b98)
		FUN_140a4dc90(&DAT_145a61b98->m_sinks, this);
	FUN_140a4bc30(this);
}
}   // namespace f4m_140a4ae70
