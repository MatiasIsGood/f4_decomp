// src/f4staging/f4blk_140a90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140a9b060
namespace f4m_140a9b060 {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalInPlaceFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void FUN_140a8f960(OptionalInPlaceFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceFb8* FUN_140a9b060(OptionalInPlaceFb8* optional)
{
    optional->present = false;
    FUN_140a8f960(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a9b060

// @f4 0x140a9b4b0
namespace f4m_140a9b4b0 {
void FUN_140a9a000(void* apThis);

void* FUN_140a9b4b0(void* apThis)
{
	FUN_140a9a000(apThis);
	return apThis;
}
}   // namespace f4m_140a9b4b0

// @f4 0x140a9b4d0
namespace f4m_140a9b4d0 {
void FUN_141b10d00(void*);

void* FUN_140a9b4d0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140a9b4d0

// @f4 0x140a9b500
namespace f4m_140a9b500 {
extern "C" void FUN_141b10d00(void* obj);

struct TargetObject {
    uint32_t status; // 0x00
    uint32_t unk04;  // 0x04
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    uint64_t unk40;  // 0x40
    uint64_t unk48;  // 0x48
    uint64_t unk50;  // 0x50
    uint64_t unk58;  // 0x58
    uint64_t unk60;  // 0x60
    uint64_t unk68;  // 0x68
    uint64_t unk70;  // 0x70
    uint64_t unk78;  // 0x78
    uint64_t unk80;  // 0x80
    uint64_t subObject; // 0x88
};

// src: reasoned from the 0x80000000 sentinel store and the sub-object constructor at +0x88
TargetObject* initialize(TargetObject* self) {
    self->status = 0x80000000u;
    FUN_141b10d00(&self->subObject);
    return self;
}
}   // namespace f4m_140a9b500

// @f4 0x140a9b530
namespace f4m_140a9b530 {
void FUN_140a9a300(void* apThis);

void* FUN_140a9b530(void* apThis)
{
	FUN_140a9a300(apThis);
	return apThis;
}
}   // namespace f4m_140a9b530

// @f4 0x140a9b550
namespace f4m_140a9b550 {
extern "C" {
    void FUN_141b10d00(void* param);
}

void* FUN_140a9b550(void* self) {
    *(int32_t*)self = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x80);
    return self;
}
}   // namespace f4m_140a9b550

// @f4 0x140a9b5d0
namespace f4m_140a9b5d0 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void FUN_140a9a000(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* FUN_140a9b5d0(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_140a9a000(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_140a9b5d0

// @f4 0x140a9b600
namespace f4m_140a9b600 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0xc];
	Member18 k18;
};
void FUN_141b10d00(void* apThis);

Object* FUN_140a9b600(Object* apThis)
{
	apThis->u8 = 0x80000000;
	FUN_141b10d00(&apThis->k18);
	return apThis;
}
}   // namespace f4m_140a9b600

// @f4 0x140a9b630
namespace f4m_140a9b630 {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalInPlaceFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void FUN_140a8f960(OptionalInPlaceFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceFb8* FUN_140a9b630(OptionalInPlaceFb8* optional)
{
    optional->present = false;
    FUN_140a8f960(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a9b630

// @f4 0x140a9b670
namespace f4m_140a9b670 {
// Value event IsPipboyActiveEvent.  src: RTTI
class IsPipboyActiveEvent {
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

extern GlobalEventSourceHolder* DAT_145a65b28;
extern GlobalEventSourceHolder* DAT_145a65b30;
extern char DAT_145a65d10[];
extern char DAT_145a65d80[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a9bce0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a9bad0(void* buffer, void* manager);
void FUN_140aa5250(void* source, BSTEventSink<IsPipboyActiveEvent>* sink);
void FUN_140aa28e0(void* source, BSTValueRequestEvent<IsPipboyActiveEvent>* event);

template <>
BSTValueEventSink<IsPipboyActiveEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65b28;
    if (!holder) {
        holder = FUN_140a9bce0(DAT_145a65d10, DAT_1458cec18 + 0x10);
        DAT_145a65b28 = holder;
    }
    FUN_140aa5250(holder->source, this);

    BSTValueRequestEvent<IsPipboyActiveEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65b30;
    if (!requestHolder) {
        requestHolder = FUN_140a9bad0(DAT_145a65d80, DAT_1458cec18 + 0x10);
        DAT_145a65b30 = requestHolder;
    }
    FUN_140aa28e0(requestHolder->source, &request);
}
}   // namespace f4m_140a9b670

// @f4 0x140a9b720
namespace f4m_140a9b720 {
// vtable of BSTValueEventSink<ViewCasterUpdateEvent> (src: RTTI)
extern const void* const DAT_142d18ab8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a9b720 {
    const void* const* vtable;
    SinkVtableSlot140a9b720() : vtable(DAT_142d18ab8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a9b720 {
    bool value;
    SinkFlag140a9b720() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a9b720 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a9b720() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<ViewCasterUpdateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ViewCasterUpdateEvent {
public: // members
    BSTValueEventSink_ViewCasterUpdateEvent();

    SinkVtableSlot140a9b720 vtable;
    uint8_t value[56];
    SinkFlag140a9b720 hasValue;
    uint8_t pad41[7];
    SinkFlag140a9b720 pending;
    uint8_t pad49[7];
    SinkLock140a9b720 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a5f758;
extern char* DAT_145a5f750;
extern uint8_t DAT_145a5f7d0[];
extern uint8_t DAT_145a5f760[];
extern char* DAT_1458cec18;
char* FUN_1409e33c0(void* storage, void* heap);
char* FUN_1409e3310(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140aa55b0(void* source, BSTValueEventSink_ViewCasterUpdateEvent* sink);
void FUN_140aa2be0(void* source, BSTValueEventSink_ViewCasterUpdateEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ViewCasterUpdateEvent> (registers with the value event source)
BSTValueEventSink_ViewCasterUpdateEvent::BSTValueEventSink_ViewCasterUpdateEvent()
{
    char* source = DAT_145a5f758;
    if (!source) {
        source = FUN_1409e33c0(DAT_145a5f7d0, DAT_1458cec18 + 0x10);
        DAT_145a5f758 = source;
    }
    FUN_140aa55b0(source + 0x10, this);
    BSTValueEventSink_ViewCasterUpdateEvent* self = this;
    char* requests = DAT_145a5f750;
    if (!requests) {
        requests = FUN_1409e3310(DAT_145a5f760, DAT_1458cec18 + 0x10);
        DAT_145a5f750 = requests;
    }
    FUN_140aa2be0(requests + 0x10, &self);
}
}   // namespace f4m_140a9b720

// @f4 0x140a9b7d0
namespace f4m_140a9b7d0 {
// The event type the source holds.  src: RTTI
class BlockPipboyOpeningEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a65b20;
extern char DAT_145a65ca0;
extern HubKey* DAT_1458cec18;
EventHub* FUN_140a9ba20(void* storage, void* key);
void FUN_140aa4d40(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void FUN_140aa0e00(BSTValueEventSource<BlockPipboyOpeningEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<BlockPipboyOpeningEvent>::BSTValueEventSource(const BlockPipboyOpeningEvent& initial)
    : current(initial)
{
    if (!DAT_145a65b20)
        DAT_145a65b20 = FUN_140a9ba20(&DAT_145a65ca0, DAT_1458cec18->key);
    FUN_140aa4d40(DAT_145a65b20->dispatcher, this);
    FUN_140aa0e00(this);
}
}   // namespace f4m_140a9b7d0

// @f4 0x140a9b850
namespace f4m_140a9b850 {
extern "C" void* DAT_142d18a28[];
extern "C" uint8_t* DAT_145a65860;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a65880[];
extern "C" uint8_t* FUN_140a8c350(void* guard, uint8_t* arg);
extern "C" void FUN_140aa4ef0(void* mgrPlus10, void* self);
extern "C" void FUN_140aa0ed0(void* self);

struct LockFields_140a9b850 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a9b850() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a9b850 {
    uint8_t pad00[0xb8];
    uint8_t flag;
    PadBase_140a9b850() { flag = 0; }
};

struct EventSink_140a9b850 {
    void* vtbl;
    EventSink_140a9b850() { vtbl = DAT_142d18a28; }
};

struct EventSource_140a9b850 : EventSink_140a9b850, PadBase_140a9b850 {
    uint8_t pad_mid[0x7];
    LockFields_140a9b850 lock;
    EventSource_140a9b850();
};

// Constructs the 7_BSTValueEventSource_VQuickContainerStateEvent_ value event source and registers it with its manager.
// src: reasoned name
EventSource_140a9b850::EventSource_140a9b850()
{
    if (!DAT_145a65860) {
        DAT_145a65860 = FUN_140a8c350(DAT_145a65880, DAT_1458cec18 + 0x10);
    }
    FUN_140aa4ef0(DAT_145a65860 + 0x10, this);
    FUN_140aa0ed0(this);
}
}   // namespace f4m_140a9b850

// @f4 0x140a9b8d0
namespace f4m_140a9b8d0 {
// The event type the source holds.  src: RTTI
class RolloverSuppressedEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a65b18;
extern char DAT_145a65c30;
extern HubKey* DAT_1458cec18;
EventHub* FUN_140a9bb80(void* storage, void* key);
void FUN_140aa50a0(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void FUN_140aa1050(BSTValueEventSource<RolloverSuppressedEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<RolloverSuppressedEvent>::BSTValueEventSource(const RolloverSuppressedEvent& initial)
    : current(initial)
{
    if (!DAT_145a65b18)
        DAT_145a65b18 = FUN_140a9bb80(&DAT_145a65c30, DAT_1458cec18->key);
    FUN_140aa50a0(DAT_145a65b18->dispatcher, this);
    FUN_140aa1050(this);
}
}   // namespace f4m_140a9b8d0

// @f4 0x140a9bfc0
namespace f4m_140a9bfc0 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_140a9bfc0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_140044040(arg1, (value3 != 0) ? value3 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (value7 == 0) {
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
        *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value8;
        const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1c);
        *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value7)->value);
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value9;
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    return arg1;
}
}   // namespace f4m_140a9bfc0
