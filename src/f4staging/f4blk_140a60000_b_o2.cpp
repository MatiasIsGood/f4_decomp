// src/f4staging/f4blk_140a60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140a6b2c0
namespace f4m_140a6b2c0 {
extern "C" void FUN_141b42770(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* FUN_140a6b2c0(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    FUN_141b42770(self, other);
    FUN_141b42770(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6b2c0

// @f4 0x140a6b310
namespace f4m_140a6b310 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalInPlaceF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b41d70(OptionalInPlaceF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF8* FUN_140a6b310(OptionalInPlaceF8* optional)
{
    optional->present = false;
    FUN_141b41d70(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a6b310

// @f4 0x140a6b340
namespace f4m_140a6b340 {
extern "C" void FUN_141b42770(void* self);

struct FUN_140a6ad00_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" FUN_140a6ad00_Struct* FUN_140a6b340(FUN_140a6ad00_Struct* self, FUN_140a6ad00_Struct* other)
{
    self->unk10 = 0;
    FUN_141b42770(self);
    self->unk08 = other->unk08;
    self->unk09 = other->unk09;
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6b340

// @f4 0x140a6b390
namespace f4m_140a6b390 {
// Value event CanDisplayNextHUDObjective.  src: RTTI
class CanDisplayNextHUDObjective {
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

extern GlobalEventSourceHolder* DAT_145a64c18;
extern GlobalEventSourceHolder* DAT_145a64c20;
extern char DAT_145a64ef0[];
extern char DAT_145a64f60[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a6bb10(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a6b7a0(void* buffer, void* manager);
void FUN_140a74300(void* source, BSTEventSink<CanDisplayNextHUDObjective>* sink);
void FUN_140a712f0(void* source, BSTValueRequestEvent<CanDisplayNextHUDObjective>* event);

template <>
BSTValueEventSink<CanDisplayNextHUDObjective>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a64c18;
    if (!holder) {
        holder = FUN_140a6bb10(DAT_145a64ef0, DAT_1458cec18 + 0x10);
        DAT_145a64c18 = holder;
    }
    FUN_140a74300(holder->source, this);

    BSTValueRequestEvent<CanDisplayNextHUDObjective> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a64c20;
    if (!requestHolder) {
        requestHolder = FUN_140a6b7a0(DAT_145a64f60, DAT_1458cec18 + 0x10);
        DAT_145a64c20 = requestHolder;
    }
    FUN_140a712f0(requestHolder->source, &request);
}
}   // namespace f4m_140a6b390

// @f4 0x140a6b440
namespace f4m_140a6b440 {
// Payload of the experience meter display event: three 32-bit fields.
// src: RTTI (?$BSTValueEventSource@VExperienceMeterDisplayEvent@@)
class ExperienceMeterDisplayEvent
{
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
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

// The source's has-value flag, cleared when the source is constructed.
// src: reasoned name (the notify path tests it before dispatching).
struct ValueFlag
{
    bool value;
    ValueFlag() : value(false) {}
};

// Distributes the last value of an event to the sinks registered with it.
// src: RTTI (?$BSTValueEventSource@VExperienceMeterDisplayEvent@@)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    BSTValueEventSource();

    T value;              // 0x08
    ValueFlag hasValue;   // 0x14
    BSSpinLockInit lock;  // 0x18
};

// The static buffer and the pointer of the global event source this source registers
// itself with, and the pointer to that source once it exists.
extern char DAT_145a61190;
extern char* DAT_1458cec18;
extern void* DAT_145a61118;

extern void* FUN_140a2f2d0(void* storage, char* owner);
extern void FUN_140a738e0(char* source, void* sink);
extern void FUN_140a6f7e0(void* source);

// Clears the flag and the lock, registers the source with the global experience meter
// event source (creating that source on first use), then publishes the current value.
template <class T>
BSTValueEventSource<T>::BSTValueEventSource() : lock()
{
    void* source = DAT_145a61118;
    if (!source)
    {
        source = FUN_140a2f2d0(&DAT_145a61190, DAT_1458cec18 + 0x10);
        DAT_145a61118 = source;
    }
    FUN_140a738e0((char*)source + 0x10, this);
    FUN_140a6f7e0(this);
}

template BSTValueEventSource<ExperienceMeterDisplayEvent>::BSTValueEventSource();
}   // namespace f4m_140a6b440

// @f4 0x140a6b4b0
namespace f4m_140a6b4b0 {
extern "C" void* DAT_142d17730[];
extern "C" uint8_t* DAT_145a64c08;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64e10[];
extern "C" uint8_t* FUN_140a6b850(void* guard, uint8_t* arg);
extern "C" void FUN_140a73a90(void* mgrPlus10, void* self);
extern "C" void FUN_140a6f8c0(void* self);

struct LockFields_140a6b4b0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a6b4b0() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a6b4b0 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_140a6b4b0() { flag = 0; }
};

struct EventSink_140a6b4b0 {
    void* vtbl;
    EventSink_140a6b4b0() { vtbl = DAT_142d17730; }
};

struct EventSource_140a6b4b0 : EventSink_140a6b4b0, PadBase_140a6b4b0 {
    uint8_t pad_mid[0x7];
    LockFields_140a6b4b0 lock;
    EventSource_140a6b4b0();
};

// Constructs the 7_BSTValueEventSource_VHUDNotificationDisplayEve value event source and registers it with its manager.
// src: reasoned name
EventSource_140a6b4b0::EventSource_140a6b4b0()
{
    if (!DAT_145a64c08) {
        DAT_145a64c08 = FUN_140a6b850(DAT_145a64e10, DAT_1458cec18 + 0x10);
    }
    FUN_140a73a90(DAT_145a64c08 + 0x10, this);
    FUN_140a6f8c0(this);
}
}   // namespace f4m_140a6b4b0

// @f4 0x140a6b520
namespace f4m_140a6b520 {
extern "C" void* DAT_142d176d0[];
extern "C" uint8_t* DAT_145a64c00;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64da0[];
extern "C" uint8_t* FUN_140a6b900(void* guard, uint8_t* arg);
extern "C" void FUN_140a73c40(void* mgrPlus10, void* self);
extern "C" void FUN_140a6f9f0(void* self);

struct LockFields_140a6b520 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a6b520() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a6b520 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_140a6b520() { flag = 0; }
};

struct EventSink_140a6b520 {
    void* vtbl;
    EventSink_140a6b520() { vtbl = DAT_142d176d0; }
};

struct EventSource_140a6b520 : EventSink_140a6b520, PadBase_140a6b520 {
    uint8_t pad_mid[0x7];
    LockFields_140a6b520 lock;
    EventSource_140a6b520();
};

// Constructs the 7_BSTValueEventSource_VHUDObjectiveDisplayEvent_ value event source and registers it with its manager.
// src: reasoned name
EventSource_140a6b520::EventSource_140a6b520()
{
    if (!DAT_145a64c00) {
        DAT_145a64c00 = FUN_140a6b900(DAT_145a64da0, DAT_1458cec18 + 0x10);
    }
    FUN_140a73c40(DAT_145a64c00 + 0x10, this);
    FUN_140a6f9f0(this);
}
}   // namespace f4m_140a6b520

// @f4 0x140a6b590
namespace f4m_140a6b590 {
// The event source vtable.  src: RTTI
// (??_7?$BSTValueEventSource@VHUDQuestVaultBoySwfName@@@@6B@)
extern "C" char DAT_142d17700[];

// The lazily created global dispatcher and its source object.
// src: reasoned names
extern "C" void* DAT_145a61b88;
extern "C" char* DAT_1458cec18;
extern "C" char DAT_145a61d80[];

// Creates the dispatcher.  src: traced callee
extern "C" void* FUN_140a411c0(void* a, void* b);

// Registers the sink with the dispatcher.  src: traced callee
extern "C" void FUN_140a73df0(void* a, void* self);

// Finishes construction.  src: traced callee
extern "C" void FUN_140a6fb00(void* self);

// The value event source.  src: RTTI name
struct HUDQuestVaultBoySwfNameSource {
    void* vtable;         // 0x00
    uint8_t pad08[8];     // 0x08
    volatile uint8_t field10;  // 0x10
    uint8_t pad11[7];     // 0x11
    union {
        struct {
            volatile uint32_t field18;  // 0x18
            volatile uint32_t field1c;  // 0x1c
        };
        volatile uint64_t qword18;      // 0x18
    };
};

// Constructs the event source and registers it with the dispatcher.
// src: reasoned name
HUDQuestVaultBoySwfNameSource* FUN_140a6b590(HUDQuestVaultBoySwfNameSource* self)
{
    self->vtable = DAT_142d17700;
    self->field10 = 0;
    self->field18 = 0;
    self->field1c = 0;
    (void)self->qword18;

    void*& dispatcher = DAT_145a61b88;
    if (dispatcher == NULL)
        dispatcher = FUN_140a411c0(DAT_145a61d80, DAT_1458cec18 + 0x10);

    FUN_140a73df0((char*)dispatcher + 0x10, self);
    FUN_140a6fb00(self);
    return self;
}
}   // namespace f4m_140a6b590

// @f4 0x140a6b600
namespace f4m_140a6b600 {
extern "C" void* DAT_142d176a0[];
extern "C" uint8_t* DAT_145a64bf8;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64d30[];
extern "C" uint8_t* FUN_140a6b9b0(void* guard, uint8_t* arg);
extern "C" void FUN_140a73fa0(void* mgrPlus10, void* self);
extern "C" void FUN_140a6fc00(void* self);

struct LockFields_140a6b600 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a6b600() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a6b600 {
    uint8_t pad00[0x8];
    uint8_t flag;
    PadBase_140a6b600() { flag = 0; }
};

struct EventSink_140a6b600 {
    void* vtbl;
    EventSink_140a6b600() { vtbl = DAT_142d176a0; }
};

struct EventSource_140a6b600 : EventSink_140a6b600, PadBase_140a6b600 {
    uint8_t pad_mid[0x7];
    LockFields_140a6b600 lock;
    EventSource_140a6b600();
};

// Constructs the 7_BSTValueEventSource_VHUDTutorialTextEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_140a6b600::EventSource_140a6b600()
{
    if (!DAT_145a64bf8) {
        DAT_145a64bf8 = FUN_140a6b9b0(DAT_145a64d30, DAT_1458cec18 + 0x10);
    }
    FUN_140a73fa0(DAT_145a64bf8 + 0x10, this);
    FUN_140a6fc00(this);
}
}   // namespace f4m_140a6b600

// @f4 0x140a6b670
namespace f4m_140a6b670 {
extern "C" void* DAT_142d17760[];
extern "C" uint8_t* DAT_145a64c10;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64e80[];
extern "C" uint8_t* FUN_140a6ba60(void* guard, uint8_t* arg);
extern "C" void FUN_140a74150(void* mgrPlus10, void* self);
extern "C" void FUN_140a6fd00(void* self);

struct LockFields_140a6b670 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a6b670() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a6b670 {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase_140a6b670() { flag = 0; }
};

struct EventSink_140a6b670 {
    void* vtbl;
    EventSink_140a6b670() { vtbl = DAT_142d17760; }
};

struct EventSource_140a6b670 : EventSink_140a6b670, PadBase_140a6b670 {
    uint8_t pad_mid[0x2];
    LockFields_140a6b670 lock;
    EventSource_140a6b670();
};

// Constructs the 7_BSTValueEventSource_VShowingExperienceEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_140a6b670::EventSource_140a6b670()
{
    if (!DAT_145a64c10) {
        DAT_145a64c10 = FUN_140a6ba60(DAT_145a64e80, DAT_1458cec18 + 0x10);
    }
    FUN_140a74150(DAT_145a64c10 + 0x10, this);
    FUN_140a6fd00(this);
}
}   // namespace f4m_140a6b670

// @f4 0x140a6bf70
namespace f4m_140a6bf70 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b42770(NiObject* object1, NiObject* object2);

NiObject* FUN_140a6bf70(NiObject* object1, NiObject* object2)
{
    FUN_141b42770(object1, object2);
    FUN_141b42770(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140a6bf70

// @f4 0x140a6bfa0
namespace f4m_140a6bfa0 {
// FUN_140a6bfa0: runs FUN_141b426a0 on itself and FUN_141b426a0 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_140a6bfa0 {
    uint64_t unk00;  // 00

    void FUN_141b426a0();
};

struct Object_140a6bfa0 {
    uint64_t unk00;  // 00
    Part_140a6bfa0 part;  // 08

    void FUN_141b426a0();
    Object_140a6bfa0* FUN_140a6bfa0();
};

Object_140a6bfa0* Object_140a6bfa0::FUN_140a6bfa0()
{
    FUN_141b426a0();
    part.FUN_141b426a0();
    return this;
}
}   // namespace f4m_140a6bfa0

// @f4 0x140a6bfc0
namespace f4m_140a6bfc0 {
extern "C" void FUN_141b42770(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* FUN_140a6bfc0(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    FUN_141b42770(self, other);
    FUN_141b42770(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6bfc0
