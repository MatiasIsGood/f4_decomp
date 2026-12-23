// src/f4staging/f4blk_140c30000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140c3e1d0
namespace f4m_140c3e1d0 {
// Under the lock of the object held at +0xF8, the item is handed to that object's list at +0x58.
struct Item;
struct ItemList;

void FUN_141b10930(BSSpinLock* a_lock);
void FUN_141b10bf0(BSSpinLock* a_lock);
void FUN_140c3dfe0(ItemList* a_list, Item** a_item);

struct ScopedLock
{
	BSSpinLock* m_lock;

	explicit ScopedLock(BSSpinLock* a_lock) : m_lock(a_lock) { FUN_141b10930(m_lock); }
	~ScopedLock()
	{
		if (m_lock)
			FUN_141b10bf0(m_lock);
	}
};

struct ItemList
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

struct Inner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	ItemList list;
	BSSpinLock lock;
};

struct Owner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	Inner* inner;

	void FUN_140c3e1d0(Item* a_item);
};

void Owner::FUN_140c3e1d0(Item* a_item)
{
	Inner* held = inner;
	if (held)
	{
		Item* item = a_item;
		ScopedLock guard(&held->lock);
		FUN_140c3dfe0(&held->list, &item);
	}
}
}   // namespace f4m_140c3e1d0

// @f4 0x140c3e6e0
namespace f4m_140c3e6e0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PerkPointIncreaseEvent;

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

extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>* DAT_145a69a68;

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
    class EventSource<PerkPointIncreaseEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PerkPointIncreaseEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a69a68 = static_cast<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140c3e6e0
