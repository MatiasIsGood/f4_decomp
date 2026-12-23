// src/f4staging/f4blk_140a50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140a566f0
namespace f4m_140a566f0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void FUN_141b41d70(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's copy constructor


// src: reasoned name. The value kept by the optional, as its members are copied.
struct CopiedValue_s0_48_4c_110_111_112 {
    PooledStringHandle field00;  // 00
    uint32_t field08;  // 08
    uint32_t field0C;  // 0C
    uint8_t field10;  // 10
    uint8_t field11;  // 11
    uint8_t field12;  // 12
    char unk13[0x5];
};

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_CopiedValue_s0_48_4c_110_111_112 {
    CopiedValue_s0_48_4c_110_111_112 value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in member by
// member and marks the optional held; returns it.
Optional_CopiedValue_s0_48_4c_110_111_112* FUN_140a566f0(Optional_CopiedValue_s0_48_4c_110_111_112* optional, const CopiedValue_s0_48_4c_110_111_112* value)
{
    optional->present = false;
    FUN_141b41d70(&optional->value.field00, &value->field00);
    optional->value.field08 = value->field08;
    optional->value.field0C = value->field0C;
    optional->value.field10 = value->field10;
    optional->value.field11 = value->field11;
    optional->value.field12 = value->field12;
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a566f0

// @f4 0x140a56750
namespace f4m_140a56750 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
    uint8_t flag;
};

void FUN_141b42770(NiObject* object);
void FUN_141b41d70(NiObject* object1, NiObject* object2);

NiObject* FUN_140a56750(NiObject* object1, NiObject* object2)
{
    object1->flag = 0;
    FUN_141b42770(object1);
    FUN_141b41d70(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    object1->flag = 1;
    return object1;
}
}   // namespace f4m_140a56750

// @f4 0x140a567d0
namespace f4m_140a567d0 {
// vtable of BSTValueEventSink<FaderMenuDisplayState> (src: RTTI)
extern const void* const DAT_142d172a8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a567d0 {
    const void* const* vtable;
    SinkVtableSlot140a567d0() : vtable(DAT_142d172a8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a567d0 {
    bool value;
    SinkFlag140a567d0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a567d0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a567d0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<FaderMenuDisplayState>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_FaderMenuDisplayState {
public: // members
    BSTValueEventSink_FaderMenuDisplayState();

    SinkVtableSlot140a567d0 vtable;
    uint8_t value[16];
    SinkFlag140a567d0 hasValue;
    uint8_t pad19[3];
    SinkFlag140a567d0 pending;
    uint8_t pad1d[3];
    SinkLock140a567d0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64368;
extern char* DAT_145a64358;
extern uint8_t DAT_145a64a20[];
extern uint8_t DAT_145a64940[];
extern char* DAT_1458cec18;
char* FUN_140a57590(void* storage, void* heap);
char* FUN_140a570c0(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a61520(void* source, BSTValueEventSink_FaderMenuDisplayState* sink);
void FUN_140a5da60(void* source, BSTValueEventSink_FaderMenuDisplayState** sink);

// src: RTTI: constructor of BSTValueEventSink<FaderMenuDisplayState> (registers with the value event source)
BSTValueEventSink_FaderMenuDisplayState::BSTValueEventSink_FaderMenuDisplayState()
{
    char* source = DAT_145a64368;
    if (!source) {
        source = FUN_140a57590(DAT_145a64a20, DAT_1458cec18 + 0x10);
        DAT_145a64368 = source;
    }
    FUN_140a61520(source + 0x10, this);
    BSTValueEventSink_FaderMenuDisplayState* self = this;
    char* requests = DAT_145a64358;
    if (!requests) {
        requests = FUN_140a570c0(DAT_145a64940, DAT_1458cec18 + 0x10);
        DAT_145a64358 = requests;
    }
    FUN_140a5da60(requests + 0x10, &self);
}
}   // namespace f4m_140a567d0

// @f4 0x140a56880
namespace f4m_140a56880 {
// Value event PlayerActivatePickRefEvent.  src: RTTI
class PlayerActivatePickRefEvent {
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

extern GlobalEventSourceHolder* DAT_145a64338;
extern GlobalEventSourceHolder* DAT_145a64340;
extern char DAT_145a64780[];
extern char DAT_145a647f0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a57640(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a57170(void* buffer, void* manager);
void FUN_140a616d0(void* source, BSTEventSink<PlayerActivatePickRefEvent>* sink);
void FUN_140a5dd60(void* source, BSTValueRequestEvent<PlayerActivatePickRefEvent>* event);

template <>
BSTValueEventSink<PlayerActivatePickRefEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a64338;
    if (!holder) {
        holder = FUN_140a57640(DAT_145a64780, DAT_1458cec18 + 0x10);
        DAT_145a64338 = holder;
    }
    FUN_140a616d0(holder->source, this);

    BSTValueRequestEvent<PlayerActivatePickRefEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a64340;
    if (!requestHolder) {
        requestHolder = FUN_140a57170(DAT_145a647f0, DAT_1458cec18 + 0x10);
        DAT_145a64340 = requestHolder;
    }
    FUN_140a5dd60(requestHolder->source, &request);
}
}   // namespace f4m_140a56880

// @f4 0x140a56930
namespace f4m_140a56930 {
// Value event PlayerAutoAimActorEvent.  src: RTTI
class PlayerAutoAimActorEvent {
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

extern GlobalEventSourceHolder* DAT_145a64330;
extern GlobalEventSourceHolder* DAT_145a64318;
extern char DAT_145a64710[];
extern char DAT_145a645c0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a576f0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a57220(void* buffer, void* manager);
void FUN_140a61880(void* source, BSTEventSink<PlayerAutoAimActorEvent>* sink);
void FUN_140a5e060(void* source, BSTValueRequestEvent<PlayerAutoAimActorEvent>* event);

template <>
BSTValueEventSink<PlayerAutoAimActorEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a64330;
    if (!holder) {
        holder = FUN_140a576f0(DAT_145a64710, DAT_1458cec18 + 0x10);
        DAT_145a64330 = holder;
    }
    FUN_140a61880(holder->source, this);

    BSTValueRequestEvent<PlayerAutoAimActorEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a64318;
    if (!requestHolder) {
        requestHolder = FUN_140a57220(DAT_145a645c0, DAT_1458cec18 + 0x10);
        DAT_145a64318 = requestHolder;
    }
    FUN_140a5e060(requestHolder->source, &request);
}
}   // namespace f4m_140a56930

// @f4 0x140a569e0
namespace f4m_140a569e0 {
// Value event VATSCommandTargetEvent.  src: RTTI
class VATSCommandTargetEvent {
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

extern GlobalEventSourceHolder* DAT_145a64320;
extern GlobalEventSourceHolder* DAT_145a64328;
extern char DAT_145a64630[];
extern char DAT_145a646a0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a57900(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a57380(void* buffer, void* manager);
void FUN_140a61be0(void* source, BSTEventSink<VATSCommandTargetEvent>* sink);
void FUN_140a5e360(void* source, BSTValueRequestEvent<VATSCommandTargetEvent>* event);

template <>
BSTValueEventSink<VATSCommandTargetEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a64320;
    if (!holder) {
        holder = FUN_140a57900(DAT_145a64630, DAT_1458cec18 + 0x10);
        DAT_145a64320 = holder;
    }
    FUN_140a61be0(holder->source, this);

    BSTValueRequestEvent<VATSCommandTargetEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a64328;
    if (!requestHolder) {
        requestHolder = FUN_140a57380(DAT_145a646a0, DAT_1458cec18 + 0x10);
        DAT_145a64328 = requestHolder;
    }
    FUN_140a5e360(requestHolder->source, &request);
}
}   // namespace f4m_140a569e0

// @f4 0x140a56a90
namespace f4m_140a56a90 {
// Value event VATSForcedEnemyHealthPercentEvent.  src: RTTI
class VATSForcedEnemyHealthPercentEvent {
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

extern GlobalEventSourceHolder* DAT_145a64348;
extern GlobalEventSourceHolder* DAT_145a64350;
extern char DAT_145a64860[];
extern char DAT_145a648d0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a579b0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a57430(void* buffer, void* manager);
void FUN_140a61d90(void* source, BSTEventSink<VATSForcedEnemyHealthPercentEvent>* sink);
void FUN_140a5e660(void* source, BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>* event);

template <>
BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a64348;
    if (!holder) {
        holder = FUN_140a579b0(DAT_145a64860, DAT_1458cec18 + 0x10);
        DAT_145a64348 = holder;
    }
    FUN_140a61d90(holder->source, this);

    BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a64350;
    if (!requestHolder) {
        requestHolder = FUN_140a57430(DAT_145a648d0, DAT_1458cec18 + 0x10);
        DAT_145a64350 = requestHolder;
    }
    FUN_140a5e660(requestHolder->source, &request);
}
}   // namespace f4m_140a56a90

// @f4 0x140a56b40
namespace f4m_140a56b40 {
extern "C" void* DAT_142d17350[];
extern "C" uint8_t* DAT_145a64370;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64a90[];
extern "C" uint8_t* FUN_140a57010(void* guard, uint8_t* arg);
extern "C" void FUN_140a60e60(void* mgrPlus10, void* self);
extern "C" void FUN_140a5c180(void* self);

struct LockFields_140a56b40 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a56b40() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a56b40 {
    uint8_t pad00[0x8];
    uint8_t flag;
    PadBase_140a56b40() { flag = 0; }
};

struct EventSink_140a56b40 {
    void* vtbl;
    EventSink_140a56b40() { vtbl = DAT_142d17350; }
};

struct EventSource_140a56b40 : EventSink_140a56b40, PadBase_140a56b40 {
    uint8_t pad_mid[0x3];
    LockFields_140a56b40 lock;
    EventSource_140a56b40();
};

// Constructs the 7_BSTValueEventSource_VConditionBoyEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_140a56b40::EventSource_140a56b40()
{
    if (!DAT_145a64370) {
        DAT_145a64370 = FUN_140a57010(DAT_145a64a90, DAT_1458cec18 + 0x10);
    }
    FUN_140a60e60(DAT_145a64370 + 0x10, this);
    FUN_140a5c180(this);
}
}   // namespace f4m_140a56b40

// @f4 0x140a56bb0
namespace f4m_140a56bb0 {
// Payload of the enemy-health-display value event.
// src: RTTI (?$BSTValueEventSource@VHUDEnemyHealthDisplayEvent@@)
class HUDEnemyHealthDisplayEvent
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

// The spin lock's inline constructor.  The shared spin-lock header gives the two state
// words as plain fields and declares no constructor; in the engine both words are
// volatile, so construction clears them with two stores and returns the cleared value.
// src: reasoned from the constructor's code, which every value event source shares.
struct BSSpinLockInit
{
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    BSSpinLockInit() : owningThread(0), lockCount(0) {}
};

// The source's has-value flag and its alignment word, cleared when the source is built.
// src: reasoned name (the notify path tests it before dispatching).
struct ValueFlag
{
    bool value;
    uint32_t unk04;
    ValueFlag() : value(false) {}
};

// Distributes the last value of an event to the sinks registered with it.
// src: RTTI (?$BSTValueEventSource@VHUDEnemyHealthDisplayEvent@@)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    BSTValueEventSource();

    T value;              // 0x08
    ValueFlag hasValue;   // 0x20
    BSSpinLockInit lock;  // 0x28
};

// The static buffer and the pointer of the global event source this source registers
// itself with, and the pointer to that source once it exists.
extern char DAT_145a61060;
extern char* DAT_1458cec18;
extern void* DAT_145a60fe8;

extern void* FUN_140a2c610(void* storage, char* owner);
extern void FUN_140a61010(char* source, void* sink);
extern void FUN_140a5c250(void* source);

// Clears the flag and the lock, registers the source with the global enemy-health-display
// event source (creating that source on first use), then publishes the current value.
template <class T>
BSTValueEventSource<T>::BSTValueEventSource() : lock()
{
    void* source = DAT_145a60fe8;
    if (!source)
    {
        source = FUN_140a2c610(&DAT_145a61060, DAT_1458cec18 + 0x10);
        DAT_145a60fe8 = source;
    }
    FUN_140a61010((char*)source + 0x10, this);
    FUN_140a5c250(this);
}

template BSTValueEventSource<HUDEnemyHealthDisplayEvent>::BSTValueEventSource();
}   // namespace f4m_140a56bb0

// @f4 0x140a56c20
namespace f4m_140a56c20 {
extern "C" void* DAT_142d171d0[];
extern "C" uint8_t* DAT_145a60568;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a60680[];
extern "C" uint8_t* FUN_140a127c0(void* guard, uint8_t* arg);
extern "C" void FUN_140a611c0(void* mgrPlus10, void* self);
extern "C" void FUN_140a1ac80(void* self);

struct LockFields_140a56c20 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a56c20() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a56c20 {
    uint8_t pad00[0x8];
    uint8_t flag;
    PadBase_140a56c20() { flag = 0; }
};

struct EventSink_140a56c20 {
    void* vtbl;
    EventSink_140a56c20() { vtbl = DAT_142d171d0; }
};

struct EventSource_140a56c20 : EventSink_140a56c20, PadBase_140a56c20 {
    uint8_t pad_mid[0x3];
    LockFields_140a56c20 lock;
    EventSource_140a56c20();
};

// Constructs the 7_BSTValueEventSource_VPlayerAmmoCountEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_140a56c20::EventSource_140a56c20()
{
    if (!DAT_145a60568) {
        DAT_145a60568 = FUN_140a127c0(DAT_145a60680, DAT_1458cec18 + 0x10);
    }
    FUN_140a611c0(DAT_145a60568 + 0x10, this);
    FUN_140a1ac80(this);
}
}   // namespace f4m_140a56c20

// @f4 0x140a56c90
namespace f4m_140a56c90 {
extern "C" void* DAT_142d17278[];
extern "C" uint8_t* DAT_145a64360;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a649b0[];
extern "C" uint8_t* FUN_140a572d0(void* guard, uint8_t* arg);
extern "C" void FUN_140a61370(void* mgrPlus10, void* self);
extern "C" void FUN_140a5c390(void* self);

struct LockFields_140a56c90 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a56c90() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a56c90 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_140a56c90() { flag = 0; }
};

struct EventSink_140a56c90 {
    void* vtbl;
    EventSink_140a56c90() { vtbl = DAT_142d17278; }
};

struct EventSource_140a56c90 : EventSink_140a56c90, PadBase_140a56c90 {
    uint8_t pad_mid[0x7];
    LockFields_140a56c90 lock;
    EventSource_140a56c90();
};

// Constructs the 7_BSTValueEventSource_VSaveLoadMessageStringEven value event source and registers it with its manager.
// src: reasoned name
EventSource_140a56c90::EventSource_140a56c90()
{
    if (!DAT_145a64360) {
        DAT_145a64360 = FUN_140a572d0(DAT_145a649b0, DAT_1458cec18 + 0x10);
    }
    FUN_140a61370(DAT_145a64360 + 0x10, this);
    FUN_140a5c390(this);
}
}   // namespace f4m_140a56c90
