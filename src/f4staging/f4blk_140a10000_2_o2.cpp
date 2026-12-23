// src/f4staging/f4blk_140a10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a12410
namespace f4m_140a12410 {
// vtable of BSTValueEventSink<PlayerAmmoCountEvent> (src: RTTI)
extern const void* const DAT_142d13f08[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a12410 {
    const void* const* vtable;
    SinkVtableSlot140a12410() : vtable(DAT_142d13f08) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a12410 {
    bool value;
    SinkFlag140a12410() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a12410 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a12410() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<PlayerAmmoCountEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_PlayerAmmoCountEvent {
public: // members
    BSTValueEventSink_PlayerAmmoCountEvent();

    SinkVtableSlot140a12410 vtable;
    uint8_t value[8];
    SinkFlag140a12410 hasValue;
    uint8_t pad11[3];
    SinkFlag140a12410 pending;
    uint8_t pad15[3];
    SinkLock140a12410 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60560;
extern char* DAT_145a60568;
extern uint8_t DAT_145a60610[];
extern uint8_t DAT_145a60680[];
extern char* DAT_1458cec18;
char* FUN_140a12a80(void* storage, void* heap);
char* FUN_140a127c0(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a18240(void* source, BSTValueEventSink_PlayerAmmoCountEvent* sink);
void FUN_140a16930(void* source, BSTValueEventSink_PlayerAmmoCountEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<PlayerAmmoCountEvent> (registers with the value event source)
BSTValueEventSink_PlayerAmmoCountEvent::BSTValueEventSink_PlayerAmmoCountEvent()
{
    char* source = DAT_145a60560;
    if (!source) {
        source = FUN_140a12a80(DAT_145a60610, DAT_1458cec18 + 0x10);
        DAT_145a60560 = source;
    }
    FUN_140a18240(source + 0x10, this);
    BSTValueEventSink_PlayerAmmoCountEvent* self = this;
    char* requests = DAT_145a60568;
    if (!requests) {
        requests = FUN_140a127c0(DAT_145a60680, DAT_1458cec18 + 0x10);
        DAT_145a60568 = requests;
    }
    FUN_140a16930(requests + 0x10, &self);
}
}   // namespace f4m_140a12410

// @f4 0x140a124c0
namespace f4m_140a124c0 {
// Value event for the player crosshair mode.  src: RTTI
class PlayerCrosshairModeEvent {
public:
    int mode;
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

extern GlobalEventSourceHolder* DAT_145a60580;
extern GlobalEventSourceHolder* DAT_145a60588;
extern char DAT_145a607d0[];
extern char DAT_145a60840[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a12b30(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a12870(void* buffer, void* manager);
void FUN_140a183f0(void* source, BSTEventSink<PlayerCrosshairModeEvent>* sink);
void FUN_140a16c30(void* source, BSTValueRequestEvent<PlayerCrosshairModeEvent>* event);

template <>
BSTValueEventSink<PlayerCrosshairModeEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a60580;
    if (!holder) {
        holder = FUN_140a12b30(DAT_145a607d0, DAT_1458cec18 + 0x10);
        DAT_145a60580 = holder;
    }
    FUN_140a183f0(holder->source, this);

    BSTValueRequestEvent<PlayerCrosshairModeEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a60588;
    if (!requestHolder) {
        requestHolder = FUN_140a12870(DAT_145a60840, DAT_1458cec18 + 0x10);
        DAT_145a60588 = requestHolder;
    }
    FUN_140a16c30(requestHolder->source, &request);
}
}   // namespace f4m_140a124c0

// @f4 0x140a12570
namespace f4m_140a12570 {
// Value event PlayerSetWeaponStateEvent.  src: RTTI
class PlayerSetWeaponStateEvent {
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

extern GlobalEventSourceHolder* DAT_145a60590;
extern GlobalEventSourceHolder* DAT_145a60598;
extern char DAT_145a608b0[];
extern char DAT_145a60920[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a12be0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a12920(void* buffer, void* manager);
void FUN_140a185a0(void* source, BSTEventSink<PlayerSetWeaponStateEvent>* sink);
void FUN_140a16f30(void* source, BSTValueRequestEvent<PlayerSetWeaponStateEvent>* event);

template <>
BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a60590;
    if (!holder) {
        holder = FUN_140a12be0(DAT_145a608b0, DAT_1458cec18 + 0x10);
        DAT_145a60590 = holder;
    }
    FUN_140a185a0(holder->source, this);

    BSTValueRequestEvent<PlayerSetWeaponStateEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a60598;
    if (!requestHolder) {
        requestHolder = FUN_140a12920(DAT_145a60920, DAT_1458cec18 + 0x10);
        DAT_145a60598 = requestHolder;
    }
    FUN_140a16f30(requestHolder->source, &request);
}
}   // namespace f4m_140a12570

// @f4 0x140a12620
namespace f4m_140a12620 {
// Value event PlayerWeaponReloadEvent.  src: RTTI
class PlayerWeaponReloadEvent {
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

extern GlobalEventSourceHolder* DAT_145a60570;
extern GlobalEventSourceHolder* DAT_145a60578;
extern char DAT_145a606f0[];
extern char DAT_145a60760[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a12c90(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a129d0(void* buffer, void* manager);
void FUN_140a18750(void* source, BSTEventSink<PlayerWeaponReloadEvent>* sink);
void FUN_140a17230(void* source, BSTValueRequestEvent<PlayerWeaponReloadEvent>* event);

template <>
BSTValueEventSink<PlayerWeaponReloadEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a60570;
    if (!holder) {
        holder = FUN_140a12c90(DAT_145a606f0, DAT_1458cec18 + 0x10);
        DAT_145a60570 = holder;
    }
    FUN_140a18750(holder->source, this);

    BSTValueRequestEvent<PlayerWeaponReloadEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a60578;
    if (!requestHolder) {
        requestHolder = FUN_140a129d0(DAT_145a60760, DAT_1458cec18 + 0x10);
        DAT_145a60578 = requestHolder;
    }
    FUN_140a17230(requestHolder->source, &request);
}
}   // namespace f4m_140a12620

// @f4 0x140a12e50
namespace f4m_140a12e50 {
struct BSTEventSinkHUDExplosiveAmmoCounterData;  // BSTEventSink<HUDExplosiveAmmoCounterData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a12e50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray::FUN_140a12e50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a12e50

// @f4 0x140a12e90
namespace f4m_140a12e90 {
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a12e90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray::FUN_140a12e90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a12e90

// @f4 0x140a12ed0
namespace f4m_140a12ed0 {
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a12ed0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray::FUN_140a12ed0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a12ed0

// @f4 0x140a12f10
namespace f4m_140a12f10 {
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a12f10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray::FUN_140a12f10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a12f10

// @f4 0x140a12f50
namespace f4m_140a12f50 {
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a12f50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray::FUN_140a12f50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a12f50

// @f4 0x140a12f90
namespace f4m_140a12f90 {
struct BSTEventSinkPlayerAmmoCountEvent;  // BSTEventSink<PlayerAmmoCountEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerAmmoCountEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a12f90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerAmmoCountEventPtrArray::FUN_140a12f90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a12f90

// @f4 0x140a12fd0
namespace f4m_140a12fd0 {
struct BSTEventSinkPlayerCrosshairModeEvent;  // BSTEventSink<PlayerCrosshairModeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerCrosshairModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a12fd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerCrosshairModeEventPtrArray::FUN_140a12fd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a12fd0
