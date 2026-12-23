#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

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

// BSTArray<BSTEventSink<Event>*>
template <class Event>
struct BSTEventSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// The sinks of one event type, and those waiting to be added or removed while it sends.  src: RTTI
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<MultiActivateUseRolloverEvent >::RegisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_140ab58a0(BSTEventSink<Event>* sink);

    BSSpinLock lock;
    BSTEventSinkArray<Event> sinks;
    BSTEventSinkArray<Event> pendingRegisters;
    BSTEventSinkArray<Event> pendingUnregisters;
    bool notifying;
};

// The singleton bases: empty classes (BSTSingletonSDMBase has two bases, so it takes 8 bytes).  src: RTTI
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Buffer>
struct BSTSDMTraits {
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Buffer>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> > : BSTSDMTraits<T, Buffer>, Buffer {
};

template <class T, template <class> class Buffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer<T> > > {
};

// Global events: one source for each event type, all torn down together.  src: RTTI
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer> {
public:
    struct KillSDMEvent;
    template <class Event>
    class EventSource;

    // The source of KillSDM events.  src: modding community (Buffout 4 PDB)
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {
    };

    template <class Event>
    static void RegisterSink(BSTEventSink<Event>* sink);

    virtual ~BSTGlobalEvent();

    KillSDMEventSource killSDMSource;
};

class MultiActivateUseRolloverEvent;

template <class Event>
class BSTGlobalEvent::EventSource : public BSTSingletonSDM<EventSource<Event>, ::BSTSingletonSDMOpStaticBuffer>,
                                    public BSTEventSink<KillSDMEvent>,
                                    public BSTEventSource<Event> {
};

// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent >::EventSource  // src: modding community (Buffout 4 PDB)
BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent >* FUN_140ab3440(void* storage,
                                                                    BSTGlobalEvent::KillSDMEventSource* killSDMSource);

extern BSTGlobalEvent* g_1458cec18;  // the singleton
extern BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent >* g_145a66100;  // the singleton of this event's source
extern uint64_t g_145a661f0[13];  // its static buffer

// src: modding community (Buffout 4 PDB)
template <>
void BSTGlobalEvent::RegisterSink<MultiActivateUseRolloverEvent >(BSTEventSink<MultiActivateUseRolloverEvent >* sink)
{
    if (!g_145a66100) {
        g_145a66100 = FUN_140ab3440(g_145a661f0, &g_1458cec18->killSDMSource);
    }
    g_145a66100->FUN_140ab58a0(sink);
}
