// src/f4staging/f4blk_140a20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a2c010
namespace f4m_140a2c010 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a2c610(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61060;   // the static object
extern LazyResult* DAT_145a60fe8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a2c010(LazyArgument* argument)
{
    if (!DAT_145a60fe8) {
        DAT_145a60fe8 = FUN_140a2c610(&DAT_145a61060, argument);
    }
}
}   // namespace f4m_140a2c010

// @f4 0x140a2c040
namespace f4m_140a2c040 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a2c6c0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60ff0;   // the static object
extern LazyResult* DAT_145a60fe0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a2c040(LazyArgument* argument)
{
    if (!DAT_145a60fe0) {
        DAT_145a60fe0 = FUN_140a2c6c0(&DAT_145a60ff0, argument);
    }
}
}   // namespace f4m_140a2c040

// @f4 0x140a2c070
namespace f4m_140a2c070 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a2c070(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2c070

// @f4 0x140a2c0d0
namespace f4m_140a2c0d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a2c0d0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2c0d0

// @f4 0x140a2c130
namespace f4m_140a2c130 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a2c130(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2c130

// @f4 0x140a2c190
namespace f4m_140a2c190 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a2c190(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2c190

// @f4 0x140a2c1f0
namespace f4m_140a2c1f0 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_145a60fe8;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_145a61060[];

Singleton* FUN_140a2c610(void* source, void* descriptor);
void* FUN_140a2d450(void* object, void* context);

void* FUN_140a2c1f0(void* context)
{
    Singleton* singleton = DAT_145a60fe8;
    if (singleton == NULL)
    {
        singleton = FUN_140a2c610(DAT_145a61060, &DAT_1458cec18->unknown010);
        DAT_145a60fe8 = singleton;
    }
    return FUN_140a2d450(&singleton->unknown010, context);
}
}   // namespace f4m_140a2c1f0

// @f4 0x140a2c2b0
namespace f4m_140a2c2b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a2c2b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a2c2b0

// @f4 0x140a2c2d0
namespace f4m_140a2c2d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a2c2d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a2c2d0

// @f4 0x140a2c320
namespace f4m_140a2c320 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a2c320 {
public:
    BSTEventSource_140a2c320();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a2c320::BSTEventSource_140a2c320() : notifying(false)
{
}
}   // namespace f4m_140a2c320

// @f4 0x140a2c390
namespace f4m_140a2c390 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a2c390 {
public:
    BSTEventSource_140a2c390();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a2c390::BSTEventSource_140a2c390() : notifying(false)
{
}
}   // namespace f4m_140a2c390

// @f4 0x140a2c550
namespace f4m_140a2c550 {
// vtable of BSTValueEventSink<HUDEnemyHealthDisplayEvent> (src: RTTI)
extern const void* const DAT_142d15458[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a2c550 {
    const void* const* vtable;
    SinkVtableSlot140a2c550() : vtable(DAT_142d15458) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a2c550 {
    bool value;
    SinkFlag140a2c550() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a2c550 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a2c550() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDEnemyHealthDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDEnemyHealthDisplayEvent {
public: // members
    BSTValueEventSink_HUDEnemyHealthDisplayEvent();

    SinkVtableSlot140a2c550 vtable;
    uint8_t value[24];
    SinkFlag140a2c550 hasValue;
    uint8_t pad21[7];
    SinkFlag140a2c550 pending;
    uint8_t pad29[7];
    SinkLock140a2c550 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60fe0;
extern char* DAT_145a60fe8;
extern uint8_t DAT_145a60ff0[];
extern uint8_t DAT_145a61060[];
extern char* DAT_1458cec18;
char* FUN_140a2c6c0(void* storage, void* heap);
char* FUN_140a2c610(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a2d9c0(void* source, BSTValueEventSink_HUDEnemyHealthDisplayEvent* sink);
void FUN_140a2d450(void* source, BSTValueEventSink_HUDEnemyHealthDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDEnemyHealthDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDEnemyHealthDisplayEvent::BSTValueEventSink_HUDEnemyHealthDisplayEvent()
{
    char* source = DAT_145a60fe0;
    if (!source) {
        source = FUN_140a2c6c0(DAT_145a60ff0, DAT_1458cec18 + 0x10);
        DAT_145a60fe0 = source;
    }
    FUN_140a2d9c0(source + 0x10, this);
    BSTValueEventSink_HUDEnemyHealthDisplayEvent* self = this;
    char* requests = DAT_145a60fe8;
    if (!requests) {
        requests = FUN_140a2c610(DAT_145a61060, DAT_1458cec18 + 0x10);
        DAT_145a60fe8 = requests;
    }
    FUN_140a2d450(requests + 0x10, &self);
}
}   // namespace f4m_140a2c550

// @f4 0x140a2c6c0
namespace f4m_140a2c6c0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A BSTArray of event sink pointers (heap allocator + element count).
struct BSTEventSinkPtrArray
{
    BSTEventSinkPtrArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

struct EventSourceLock
{
    EventSourceLock()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// src: RTTI
template <class Event>
class BSTEventSource
{
public:
    BSTEventSource() : notifying(false)
    {
    }

    EventSourceLock      lock;                // 00
    BSTEventSinkPtrArray sinks;               // 08
    BSTEventSinkPtrArray pendingRegisters;    // 20
    BSTEventSinkPtrArray pendingUnregisters;  // 38
    bool                 notifying;           // 50
};

// Where each singleton keeps its instance pointer.
template <class T>
struct BSTSDMTraits;

// src: modding community
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSDMTraits<T>::Instance() = static_cast<T*>(this); }

    bool pad08;
};

class HUDEnemyHealthDisplayEvent;

// src: RTTI
namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTSingletonSDM<EventSource<Event> >,
                        public BSTEventSink<KillSDMEvent>,
                        public BSTEventSource<Event>
    {
    public:
        EventSource(BSTEventSource<KillSDMEvent>* killSDMSource);
        virtual int ProcessEvent(const KillSDMEvent& event, void* source);
    };
}

void FUN_14002f4c0(BSTEventSource<BSTGlobalEvent::KillSDMEvent>* source, BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);

extern BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>* DAT_145a60fe0;

template <>
struct BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> >
{
    static BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>*& Instance() { return DAT_145a60fe0; }
};

template <class Event>
BSTGlobalEvent::EventSource<Event>::EventSource(BSTEventSource<KillSDMEvent>* killSDMSource)
{
    FUN_14002f4c0(killSDMSource, this);
}

template BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::EventSource(BSTEventSource<KillSDMEvent>*);
}   // namespace f4m_140a2c6c0

// @f4 0x140a2c7e0
namespace f4m_140a2c7e0 {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord44_3B {
    void* name;      // 00  string
    uint32_t first;  // 08
    uint32_t second; // 0C
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void FUN_141b41d70(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41d70 and the plain fields one by one; returns the copy.
NamedRecord44_3B* FUN_140a2c7e0(NamedRecord44_3B* record, const NamedRecord44_3B* other)
{
    FUN_141b41d70(&record->name, &other->name);
    record->first = other->first;
    record->second = other->second;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a2c7e0

// @f4 0x140a2c830
namespace f4m_140a2c830 {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a2c830();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::FUN_140a2c830()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a2c830

// @f4 0x140a2c870
namespace f4m_140a2c870 {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a2c870();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::FUN_140a2c870()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a2c870

// @f4 0x140a2c8e0
namespace f4m_140a2c8e0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a2c8e0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a2c8e0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a2c8e0

// @f4 0x140a2c980
namespace f4m_140a2c980 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a2c980();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a2c980()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a2c980

// @f4 0x140a2ca20
namespace f4m_140a2ca20 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a2ca20(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a2ca20

// @f4 0x140a2caa0
namespace f4m_140a2caa0 {
template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDEnemyHealthDisplayEvent): the event, seen only as its 0x18 bytes.
class HUDEnemyHealthDisplayEvent {
public:
    char unk[0x18];
};

struct LazyResult;
extern LazyResult* DAT_145a60fe0;  // the event's value source (declared as elsewhere in this unit)

void FUN_140a2dcb0(void* eventSource, void* sink) throw();  // removes the sink from the event source
void FUN_141b41e60(HUDEnemyHealthDisplayEvent* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDEnemyHealthDisplayEvent {
    ~KeptValueRelease_HUDEnemyHealthDisplayEvent()
    {
        if (*present) {
            FUN_141b41e60(value);
            *present = false;
        }
    }

    HUDEnemyHealthDisplayEvent* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDEnemyHealthDisplayEvent>::~BSTValueEventSink()
{
    KeptValueRelease_HUDEnemyHealthDisplayEvent release = { &value, &hasValue };
    if (DAT_145a60fe0) {
        FUN_140a2dcb0(reinterpret_cast<BSTValueEventSourceSingleton<HUDEnemyHealthDisplayEvent>*>(DAT_145a60fe0)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDEnemyHealthDisplayEvent>'s destructor, written out as a free function).
void FUN_140a2caa0(BSTValueEventSink<HUDEnemyHealthDisplayEvent>* sink)
{
    sink->BSTValueEventSink<HUDEnemyHealthDisplayEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a2caa0

// @f4 0x140a2cb00
namespace f4m_140a2cb00 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60fe8;

struct EventSource140a2cb00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a2cb00();
};
// BSTEventSource destructor.
void FUN_140a2c8e0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a2cb00::FUN_140a2cb00()
{
    FUN_140a2c8e0(source);
    vftable = DAT_142c4b900;
    DAT_145a60fe8 = NULL;
}
}   // namespace f4m_140a2cb00

// @f4 0x140a2cb30
namespace f4m_140a2cb30 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60fe0;

struct EventSource140a2cb30 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a2cb30();
};
// BSTEventSource destructor.
void FUN_140a2c980(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a2cb30::FUN_140a2cb30()
{
    FUN_140a2c980(source);
    vftable = DAT_142c4b900;
    DAT_145a60fe0 = NULL;
}
}   // namespace f4m_140a2cb30

// @f4 0x140a2cb60
namespace f4m_140a2cb60 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a2cb60(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a2cb60

// @f4 0x140a2cb90
namespace f4m_140a2cb90 {
// Destructor of a HUD element record (name unknown): its two Scaleform values (+0x418, +0x368, destroyed by
// FUN_1420f16d0), its value event sink for HUDEnemyHealthDisplayEvent (+0x330: unregisters from the global source
// DAT_145a60fe0 via FUN_140a2dcb0 and drops its stored event), then the first part (+0, FUN_140a05030).
// src: RTTI (BSTEventSink<HUDEnemyHealthDisplayEvent>, BSTValueEventSink<HUDEnemyHealthDisplayEvent>)

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDEnemyHealthDisplayEvent)
class HUDEnemyHealthDisplayEvent
{
public:
    BSFixedString name;   // 00
    float health;         // 08
    uint32_t unk0c;       // 0c
    bool display;         // 10
};

struct EventSource140a2cb90
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource140a2cb90* DAT_145a60fe0;   // the HUDEnemyHealthDisplayEvent source
void FUN_140a2dcb0(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue) {
            ((T*)storage)->~T();
            hasValue = false;
        }
    }

    union
    {
        char storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource140a2cb90* source = DAT_145a60fe0;
        if (source)
            FUN_140a2dcb0(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart140a2cb90
{
    ~FirstPart140a2cb90() throw() { FUN_140a05030(); }
    void FUN_140a05030() throw();

    char unk00[0x330];
};

// src: Scaleform SDK (GFx::Value)
struct ScaleformValue140a2cb90
{
    ~ScaleformValue140a2cb90() throw() { FUN_1420f16d0(); }
    void FUN_1420f16d0() throw();

    char unk00[0x30];
};

struct Record140a2cb90
{
    ~Record140a2cb90();

    FirstPart140a2cb90 first;                                     // 000
    BSTValueEventSink<HUDEnemyHealthDisplayEvent> healthSink;     // 330
    char unk358[0x368 - 0x358];
    ScaleformValue140a2cb90 firstValue;                           // 368
    char unk398[0x418 - 0x398];
    ScaleformValue140a2cb90 secondValue;                          // 418
};

Record140a2cb90::~Record140a2cb90()
{
}
}   // namespace f4m_140a2cb90

// @f4 0x140a2cc20
namespace f4m_140a2cc20 {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct AssignedOptional18 {
    char value[0x18];  // 00
    bool present;        // 18
};

void FUN_140a2dc30(AssignedOptional18* optional, const AssignedOptional18* other);  // takes the other's value
void FUN_141b41e60(AssignedOptional18* optional);  // destroys the value

// src: reasoned name (one instance of an optional assignment template, written out). Takes the other's value when it
// has one; otherwise destroys ours and marks the optional empty. Returns it.
AssignedOptional18* FUN_140a2cc20(AssignedOptional18* optional, const AssignedOptional18* other)
{
    if (other != optional) {
        if (other->present) {
            FUN_140a2dc30(optional, other);
        } else if (optional->present) {
            FUN_141b41e60(optional);
            optional->present = false;
        }
    }
    return optional;
}
}   // namespace f4m_140a2cc20

// @f4 0x140a2cc60
namespace f4m_140a2cc60 {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord44_3B {
    void* name;      // 00  string
    uint32_t first;  // 08
    uint32_t second; // 0C
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void FUN_141b41ed0(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41ed0 and the plain fields one by one; returns the copy.
NamedRecord44_3B* FUN_140a2cc60(NamedRecord44_3B* record, const NamedRecord44_3B* other)
{
    FUN_141b41ed0(&record->name, &other->name);
    record->first = other->first;
    record->second = other->second;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a2cc60

// @f4 0x140a2cd30
namespace f4m_140a2cd30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDEnemyHealthDisplayEvent;

// src: RTTI (BSTEventSink<HUDEnemyHealthDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a2cd30(unsigned int flags);
};

template <>
void* BSTEventSink<HUDEnemyHealthDisplayEvent>::FUN_140a2cd30(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a2cd30

// @f4 0x140a2ce20
namespace f4m_140a2ce20 {
extern void* DAT_145a60fe8;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a2c8e0(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a2ce20(EventSinkObject* object, uint32_t flags)
{
    FUN_140a2c8e0(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a60fe8 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a2ce20

// @f4 0x140a2ce90
namespace f4m_140a2ce90 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60fe0;

struct EventSource140a2ce90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a2ce90* FUN_140a2ce90(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a2c980(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a2ce90* EventSource140a2ce90::FUN_140a2ce90(uint32_t flags)
{
    FUN_140a2c980(source);
    vftable = DAT_142c4b900;
    DAT_145a60fe0 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a2ce90

// @f4 0x140a2cf00
namespace f4m_140a2cf00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140a2cf00(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a2cf00

// @f4 0x140a2cf60
namespace f4m_140a2cf60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a2cb90(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a2cf60(void* apArg1, int apArg2)
{
    FUN_140a2cb90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a2cf60

// @f4 0x140a2cfc0
namespace f4m_140a2cfc0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a2cfc0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a2cfc0
