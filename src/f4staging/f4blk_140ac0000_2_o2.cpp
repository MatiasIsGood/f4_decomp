// src/f4staging/f4blk_140ac0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140ac2420
namespace f4m_140ac2420 {
extern "C" {
    void FUN_140ab3550(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint8_t flag;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint32_t unk_field_12;
    uint16_t unk_field_13;
    uint8_t unk_field_14;
};

TargetObject* FUN_140ac2420(TargetObject* self) {
    ((uint8_t*)self)[0x28] = 0;
    FUN_140ab3550(self);
    ((uint8_t*)self)[0x28] = 1;
    return self;
}
}   // namespace f4m_140ac2420

// @f4 0x140ac2470
namespace f4m_140ac2470 {
// vtable of BSTValueEventSink<AutoLoadDoorRolloverEvent> (src: RTTI)
extern const void* const DAT_142d19698[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ac2470 {
    const void* const* vtable;
    SinkVtableSlot140ac2470() : vtable(DAT_142d19698) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ac2470 {
    bool value;
    SinkFlag140ac2470() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ac2470 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ac2470() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<AutoLoadDoorRolloverEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_AutoLoadDoorRolloverEvent {
public: // members
    BSTValueEventSink_AutoLoadDoorRolloverEvent();

    SinkVtableSlot140ac2470 vtable;
    uint8_t value[16];
    SinkFlag140ac2470 hasValue;
    uint8_t pad19[7];
    SinkFlag140ac2470 pending;
    uint8_t pad21[7];
    SinkLock140ac2470 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_1458e3c58;
extern char* DAT_145a66368;
extern uint8_t DAT_1458e3cd0[];
extern uint8_t DAT_145a665e0[];
extern char* DAT_1458cec18;
char* FUN_140341c70(void* storage, void* heap);
char* FUN_140ac2e00(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140ad13e0(void* source, BSTValueEventSink_AutoLoadDoorRolloverEvent* sink);
void FUN_140acd770(void* source, BSTValueEventSink_AutoLoadDoorRolloverEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<AutoLoadDoorRolloverEvent> (registers with the value event source)
BSTValueEventSink_AutoLoadDoorRolloverEvent::BSTValueEventSink_AutoLoadDoorRolloverEvent()
{
    char* source = DAT_1458e3c58;
    if (!source) {
        source = FUN_140341c70(DAT_1458e3cd0, DAT_1458cec18 + 0x10);
        DAT_1458e3c58 = source;
    }
    FUN_140ad13e0(source + 0x10, this);
    BSTValueEventSink_AutoLoadDoorRolloverEvent* self = this;
    char* requests = DAT_145a66368;
    if (!requests) {
        requests = FUN_140ac2e00(DAT_145a665e0, DAT_1458cec18 + 0x10);
        DAT_145a66368 = requests;
    }
    FUN_140acd770(requests + 0x10, &self);
}
}   // namespace f4m_140ac2470

// @f4 0x140ac2520
namespace f4m_140ac2520 {
// Value event HUDReinitializedEvent.  src: RTTI
struct HUDReinitializedEvent {
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a66358;
extern GlobalEventSourceHolder* DAT_145a66360;
extern char DAT_145a66500[];
extern char DAT_145a66570[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140ac2d50(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140ac2f60(void* buffer, void* manager);
void FUN_140ad1590(void* source, BSTEventSink<HUDReinitializedEvent>* sink);
void FUN_140acda70(void* source, BSTValueRequestEvent<HUDReinitializedEvent>* event);

template <>
BSTValueEventSink<HUDReinitializedEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a66358;
    if (!holder) {
        holder = FUN_140ac2d50(DAT_145a66500, DAT_1458cec18 + 0x10);
        DAT_145a66358 = holder;
    }
    FUN_140ad1590(holder->source, this);

    BSTValueRequestEvent<HUDReinitializedEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a66360;
    if (!requestHolder) {
        requestHolder = FUN_140ac2f60(DAT_145a66570, DAT_1458cec18 + 0x10);
        DAT_145a66360 = requestHolder;
    }
    FUN_140acda70(requestHolder->source, &request);
}
}   // namespace f4m_140ac2520

// @f4 0x140ac25d0
namespace f4m_140ac25d0 {
struct PickRefStateChangedEvent;

template<class Event>
class BSTValueEventSink
{
    struct SpinLock
    {
        volatile uint32_t ownerThread;
        volatile uint32_t depth;

        SpinLock()
        {
            ownerThread = 0;
            depth = 0;
        }
    };

public:
    BSTValueEventSink() : state()
    {
    }

    virtual ~BSTValueEventSink();
    virtual void ProcessEvent(const Event& event);
    BSTValueEventSink* FUN_140ac25d0();

private:
    struct ValueState
    {
        bool subscribed;
        bool hasValue;
        bool valueChanged;
        SpinLock valueLock;

        ValueState() : hasValue(false), valueChanged(false) {}
    };
    ValueState state;
};

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct GlobalEventSource
{
    const void* dispatch;
    void* shutdownListener;
    EventSource channel;
};

typedef BSTValueEventSink<PickRefStateChangedEvent> PickStateSink;

extern GlobalEventSource* DAT_1458cec18;
extern GlobalEventSource* DAT_1458d42c0;
extern GlobalEventSource* DAT_145a66350;
extern GlobalEventSource DAT_1458d42d0;
extern GlobalEventSource DAT_145a66490;

GlobalEventSource* FUN_1401636d0(GlobalEventSource* storage, EventSource* shutdownEvents);
GlobalEventSource* FUN_140ac3010(GlobalEventSource* storage, EventSource* shutdownEvents);
void FUN_140ad1740(EventSource* source, PickStateSink* sink);
void FUN_140acdd70(EventSource* source, PickStateSink* const& sink);

template<>
PickStateSink* PickStateSink::FUN_140ac25d0()
{
    this->BSTValueEventSink::BSTValueEventSink();

    GlobalEventSource* stateEvents = DAT_1458d42c0;
    if (!stateEvents)
        DAT_1458d42c0 = stateEvents = FUN_1401636d0(&DAT_1458d42d0, &DAT_1458cec18->channel);
    FUN_140ad1740(&stateEvents->channel, this);

    GlobalEventSource* valueRequests = DAT_145a66350;
    PickStateSink* listener = this;
    if (!valueRequests)
        DAT_145a66350 = valueRequests = FUN_140ac3010(&DAT_145a66490, &DAT_1458cec18->channel);
    FUN_140acdd70(&valueRequests->channel, listener);
    return this;
}
}   // namespace f4m_140ac25d0

// @f4 0x140ac2680
namespace f4m_140ac2680 {
// Value event CompanionMenuEnabled.  src: RTTI
class CompanionMenuEnabled {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a60070;
extern GlobalEventSourceHolder* DAT_145a66378;
extern char DAT_145a60080[];
extern char DAT_145a666c0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a00870(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140ac30c0(void* buffer, void* manager);
void FUN_140ad2160(void* source, BSTEventSink<CompanionMenuEnabled>* sink);
void FUN_140ace070(void* source, BSTValueRequestEvent<CompanionMenuEnabled>* event);

template <>
BSTValueEventSink<CompanionMenuEnabled>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a60070;
    if (!holder) {
        holder = FUN_140a00870(DAT_145a60080, DAT_1458cec18 + 0x10);
        DAT_145a60070 = holder;
    }
    FUN_140ad2160(holder->source, this);

    BSTValueRequestEvent<CompanionMenuEnabled> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a66378;
    if (!requestHolder) {
        requestHolder = FUN_140ac30c0(DAT_145a666c0, DAT_1458cec18 + 0x10);
        DAT_145a66378 = requestHolder;
    }
    FUN_140ace070(requestHolder->source, &request);
}
}   // namespace f4m_140ac2680

// @f4 0x140ac2730
namespace f4m_140ac2730 {
// vtable of BSTValueEventSink<InventoryUpdateEvent> (src: RTTI)
extern const void* const DAT_142d19728[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ac2730 {
    const void* const* vtable;
    SinkVtableSlot140ac2730() : vtable(DAT_142d19728) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ac2730 {
    bool value;
    SinkFlag140ac2730() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ac2730 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ac2730() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<InventoryUpdateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_InventoryUpdateEvent {
public: // members
    BSTValueEventSink_InventoryUpdateEvent();

    SinkVtableSlot140ac2730 vtable;
    uint8_t value[4];
    SinkFlag140ac2730 hasValue;
    uint8_t pad0d[3];
    SinkFlag140ac2730 pending;
    uint8_t pad11[3];
    SinkLock140ac2730 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a66380;
extern char* DAT_145a66388;
extern uint8_t DAT_145a66730[];
extern uint8_t DAT_145a667a0[];
extern char* DAT_1458cec18;
char* FUN_140ac3380(void* storage, void* heap);
char* FUN_140ac3170(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140ad2310(void* source, BSTValueEventSink_InventoryUpdateEvent* sink);
void FUN_140ace370(void* source, BSTValueEventSink_InventoryUpdateEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<InventoryUpdateEvent> (registers with the value event source)
BSTValueEventSink_InventoryUpdateEvent::BSTValueEventSink_InventoryUpdateEvent()
{
    char* source = DAT_145a66380;
    if (!source) {
        source = FUN_140ac3380(DAT_145a66730, DAT_1458cec18 + 0x10);
        DAT_145a66380 = source;
    }
    FUN_140ad2310(source + 0x10, this);
    BSTValueEventSink_InventoryUpdateEvent* self = this;
    char* requests = DAT_145a66388;
    if (!requests) {
        requests = FUN_140ac3170(DAT_145a667a0, DAT_1458cec18 + 0x10);
        DAT_145a66388 = requests;
    }
    FUN_140ace370(requests + 0x10, &self);
}
}   // namespace f4m_140ac2730

// @f4 0x140ac27e0
namespace f4m_140ac27e0 {
// Value event PlayerCommandTypeEvent.  src: RTTI
class PlayerCommandTypeEvent {
public:
    int value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a66370;
extern GlobalEventSourceHolder* DAT_145a66348;
extern char DAT_145a66650[];
extern char DAT_145a66420[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140ac34e0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140ac3220(void* buffer, void* manager);
void FUN_140ad24c0(void* source, BSTEventSink<PlayerCommandTypeEvent>* sink);
void FUN_140ace670(void* source, BSTValueRequestEvent<PlayerCommandTypeEvent>* event);

template <>
BSTValueEventSink<PlayerCommandTypeEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a66370;
    if (!holder) {
        holder = FUN_140ac34e0(DAT_145a66650, DAT_1458cec18 + 0x10);
        DAT_145a66370 = holder;
    }
    FUN_140ad24c0(holder->source, this);

    BSTValueRequestEvent<PlayerCommandTypeEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a66348;
    if (!requestHolder) {
        requestHolder = FUN_140ac3220(DAT_145a66420, DAT_1458cec18 + 0x10);
        DAT_145a66348 = requestHolder;
    }
    FUN_140ace670(requestHolder->source, &request);
}
}   // namespace f4m_140ac27e0

// @f4 0x140ac2890
namespace f4m_140ac2890 {
// Value event QuickContainerStateRequiresUpdate.  src: RTTI
class QuickContainerStateRequiresUpdate {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65b10;
extern GlobalEventSourceHolder* DAT_145a66390;
extern char DAT_145a65bc0[];
extern char DAT_145a66810[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a9bd90(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140ac32d0(void* buffer, void* manager);
void FUN_140ad2670(void* source, BSTEventSink<QuickContainerStateRequiresUpdate>* sink);
void FUN_140ace970(void* source, BSTValueRequestEvent<QuickContainerStateRequiresUpdate>* event);

template <>
BSTValueEventSink<QuickContainerStateRequiresUpdate>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65b10;
    if (!holder) {
        holder = FUN_140a9bd90(DAT_145a65bc0, DAT_1458cec18 + 0x10);
        DAT_145a65b10 = holder;
    }
    FUN_140ad2670(holder->source, this);

    BSTValueRequestEvent<QuickContainerStateRequiresUpdate> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a66390;
    if (!requestHolder) {
        requestHolder = FUN_140ac32d0(DAT_145a66810, DAT_1458cec18 + 0x10);
        DAT_145a66390 = requestHolder;
    }
    FUN_140ace970(requestHolder->source, &request);
}
}   // namespace f4m_140ac2890

// @f4 0x140ac2940
namespace f4m_140ac2940 {
// Value event RolloverSuppressedEvent.  src: RTTI
class RolloverSuppressedEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65b38;
extern GlobalEventSourceHolder* DAT_145a65b18;
extern char DAT_145a65df0[];
extern char DAT_145a65c30[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a9be40(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a9bb80(void* buffer, void* manager);
void FUN_140ad2820(void* source, BSTEventSink<RolloverSuppressedEvent>* sink);
void FUN_140acec70(void* source, BSTValueRequestEvent<RolloverSuppressedEvent>* event);

template <>
BSTValueEventSink<RolloverSuppressedEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65b38;
    if (!holder) {
        holder = FUN_140a9be40(DAT_145a65df0, DAT_1458cec18 + 0x10);
        DAT_145a65b38 = holder;
    }
    FUN_140ad2820(holder->source, this);

    BSTValueRequestEvent<RolloverSuppressedEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65b18;
    if (!requestHolder) {
        requestHolder = FUN_140a9bb80(DAT_145a65c30, DAT_1458cec18 + 0x10);
        DAT_145a65b18 = requestHolder;
    }
    FUN_140acec70(requestHolder->source, &request);
}
}   // namespace f4m_140ac2940

// @f4 0x140ac29f0
namespace f4m_140ac29f0 {
extern "C" void* DAT_142d197b8[];
extern "C" uint8_t* DAT_145a66398;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a66880[];
extern "C" uint8_t* FUN_140ac2eb0(void* guard, uint8_t* arg);
extern "C" void FUN_140ad18f0(void* mgrPlus10, void* self);
extern "C" void FUN_140acada0(void* self);

struct LockFields_140ac29f0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140ac29f0() : owningThread(0), lockCount(0) {}
};

struct PadBase_140ac29f0 {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase_140ac29f0() { flag = 0; }
};

struct EventSink_140ac29f0 {
    void* vtbl;
    EventSink_140ac29f0() { vtbl = DAT_142d197b8; }
};

struct EventSource_140ac29f0 : EventSink_140ac29f0, PadBase_140ac29f0 {
    uint8_t pad_mid[0x2];
    LockFields_140ac29f0 lock;
    EventSource_140ac29f0();
};

// Constructs the 7_BSTValueEventSource_UHUDCommmandModeEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_140ac29f0::EventSource_140ac29f0()
{
    if (!DAT_145a66398) {
        DAT_145a66398 = FUN_140ac2eb0(DAT_145a66880, DAT_1458cec18 + 0x10);
    }
    FUN_140ad18f0(DAT_145a66398 + 0x10, this);
    FUN_140acada0(this);
}
}   // namespace f4m_140ac29f0

// @f4 0x140ac2a60
namespace f4m_140ac2a60 {
extern "C" void* DAT_142d19848[];
extern "C" uint8_t* DAT_145a60d48;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a60dc0[];
extern "C" uint8_t* FUN_140a25130(void* guard, uint8_t* arg);
extern "C" void FUN_140ad1aa0(void* mgrPlus10, void* self);
extern "C" void FUN_140acae70(void* self);

struct LockFields_140ac2a60 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140ac2a60() : owningThread(0), lockCount(0) {}
};

struct PadBase_140ac2a60 {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase_140ac2a60() { flag = 0; }
};

struct EventSink_140ac2a60 {
    void* vtbl;
    EventSink_140ac2a60() { vtbl = DAT_142d19848; }
};

struct EventSource_140ac2a60 : EventSink_140ac2a60, PadBase_140ac2a60 {
    uint8_t pad_mid[0x2];
    LockFields_140ac2a60 lock;
    EventSource_140ac2a60();
};

// Constructs the 7_BSTValueEventSource_UHUDRolloverIsCrime_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_140ac2a60::EventSource_140ac2a60()
{
    if (!DAT_145a60d48) {
        DAT_145a60d48 = FUN_140a25130(DAT_145a60dc0, DAT_1458cec18 + 0x10);
    }
    FUN_140ad1aa0(DAT_145a60d48 + 0x10, this);
    FUN_140acae70(this);
}
}   // namespace f4m_140ac2a60

// @f4 0x140ac2ad0
namespace f4m_140ac2ad0 {
extern "C" void* DAT_142d197e8[];
extern "C" uint8_t* DAT_145a660f8;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a66180[];
extern "C" uint8_t* FUN_140ab3230(void* guard, uint8_t* arg);
extern "C" void FUN_140ad1c50(void* mgrPlus10, void* self);
extern "C" void FUN_140acaf40(void* self);

struct LockFields_140ac2ad0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140ac2ad0() : owningThread(0), lockCount(0) {}
};

struct PadBase_140ac2ad0 {
    uint8_t pad00[0x28];
    uint8_t flag;
    PadBase_140ac2ad0() { flag = 0; }
};

struct EventSink_140ac2ad0 {
    void* vtbl;
    EventSink_140ac2ad0() { vtbl = DAT_142d197e8; }
};

struct EventSource_140ac2ad0 : EventSink_140ac2ad0, PadBase_140ac2ad0 {
    uint8_t pad_mid[0x7];
    LockFields_140ac2ad0 lock;
    EventSource_140ac2ad0();
};

// Constructs the 7_BSTValueEventSource_VHUDRolloverStateEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_140ac2ad0::EventSource_140ac2ad0()
{
    if (!DAT_145a660f8) {
        DAT_145a660f8 = FUN_140ab3230(DAT_145a66180, DAT_1458cec18 + 0x10);
    }
    FUN_140ad1c50(DAT_145a660f8 + 0x10, this);
    FUN_140acaf40(this);
}
}   // namespace f4m_140ac2ad0

// @f4 0x140ac2b40
namespace f4m_140ac2b40 {
class PlayerActivatePickRefEvent;

template <class Event>
class BSTValueRequestEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent();
};

template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* sink) throw();
};

class BSTGlobalEvent
{
public:
    template <class Event>
    class EventSource
    {
    public:
        EventSource(void* owner) throw();
        static void* operator new(size_t, void* p) throw() { return p; }

        char pad[0x10];
        BSTEventSource<Event> source;       // 0x10
    };
};

typedef BSTValueRequestEvent<PlayerActivatePickRefEvent> PickRefRequest_140ac2b40;

struct DataLock_140ac2b40 : BSSpinLock
{
    DataLock_140ac2b40() throw() { owningThread = 0; lockCount = 0; }
};

struct OptionalHandle_140ac2b40
{
    OptionalHandle_140ac2b40() throw() : hasValue(false) {}
    uint32_t handle;
    bool hasValue;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    BSTValueEventSource() throw();
    void BroadcastEvent() throw();

    OptionalHandle_140ac2b40 OptionalValue;     // 0x08
    DataLock_140ac2b40 DataLock;  // 0x10
};

typedef BSTGlobalEvent::EventSource<PickRefRequest_140ac2b40> PickRefSource_140ac2b40;

extern PickRefSource_140ac2b40* DAT_145a64340;
extern char DAT_145a647f0[];
extern char* DAT_1458cec18;

// src: PC_PDB_2019 0x140ac2b40
template <>
BSTValueEventSource<PlayerActivatePickRefEvent>::BSTValueEventSource() throw()
{
    PickRefSource_140ac2b40* reg = DAT_145a64340;
    if (!reg)
    {
        reg = new (DAT_145a647f0) PickRefSource_140ac2b40(DAT_1458cec18 + 0x10);
        DAT_145a64340 = reg;
    }
    reg->source.RegisterSink(this);
    BroadcastEvent();
}
}   // namespace f4m_140ac2b40
