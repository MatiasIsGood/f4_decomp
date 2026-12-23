// src/f4staging/f4blk_140a30000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a356b0
namespace f4m_140a356b0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class DisplayFatigueWarningEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >* DAT_145a61338;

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
    class EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a61338 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a356b0

// @f4 0x140a35760
namespace f4m_140a35760 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class DisplayFatigueWarningEvent;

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

extern BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>* DAT_145a61330;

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
    class EventSource<DisplayFatigueWarningEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<DisplayFatigueWarningEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a61330 = static_cast<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a35760

// @f4 0x140a35b50
namespace f4m_140a35b50 {
class ShowingWideSubtitleEvent {
public:
    bool showing;
};

class DisplayFatigueWarningEvent {
public:
    bool display;
};

enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};

// The global event source singleton: the event source proper sits after its own header.
template <class Event>
struct GlobalEventSource {
    void* unk00;
    void* unk08;
    BSTEventSource<Event> source;
};

extern GlobalEventSource<ShowingWideSubtitleEvent>* DAT_145a601c0;
extern GlobalEventSource<DisplayFatigueWarningEvent>* DAT_145a61330;

inline GlobalEventSource<ShowingWideSubtitleEvent>* GetGlobalEventSource(const ShowingWideSubtitleEvent*) { return DAT_145a601c0; }
inline GlobalEventSource<DisplayFatigueWarningEvent>* GetGlobalEventSource(const DisplayFatigueWarningEvent*) { return DAT_145a61330; }

template <class T>
class BSTOptional {
public:
    ~BSTOptional() {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    virtual ~BSTValueEventSink() {
        GlobalEventSource<Event>* global = GetGlobalEventSource(static_cast<const Event*>(0));
        if (global) {
            global->source.UnregisterSink(this);
        }
    }
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    BSTOptional<Event> optionalValue;  // 08
    bool unk0A;                         // 0A
    BSSpinLock lock;                    // 0C
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();

    uint8_t data[0xb0 - 8];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint8_t data[0xf8 - 8];
};

class HUDFatigueWarning : public HUDComponentBase {
public:
    virtual ~HUDFatigueWarning();

    BSGFxShaderFXTarget FatigueWarning_tf;                              // 0F8
    BSGFxShaderFXTarget FatigueHead_mc;                                 // 1A8
    BSTValueEventSink<DisplayFatigueWarningEvent> ShowFatigueWarning;   // 258
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;    // 270
};

// HUDFatigueWarning::~HUDFatigueWarning (src: PC_PDB_2019 0x140a35b50), written out member by member.
void FUN_140a35b50(HUDFatigueWarning* self)
{
    self->ShowingWideSubtitle.BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink();
    self->ShowFatigueWarning.BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink();
    self->FatigueHead_mc.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    self->FatigueWarning_tf.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    self->HUDComponentBase::~HUDComponentBase();
}
}   // namespace f4m_140a35b50
