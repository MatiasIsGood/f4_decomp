// src/f4staging/f4blk_141280000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141282000
namespace f4m_141282000 {
// FUN_141282000: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_141282000 {
    Array_141282000()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_141282000();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_141282000 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_141282000 {
    Object_141282000* FUN_141282000();

    Lock_141282000  lock;    // 00
    Array_141282000 first;   // 08
    Array_141282000 second;  // 20
    Array_141282000 third;   // 38
    bool            flag;    // 50
};

Object_141282000* Object_141282000::FUN_141282000()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_141282000::Array_141282000();
    second.Array_141282000::Array_141282000();
    third.Array_141282000::Array_141282000();
    flag = false;
    return this;
}
}   // namespace f4m_141282000

// @f4 0x141282070
namespace f4m_141282070 {
// FUN_141282070: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_141282070 {
    Array_141282070()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_141282070();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_141282070 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_141282070 {
    Object_141282070* FUN_141282070();

    Lock_141282070  lock;    // 00
    Array_141282070 first;   // 08
    Array_141282070 second;  // 20
    Array_141282070 third;   // 38
    bool            flag;    // 50
};

Object_141282070* Object_141282070::FUN_141282070()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_141282070::Array_141282070();
    second.Array_141282070::Array_141282070();
    third.Array_141282070::Array_141282070();
    flag = false;
    return this;
}
}   // namespace f4m_141282070

// @f4 0x1412820e0
namespace f4m_1412820e0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1412820E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412820E0();
};

// Starts unlocked with empty lists.
LockedLists1412820E0::LockedLists1412820E0() : flag(false)
{
}
}   // namespace f4m_1412820e0

// @f4 0x141282170
namespace f4m_141282170 {
extern "C" {
    void FUN_140a28840(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t unk_field_10[8];
    uint8_t flag_18;
};

void* FUN_141282170(TargetObject* self, TargetObject* param) {
    self->flag_18 = 0;
    if (param->flag_18 != 0) {
        FUN_140a28840(self);
        self->flag_18 = 1;
    }
    return self;
}
}   // namespace f4m_141282170

// @f4 0x1412821a0
namespace f4m_1412821a0 {
extern "C" {
    void FUN_140a32570(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t unk_field_10[8];
    uint8_t flag_18;
};

void* FUN_1412821a0(TargetObject* self, TargetObject* param) {
    self->flag_18 = 0;
    if (param->flag_18 != 0) {
        FUN_140a32570(self);
        self->flag_18 = 1;
    }
    return self;
}
}   // namespace f4m_1412821a0

// @f4 0x141282390
namespace f4m_141282390 {
void FUN_141b10d00(void*);

void* FUN_141282390(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_141282390

// @f4 0x1412823c0
namespace f4m_1412823c0 {
extern "C" const unsigned char DAT_142d87b48[];
extern "C" unsigned __int64 DAT_1458cec18;
extern "C" unsigned __int64 DAT_145a66000;
extern "C" unsigned __int64 DAT_145a66008;
extern "C" unsigned char DAT_145a66010[];
extern "C" unsigned char DAT_145a66080[];

extern "C" unsigned __int64 FUN_140aad3f0(void* buffer, void* killer);
extern "C" unsigned __int64 FUN_140aad4a0(void* buffer, void* killer);
extern "C" void FUN_1412878d0(void* eventSource, void* sink);
extern "C" void FUN_141286740(void* eventSource, const void* event);

// BSTValueEventSink<CurrentRadiationSourceCount>  // src: PDB 1.10.155
#pragma pack(push, 4)
struct RadiationSourceCountSink {
    const void* volatile vftable;          // 0x00
    char gap08[4];                         // 0x08
    volatile bool optionalValueHasValue;   // 0x0c
    char gap0d[3];                         // 0x0d
    volatile bool eventReceived;           // 0x10
    char gap11[3];                         // 0x11
    union {
        BSSpinLock dataLock;               // 0x14
        struct {
            volatile uint32_t dataLockOwner;
            volatile uint32_t dataLockCount;
        };
        volatile uint64_t dataLockPair;
    };
};
#pragma pack(pop)

// BSTValueEventSink<CurrentRadiationSourceCount>::BSTValueEventSink  // src: PDB 1.10.155
extern "C" RadiationSourceCountSink* RadiationSourceCountSinkConstructor(RadiationSourceCountSink* self)
{
    self->vftable = DAT_142d87b48;
    self->optionalValueHasValue = false;
    self->eventReceived = false;
    self->dataLockOwner = 0;
    self->dataLockCount = 0;
    (void)self->dataLockPair;

    unsigned __int64 radiationSource = DAT_145a66008;
    if (radiationSource == 0) {
        radiationSource = FUN_140aad3f0(DAT_145a66080, (void*)(DAT_1458cec18 + 0x10));
        DAT_145a66008 = radiationSource;
    }
    FUN_1412878d0((void*)(radiationSource + 0x10), self);

    unsigned __int64 requestSource = DAT_145a66000;
    RadiationSourceCountSink* sinkSlot = self;
    if (requestSource == 0) {
        requestSource = FUN_140aad4a0(DAT_145a66010, (void*)(DAT_1458cec18 + 0x10));
        DAT_145a66000 = requestSource;
    }
    FUN_141286740((void*)(requestSource + 0x10), &sinkSlot);
    return self;
}
}   // namespace f4m_1412823c0

// @f4 0x141282470
namespace f4m_141282470 {
// vtable of BSTValueEventSink<DirectionalHitIndicatorResultEvent> (src: RTTI)
extern const void* const DAT_142d87ea8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot141282470 {
    const void* const* vtable;
    SinkVtableSlot141282470() : vtable(DAT_142d87ea8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag141282470 {
    bool value;
    SinkFlag141282470() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock141282470 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock141282470() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<DirectionalHitIndicatorResultEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_DirectionalHitIndicatorResultEvent {
public: // members
    BSTValueEventSink_DirectionalHitIndicatorResultEvent();

    SinkVtableSlot141282470 vtable;
    uint8_t value[24];
    SinkFlag141282470 hasValue;
    uint8_t pad21[7];
    SinkFlag141282470 pending;
    uint8_t pad29[7];
    SinkLock141282470 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60e80;
extern char* DAT_145a60e78;
extern uint8_t DAT_145a60f70[];
extern uint8_t DAT_145a60f00[];
extern char* DAT_1458cec18;
char* FUN_140a28ed0(void* storage, void* heap);
char* FUN_140a28e20(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_141288140(void* source, BSTValueEventSink_DirectionalHitIndicatorResultEvent* sink);
void FUN_141286a40(void* source, BSTValueEventSink_DirectionalHitIndicatorResultEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<DirectionalHitIndicatorResultEvent> (registers with the value event source)
BSTValueEventSink_DirectionalHitIndicatorResultEvent::BSTValueEventSink_DirectionalHitIndicatorResultEvent()
{
    char* source = DAT_145a60e80;
    if (!source) {
        source = FUN_140a28ed0(DAT_145a60f70, DAT_1458cec18 + 0x10);
        DAT_145a60e80 = source;
    }
    FUN_141288140(source + 0x10, this);
    BSTValueEventSink_DirectionalHitIndicatorResultEvent* self = this;
    char* requests = DAT_145a60e78;
    if (!requests) {
        requests = FUN_140a28e20(DAT_145a60f00, DAT_1458cec18 + 0x10);
        DAT_145a60e78 = requests;
    }
    FUN_141286a40(requests + 0x10, &self);
}
}   // namespace f4m_141282470

// @f4 0x141282520
namespace f4m_141282520 {
// vtable of BSTValueEventSink<ExplosiveIndicatorResultEvent> (src: RTTI)
extern const void* const DAT_142d87e08[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot141282520 {
    const void* const* vtable;
    SinkVtableSlot141282520() : vtable(DAT_142d87e08) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag141282520 {
    bool value;
    SinkFlag141282520() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock141282520 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock141282520() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<ExplosiveIndicatorResultEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ExplosiveIndicatorResultEvent {
public: // members
    BSTValueEventSink_ExplosiveIndicatorResultEvent();

    SinkVtableSlot141282520 vtable;
    uint8_t value[24];
    SinkFlag141282520 hasValue;
    uint8_t pad21[7];
    SinkFlag141282520 pending;
    uint8_t pad29[7];
    SinkLock141282520 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a61248;
extern char* DAT_145a61240;
extern uint8_t DAT_145a612c0[];
extern uint8_t DAT_145a61250[];
extern char* DAT_1458cec18;
char* FUN_140a32a30(void* storage, void* heap);
char* FUN_140a32980(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_1412882f0(void* source, BSTValueEventSink_ExplosiveIndicatorResultEvent* sink);
void FUN_141286d40(void* source, BSTValueEventSink_ExplosiveIndicatorResultEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ExplosiveIndicatorResultEvent> (registers with the value event source)
BSTValueEventSink_ExplosiveIndicatorResultEvent::BSTValueEventSink_ExplosiveIndicatorResultEvent()
{
    char* source = DAT_145a61248;
    if (!source) {
        source = FUN_140a32a30(DAT_145a612c0, DAT_1458cec18 + 0x10);
        DAT_145a61248 = source;
    }
    FUN_1412882f0(source + 0x10, this);
    BSTValueEventSink_ExplosiveIndicatorResultEvent* self = this;
    char* requests = DAT_145a61240;
    if (!requests) {
        requests = FUN_140a32980(DAT_145a61250, DAT_1458cec18 + 0x10);
        DAT_145a61240 = requests;
    }
    FUN_141286d40(requests + 0x10, &self);
}
}   // namespace f4m_141282520

// @f4 0x1412825d0
namespace f4m_1412825d0 {
// Value event PipboyLightEvent.  src: RTTI
class PipboyLightEvent {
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

extern GlobalEventSourceHolder* DAT_145a66340;
extern GlobalEventSourceHolder* DAT_145adbc58;
extern char DAT_145a663b0[];
extern char DAT_145adbd40[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140ac3430(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_141282820(void* buffer, void* manager);
void FUN_1412884a0(void* source, BSTEventSink<PipboyLightEvent>* sink);
void FUN_141287040(void* source, BSTValueRequestEvent<PipboyLightEvent>* event);

template <>
BSTValueEventSink<PipboyLightEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a66340;
    if (!holder) {
        holder = FUN_140ac3430(DAT_145a663b0, DAT_1458cec18 + 0x10);
        DAT_145a66340 = holder;
    }
    FUN_1412884a0(holder->source, this);

    BSTValueRequestEvent<PipboyLightEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145adbc58;
    if (!requestHolder) {
        requestHolder = FUN_141282820(DAT_145adbd40, DAT_1458cec18 + 0x10);
        DAT_145adbc58 = requestHolder;
    }
    FUN_141287040(requestHolder->source, &request);
}
}   // namespace f4m_1412825d0

// @f4 0x1412828d0
namespace f4m_1412828d0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_141284fc0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the HUDMenu creator with the UI, creating the UI on first use.  src: STRING "HUDMenu"
Registration* FUN_1412828d0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "HUDMenu", FUN_141284fc0, argument);
    return registration;
}
}   // namespace f4m_1412828d0

// @f4 0x141282930
namespace f4m_141282930 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_141285040(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PowerArmorHUDMenu creator with the UI, creating the UI on first use.  src: STRING "PowerArmorHUDMenu"
Registration* FUN_141282930(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "PowerArmorHUDMenu", FUN_141285040, argument);
    return registration;
}
}   // namespace f4m_141282930

// @f4 0x141282a30
namespace f4m_141282a30 {
extern "C" void FUN_140a28840(void* self, void* other);

struct Obj_141282a30 {
    uint8_t unk00[0x18];
    uint8_t flag18;
    uint8_t unk19[0x7];
    uint8_t flag20;
};

extern "C" Obj_141282a30* FUN_141282a30(Obj_141282a30* self, Obj_141282a30* other)
{
    self->flag18 = 0;
    if (other->flag18 != 0) {
        FUN_140a28840(self, other);
        self->flag18 = 1;
    }
    self->flag20 = other->flag20;
    return self;
}
}   // namespace f4m_141282a30

// @f4 0x141282a80
namespace f4m_141282a80 {
extern "C" void FUN_140a32570(void* self, void* other);

struct Obj_141282a30 {
    uint8_t unk00[0x18];
    uint8_t flag18;
    uint8_t unk19[0x7];
    uint8_t flag20;
};

extern "C" Obj_141282a30* FUN_141282a80(Obj_141282a30* self, Obj_141282a30* other)
{
    self->flag18 = 0;
    if (other->flag18 != 0) {
        FUN_140a32570(self, other);
        self->flag18 = 1;
    }
    self->flag20 = other->flag20;
    return self;
}
}   // namespace f4m_141282a80

// @f4 0x141282b40
namespace f4m_141282b40 {
extern void* DAT_142d88588[];
void FUN_140d3e560(void* apThis);

void** FUN_141282b40(void** apThis)
{
	*apThis = DAT_142d88588;
	FUN_140d3e560(apThis);
	return apThis;
}
}   // namespace f4m_141282b40

// @f4 0x141282b90
namespace f4m_141282b90 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141282b90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkExitPowerArmor_EventPtrArray::FUN_141282b90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141282b90

// @f4 0x141282bd0
namespace f4m_141282bd0 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141282bd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPreloadPowerArmor_EventPtrArray::FUN_141282bd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141282bd0

// @f4 0x141282c10
namespace f4m_141282c10 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141282c10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPowerArmorLightDataPtrArray::FUN_141282c10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141282c10

// @f4 0x141282c50
namespace f4m_141282c50 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141282c50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRequestHUDModesEventPtrArray::FUN_141282c50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141282c50

// @f4 0x141282c90
namespace f4m_141282c90 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141282c90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::FUN_141282c90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141282c90

// @f4 0x141282cd0
namespace f4m_141282cd0 {
void FUN_141b11be0(void* allocator);
void FUN_141b10fc0(void* base);

class Object {
public:
    virtual ~Object();
};

struct PtrArray {
    uint32_t capacity;
    uint32_t pad04;
    Object** data;
    uint8_t inlineRest[0xf8];
    uint32_t size;

    uint32_t IsInline() const { return capacity >> 31; }
    Object** Data() { return IsInline() ? (Object**)&data : data; }
};

void FUN_141282cd0(PtrArray* self)
{
    if (self->Data()) {
        uint32_t count = self->size;
        Object** item = self->Data();
        if (count) {
            size_t n = count;
            do {
                if (*item)
                    delete *item;
                ++item;
                --n;
            } while (n);
        }
        FUN_141b11be0(self);
        self->size = 0;
    }
    FUN_141b10fc0(&self->size);
}
}   // namespace f4m_141282cd0

// @f4 0x141282f60
namespace f4m_141282f60 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141282f60(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141282f60
