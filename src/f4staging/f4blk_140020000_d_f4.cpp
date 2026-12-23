// src/f4staging/f4blk_140020000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14002d460
namespace f4m_14002d460 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct AnimationDataCleanupEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton_14002d460 {
    EventSourceSingleton_14002d460();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* DAT_1458cec80;

struct EventSinkArray_14002d460 {
    EventSinkArray_14002d460() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock_14002d460 {
    EventSourceLock_14002d460() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock_14002d460 lock;
    EventSinkArray_14002d460 sinks;
    EventSinkArray_14002d460 pendingRegisters;
    EventSinkArray_14002d460 pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<AnimationDataCleanupEvent> : public EventSourceSingleton_14002d460, public BSTEventSink<KillSDMEvent>, public BSTEventSource<AnimationDataCleanupEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton_14002d460::EventSourceSingleton_14002d460() {
    DAT_1458cec80 = static_cast<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_14002d460
