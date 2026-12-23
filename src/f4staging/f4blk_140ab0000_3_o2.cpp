// src/f4staging/f4blk_140ab0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140ab30b0
namespace f4m_140ab30b0 {
// vtable of BSTValueEventSink<HUDRolloverStateEvent> (src: RTTI)
extern const void* const DAT_142d19280[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ab30b0 {
    const void* const* vtable;
    SinkVtableSlot140ab30b0() : vtable(DAT_142d19280) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ab30b0 {
    bool value;
    SinkFlag140ab30b0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ab30b0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ab30b0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDRolloverStateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDRolloverStateEvent {
public: // members
    BSTValueEventSink_HUDRolloverStateEvent();

    SinkVtableSlot140ab30b0 vtable;
    uint8_t value[40];
    SinkFlag140ab30b0 hasValue;
    uint8_t pad31[7];
    SinkFlag140ab30b0 pending;
    uint8_t pad39[7];
    SinkLock140ab30b0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a660f0;
extern char* DAT_145a660f8;
extern uint8_t DAT_145a66110[];
extern uint8_t DAT_145a66180[];
extern char* DAT_1458cec18;
char* FUN_140ab3390(void* storage, void* heap);
char* FUN_140ab3230(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140ab56f0(void* source, BSTValueEventSink_HUDRolloverStateEvent* sink);
void FUN_140ab4c00(void* source, BSTValueEventSink_HUDRolloverStateEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDRolloverStateEvent> (registers with the value event source)
BSTValueEventSink_HUDRolloverStateEvent::BSTValueEventSink_HUDRolloverStateEvent()
{
    char* source = DAT_145a660f0;
    if (!source) {
        source = FUN_140ab3390(DAT_145a66110, DAT_1458cec18 + 0x10);
        DAT_145a660f0 = source;
    }
    FUN_140ab56f0(source + 0x10, this);
    BSTValueEventSink_HUDRolloverStateEvent* self = this;
    char* requests = DAT_145a660f8;
    if (!requests) {
        requests = FUN_140ab3230(DAT_145a66180, DAT_1458cec18 + 0x10);
        DAT_145a660f8 = requests;
    }
    FUN_140ab4c00(requests + 0x10, &self);
}
}   // namespace f4m_140ab30b0

// @f4 0x140ab3160
namespace f4m_140ab3160 {
// vtable of BSTValueEventSink<MultiActivateUseRolloverEvent> (src: RTTI)
extern const void* const DAT_142d192b0[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ab3160 {
    const void* const* vtable;
    SinkVtableSlot140ab3160() : vtable(DAT_142d192b0) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ab3160 {
    bool value;
    SinkFlag140ab3160() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ab3160 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ab3160() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<MultiActivateUseRolloverEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_MultiActivateUseRolloverEvent {
public: // members
    BSTValueEventSink_MultiActivateUseRolloverEvent();

    SinkVtableSlot140ab3160 vtable;
    uint8_t value[4];
    SinkFlag140ab3160 hasValue;
    uint8_t pad0d[3];
    SinkFlag140ab3160 pending;
    uint8_t pad11[3];
    SinkLock140ab3160 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a66100;
extern char* DAT_145a66108;
extern uint8_t DAT_145a661f0[];
extern uint8_t DAT_145a66260[];
extern char* DAT_1458cec18;
char* FUN_140ab3440(void* storage, void* heap);
char* FUN_140ab32e0(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140ab58a0(void* source, BSTValueEventSink_MultiActivateUseRolloverEvent* sink);
void FUN_140ab4f00(void* source, BSTValueEventSink_MultiActivateUseRolloverEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<MultiActivateUseRolloverEvent> (registers with the value event source)
BSTValueEventSink_MultiActivateUseRolloverEvent::BSTValueEventSink_MultiActivateUseRolloverEvent()
{
    char* source = DAT_145a66100;
    if (!source) {
        source = FUN_140ab3440(DAT_145a661f0, DAT_1458cec18 + 0x10);
        DAT_145a66100 = source;
    }
    FUN_140ab58a0(source + 0x10, this);
    BSTValueEventSink_MultiActivateUseRolloverEvent* self = this;
    char* requests = DAT_145a66108;
    if (!requests) {
        requests = FUN_140ab32e0(DAT_145a66260, DAT_1458cec18 + 0x10);
        DAT_145a66108 = requests;
    }
    FUN_140ab4f00(requests + 0x10, &self);
}
}   // namespace f4m_140ab3160

// @f4 0x140ab34f0
namespace f4m_140ab34f0 {
// src: reasoned name. An optional 0x28-byte value (flag at +0x28) followed by a byte at +0x30.
struct OptionalWithByte_28_30 {
    char value[0x28];      // 00
    bool present;           // 28
    char unk29[0x7];  // 29
    uint8_t trailing;       // 30
};

void FUN_140ab3550(OptionalWithByte_28_30* optional, const OptionalWithByte_28_30* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_28_30* FUN_140ab34f0(OptionalWithByte_28_30* optional, const OptionalWithByte_28_30* other)
{
    optional->present = false;
    if (other->present) {
        FUN_140ab3550(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140ab34f0

// @f4 0x140ab3550
namespace f4m_140ab3550 {
void FUN_141b41d70(void* string, const void* other);  // the string's copy constructor

// src: reasoned name. A record of three BSFixedStrings, five flag bytes and a word.
struct ThreeStringRecord {
    void* first;     // 00 (a BSFixedString)
    void* second;    // 08 (a BSFixedString)
    void* third;     // 10 (a BSFixedString)
    uint8_t flag18;  // 18
    uint8_t flag19;  // 19
    uint8_t flag1a;  // 1a
    uint8_t flag1b;  // 1b
    uint8_t flag1c;  // 1c
    char pad1d[3];   // 1d
    uint32_t word20; // 20
};

// src: reasoned name (the record's copy constructor, written out). Copy-constructs the three strings and copies the rest member by
// member; returns this.
ThreeStringRecord* FUN_140ab3550(ThreeStringRecord* record, const ThreeStringRecord* other)
{
    FUN_141b41d70(&record->first, &other->first);
    FUN_141b41d70(&record->second, &other->second);
    FUN_141b41d70(&record->third, &other->third);
    record->flag18 = other->flag18;
    record->flag19 = other->flag19;
    record->flag1a = other->flag1a;
    record->flag1b = other->flag1b;
    record->flag1c = other->flag1c;
    record->word20 = other->word20;
    return record;
}
}   // namespace f4m_140ab3550

// @f4 0x140ab35c0
namespace f4m_140ab35c0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ab35c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::FUN_140ab35c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ab35c0

// @f4 0x140ab3600
namespace f4m_140ab3600 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ab3600();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::FUN_140ab3600()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ab3600

// @f4 0x140ab3640
namespace f4m_140ab3640 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ab3640();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDRolloverStateEventPtrArray::FUN_140ab3640()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ab3640

// @f4 0x140ab3680
namespace f4m_140ab3680 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ab3680();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMultiActivateUseRolloverEventPtrArray::FUN_140ab3680()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ab3680

// @f4 0x140ab3720
namespace f4m_140ab3720 {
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
void FUN_140ab3720(Object* object) {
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
}   // namespace f4m_140ab3720

// @f4 0x140ab37c0
namespace f4m_140ab37c0 {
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
void FUN_140ab37c0(Object* object) {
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
}   // namespace f4m_140ab37c0

// @f4 0x140ab3860
namespace f4m_140ab3860 {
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
void FUN_140ab3860(Object* object) {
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
}   // namespace f4m_140ab3860

// @f4 0x140ab3900
namespace f4m_140ab3900 {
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
void FUN_140ab3900(Object* object) {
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
}   // namespace f4m_140ab3900

// @f4 0x140ab39a0
namespace f4m_140ab39a0 {
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void FUN_140ab39a0(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->third);
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140ab39a0

// @f4 0x140ab3b20
namespace f4m_140ab3b20 {
// BSTValueEventSink<MultiActivateUseRolloverEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_MultiActivateUseRolloverEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<MultiActivateUseRolloverEvent> and of its base BSTEventSink<MultiActivateUseRolloverEvent> (src: RTTI)
extern const void* const DAT_142d192b0[];
extern const void* const DAT_142d19298[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66100;
// BSTEventSource<MultiActivateUseRolloverEvent>::UnregisterSink
void FUN_140ab5db0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<MultiActivateUseRolloverEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_MultiActivateUseRolloverEvent(BSTValueEventSink_MultiActivateUseRolloverEvent* sink)
{
    sink->vtable = DAT_142d192b0;
    if (DAT_145a66100) {
        FUN_140ab5db0(DAT_145a66100 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19298;
}
}   // namespace f4m_140ab3b20

// @f4 0x140ab3b70
namespace f4m_140ab3b70 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a660f8;

struct EventSource140ab3b70 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140ab3b70();
};
// BSTEventSource destructor.
void FUN_140ab3720(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ab3b70::FUN_140ab3b70()
{
    FUN_140ab3720(source);
    vftable = DAT_142c4b900;
    DAT_145a660f8 = NULL;
}
}   // namespace f4m_140ab3b70

// @f4 0x140ab3ba0
namespace f4m_140ab3ba0 {
namespace BSTGlobalEvent
{
// Event sent when singleton data managers shut down.  src: RTTI
struct KillSDMEvent;
}

// Receiver of events of type Event.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class KillSDMListener;

extern KillSDMListener* DAT_145a66108;

// Registers the listener as the single instance; clears the instance on destruction.
struct ListenerSingleton
{
    ~ListenerSingleton() { DAT_145a66108 = 0; }
};

struct ListenerData;

void FUN_140ab37c0(ListenerData* data) throw();

// Listener state torn down by its own routine.
struct ListenerData
{
    ~ListenerData() { FUN_140ab37c0(this); }

    uint8_t bytes[0x10];
};

// Singleton listener for the shutdown event.
class KillSDMListener : public ListenerSingleton, public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    void FUN_140ab3ba0();

    void* unk08;        // 0x08
    ListenerData data;  // 0x10
};

// Destructor: tears down the listener state and the sink, then clears the instance pointer.
void KillSDMListener::FUN_140ab3ba0()
{
    this->KillSDMListener::~KillSDMListener();
}
}   // namespace f4m_140ab3ba0

// @f4 0x140ab3bd0
namespace f4m_140ab3bd0 {
struct RegisteredObject140ab3bd0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ab3860(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a660f0;

void FUN_140ab3bd0(RegisteredObject140ab3bd0* self)
{
    FUN_140ab3860(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a660f0 = nullptr;
}
}   // namespace f4m_140ab3bd0

// @f4 0x140ab3c00
namespace f4m_140ab3c00 {
struct RegisteredObject140ab3c00 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ab3900(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66100;

void FUN_140ab3c00(RegisteredObject140ab3c00* self)
{
    FUN_140ab3900(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66100 = nullptr;
}
}   // namespace f4m_140ab3c00

// @f4 0x140ab3c30
namespace f4m_140ab3c30 {
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void FUN_140ab3c30(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->third);
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140ab3c30

// @f4 0x140ab3c80
namespace f4m_140ab3c80 {
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *) throw();
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
  ~Value() throw() {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform

class BSGFxDisplayObject {
public:
  virtual ~BSGFxDisplayObject() throw();
  char state[0x48];
};

class BSGFxShaderFXTarget {
public:
  virtual ~BSGFxShaderFXTarget() throw();
  char state[0xa8];
};

class ButtonHintBar : public BSGFxShaderFXTarget {
public:
  Scaleform::GFx::Value ButtonHintBarArgs;
  char state[0x10];
};

class ButtonHintData {
public:
  ~ButtonHintData() throw();
  char state[0x98];
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
};
template <class T> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<T> *apSink) throw();
  char state[0x58];
};
template <class T> class BSTGlobalEventSource {
public:
  char header[0x10];
  BSTEventSource<T> source;
};
template <class T> BSTGlobalEventSource<T> *GetGlobalEventSource() throw();

template <class T> class BSTOptional {
public:
  T value;
  bool bHasValue;
  __forceinline ~BSTOptional() throw() {
    if (bHasValue)
      bHasValue = false;
  }
};

template <class T> class BSTValueEventSink : public BSTEventSink<T> {
public:
  BSTOptional<typename T::value_type> optionalValue;
  bool eventReceived;
  unsigned dataLock[2];
  __forceinline ~BSTValueEventSink() throw() {
    if (BSTGlobalEventSource<T> *psource = GetGlobalEventSource<T>())
      psource->source.UnregisterSink(this);
  }
};

struct ApplyColorUpdateEvent;
class HUDRolloverStateEvent {
public:
  typedef char value_type[0x34];
};
struct HUDRolloverIsCrime {
  typedef bool value_type;
};
class ControlsRemappedEvent {
public:
  typedef bool value_type;
};
class MultiActivateUseRolloverEvent {
public:
  typedef unsigned value_type;
};

template <> BSTValueEventSink<HUDRolloverStateEvent>::~BSTValueEventSink() throw();

extern BSTGlobalEventSource<MultiActivateUseRolloverEvent> *DAT_145a66100;
extern BSTGlobalEventSource<ControlsRemappedEvent> *DAT_145a65870;
extern BSTGlobalEventSource<HUDRolloverIsCrime> *DAT_145a60d40;
template <> inline BSTGlobalEventSource<MultiActivateUseRolloverEvent> *GetGlobalEventSource() throw() { return DAT_145a66100; }
template <> inline BSTGlobalEventSource<ControlsRemappedEvent> *GetGlobalEventSource() throw() { return DAT_145a65870; }
template <> inline BSTGlobalEventSource<HUDRolloverIsCrime> *GetGlobalEventSource() throw() { return DAT_145a60d40; }

class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  virtual ~HUDComponentBase() throw();
  char state[0xa0];
};

class HUDRollover : public HUDComponentBase {
public:
  BSGFxShaderFXTarget RolloverName_tf;                                        // 0f8
  ButtonHintBar ButtonHintbar_mc;                                             // 1a8
  BSGFxShaderFXTarget LegendaryIcon_mc;                                       // 280
  BSGFxShaderFXTarget TaggedForSearchIcon_mc;                                 // 330
  ButtonHintData ActivateButton;                                              // 3e0
  ButtonHintData SecondaryButton;                                             // 478
  BSTValueEventSink<HUDRolloverStateEvent> CurrentRolloverState;              // 510
  BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;                      // 558
  BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;           // 570
  BSTValueEventSink<MultiActivateUseRolloverEvent> MultiActivateUseRollover;  // 588
};

template <class T> struct Owner {
  ~Owner() throw() {}
  T member;
};
// src: PC_PDB_2019 0x140ab3c80
template struct Owner<HUDRollover>;
}   // namespace f4m_140ab3c80

// @f4 0x140ab3e10
namespace f4m_140ab3e10 {
// src: reasoned name. A record of three parts.
struct ThreePartRecord_0_8_10 {
    void* part0;  // 0
    void* part8;  // 8
    void* part10;  // 10
};

void FUN_141b41e60(void* part);  // destroys one part

// src: reasoned name (one instance of a destructor, written out as a free function). Destroys the three parts, last first.
void FUN_140ab3e10(ThreePartRecord_0_8_10* record)
{
    FUN_141b41e60(&record->part10);
    FUN_141b41e60(&record->part8);
    FUN_141b41e60(&record->part0);
}
}   // namespace f4m_140ab3e10

// @f4 0x140ab3e40
namespace f4m_140ab3e40 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_140ab3550();
uint64_t FUN_140ab3ee0();

uint64_t FUN_140ab3e40(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    if (!(arg2 == arg1)) {
        const uint8_t value141 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
        if (!(value141 == 0)) {
            const uint8_t value201 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
            if (!(value201 == 0)) {
                FUN_140ab3ee0();
            } else {
                FUN_140ab3550();
                *reinterpret_cast<uint8_t*>(arg1 + 0x28) = 1;
            }
        } else {
            const uint8_t value581 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
            if (!(value581 == 0)) {
                FUN_141b41e60((arg1 + 16));
                FUN_141b41e60(arg1 + 0x8);
                FUN_141b41e60(arg1);
                *reinterpret_cast<uint8_t*>(arg1 + 0x28) = 0;
            }
        }
    }
    result = arg1;
    return result;
}
}   // namespace f4m_140ab3e40

// @f4 0x140ab3ee0
namespace f4m_140ab3ee0 {
void FUN_141b41ed0(void* string, const void* other);  // the string's assignment

// src: reasoned name. A record of three BSFixedStrings, five flag bytes and a word.
struct ThreeStringRecord {
    void* first;     // 00 (a BSFixedString)
    void* second;    // 08 (a BSFixedString)
    void* third;     // 10 (a BSFixedString)
    uint8_t flag18;  // 18
    uint8_t flag19;  // 19
    uint8_t flag1a;  // 1a
    uint8_t flag1b;  // 1b
    uint8_t flag1c;  // 1c
    char pad1d[3];   // 1d
    uint32_t word20; // 20
};

// src: reasoned name (the record's copy assignment, written out). Assigns the three strings and copies the rest member by
// member; returns this.
ThreeStringRecord* FUN_140ab3ee0(ThreeStringRecord* record, const ThreeStringRecord* other)
{
    FUN_141b41ed0(&record->first, &other->first);
    FUN_141b41ed0(&record->second, &other->second);
    FUN_141b41ed0(&record->third, &other->third);
    record->flag18 = other->flag18;
    record->flag19 = other->flag19;
    record->flag1a = other->flag1a;
    record->flag1b = other->flag1b;
    record->flag1c = other->flag1c;
    record->word20 = other->word20;
    return record;
}
}   // namespace f4m_140ab3ee0
