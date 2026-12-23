// src/f4staging/f4blk_140a80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a85010
namespace f4m_140a85010 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP* a, const BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray& array, BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*& key, BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a85010

// @f4 0x140a85070
namespace f4m_140a85070 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray& array, BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a85070

// @f4 0x140a850d0
namespace f4m_140a850d0 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP>*, BSTEventSink<ObjectivesInWayOfXP>*>: tells whether two items are the same.
struct BSTEventSinkObjectivesInWayOfXPEqualFunctor {
    bool operator()(const BSTEventSinkObjectivesInWayOfXP* a, const BSTEventSinkObjectivesInWayOfXP* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkObjectivesInWayOfXPPtrArray& array, BSTEventSinkObjectivesInWayOfXP*& key, BSTEventSinkObjectivesInWayOfXPEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkObjectivesInWayOfXP**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a850d0

// @f4 0x140a85130
namespace f4m_140a85130 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkObjectivesInWayOfXPPtrArray& array, BSTEventSinkObjectivesInWayOfXP*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkObjectivesInWayOfXP**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a85130

// @f4 0x140a85190
namespace f4m_140a85190 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64c08;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64e10;
Owner* FUN_140a6b850(Pool* pool, Part* part);
void FUN_140a87700(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a85190(Item* item)
{
    if (!DAT_145a64c08)
        DAT_145a64c08 = FUN_140a6b850(&DAT_145a64e10, &DAT_1458cec18->part);
    FUN_140a87700(&DAT_145a64c08->part, item);
}
}   // namespace f4m_140a85190

// @f4 0x140a851e0
namespace f4m_140a851e0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64c00;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64da0;
Owner* FUN_140a6b900(Pool* pool, Part* part);
void FUN_140a87a00(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a851e0(Item* item)
{
    if (!DAT_145a64c00)
        DAT_145a64c00 = FUN_140a6b900(&DAT_145a64da0, &DAT_1458cec18->part);
    FUN_140a87a00(&DAT_145a64c00->part, item);
}
}   // namespace f4m_140a851e0

// @f4 0x140a85230
namespace f4m_140a85230 {
struct Manager140a85230 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a85230 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a85230* DAT_145a64c10;
extern Source140a85230* DAT_1458cec18;
extern char DAT_145a64e80[];
Manager140a85230* FUN_140a6ba60(void* storage, void* source);
void FUN_140a87d00(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a85230(void* item)
{
    Manager140a85230* manager = DAT_145a64c10;
    if (manager == NULL)
    {
        manager = FUN_140a6ba60(DAT_145a64e80, DAT_1458cec18->data);
        DAT_145a64c10 = manager;
    }
    FUN_140a87d00(manager->items, item);
}
}   // namespace f4m_140a85230

// @f4 0x140a85280
namespace f4m_140a85280 {
struct Manager140a85280 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a85280 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a85280* DAT_145a64c18;
extern Source140a85280* DAT_1458cec18;
extern char DAT_145a64ef0[];
Manager140a85280* FUN_140a6bb10(void* storage, void* source);
void FUN_140a88000(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a85280(void* item)
{
    Manager140a85280* manager = DAT_145a64c18;
    if (manager == NULL)
    {
        manager = FUN_140a6bb10(DAT_145a64ef0, DAT_1458cec18->data);
        DAT_145a64c18 = manager;
    }
    FUN_140a88000(manager->items, item);
}
}   // namespace f4m_140a85280

// @f4 0x140a852d0
namespace f4m_140a852d0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65708;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65780;
Owner* FUN_140a85d10(Pool* pool, Part* part);
void FUN_140a88300(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a852d0(Item* item)
{
    if (!DAT_145a65708)
        DAT_145a65708 = FUN_140a85d10(&DAT_145a65780, &DAT_1458cec18->part);
    FUN_140a88300(&DAT_145a65708->part, item);
}
}   // namespace f4m_140a852d0

// @f4 0x140a85550
namespace f4m_140a85550 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a85550(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a85550

// @f4 0x140a85570
namespace f4m_140a85570 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a85570(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a85570

// @f4 0x140a85590
namespace f4m_140a85590 {
void FUN_141b10d00(void*);

void* FUN_140a85590(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140a85590

// @f4 0x140a856b0
namespace f4m_140a856b0 {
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
struct LockedLists140A856B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A856B0();
};

// Starts unlocked with empty lists.
LockedLists140A856B0::LockedLists140A856B0() : flag(false)
{
}
}   // namespace f4m_140a856b0

// @f4 0x140a85720
namespace f4m_140a85720 {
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
struct LockedLists140A85720 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A85720();
};

// Starts unlocked with empty lists.
LockedLists140A85720::LockedLists140A85720() : flag(false)
{
}
}   // namespace f4m_140a85720

// @f4 0x140a85790
namespace f4m_140a85790 {
// src: reasoned name. An optional pair of strings: both strings and whether there are any (+0x10).
struct OptionalStringPairCopy {
    void* first;   // 00
    void* second;  // 08
    bool present;  // 10
};

void FUN_141b42770(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of an optional's copy constructor, written out as a free function). Copies both
// strings when the other has a value; returns the copy.
OptionalStringPairCopy* FUN_140a85790(OptionalStringPairCopy* optional, const OptionalStringPairCopy* other)
{
    optional->present = false;
    if (other->present) {
        FUN_141b42770(&optional->first, &other->first);
        FUN_141b42770(&optional->second, &other->second);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140a85790

// @f4 0x140a857d0
namespace f4m_140a857d0 {
struct Optional_140a857d0;
void FUN_141b42770(Optional_140a857d0* target, const Optional_140a857d0* source); // copies the value's first member

// An optional value: two flag bytes after the value's first member, engaged flag at 0x10.
struct Optional_140a857d0
{
    Optional_140a857d0* FUN_140a857d0(const Optional_140a857d0* other); // copy constructor

    // The value.
    struct Value
    {
        void CopyFrom(const Value& other)
        {
            FUN_141b42770((Optional_140a857d0*)this, (const Optional_140a857d0*)&other);
            a = other.a;
            b = other.b;
        }

        uint8_t unk00[8];
        uint8_t a; // 0x08
        uint8_t b; // 0x09
    } value;
    uint8_t unk0A[6];
    bool    engaged; // 0x10
};

Optional_140a857d0* Optional_140a857d0::FUN_140a857d0(const Optional_140a857d0* other)
{
    engaged = false;
    if (other->engaged)
    {
        value.CopyFrom(other->value);
        engaged = true;
    }
    return this;
}
}   // namespace f4m_140a857d0

// @f4 0x140a858f0
namespace f4m_140a858f0 {
void FUN_141b10d00(void*);

void* FUN_140a858f0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140a858f0

// @f4 0x140a85920
namespace f4m_140a85920 {
// vtable of BSTValueEventSink<HUDNotificationDisplayEvent> (src: RTTI)
extern const void* const DAT_142d182a8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a85920 {
    const void* const* vtable;
    SinkVtableSlot140a85920() : vtable(DAT_142d182a8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a85920 {
    bool value;
    SinkFlag140a85920() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a85920 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a85920() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDNotificationDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDNotificationDisplayEvent {
public: // members
    BSTValueEventSink_HUDNotificationDisplayEvent();

    SinkVtableSlot140a85920 vtable;
    uint8_t value[16];
    SinkFlag140a85920 hasValue;
    uint8_t pad19[7];
    SinkFlag140a85920 pending;
    uint8_t pad21[7];
    SinkLock140a85920 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64c38;
extern char* DAT_145a64c08;
extern uint8_t DAT_145a650b0[];
extern uint8_t DAT_145a64e10[];
extern char* DAT_1458cec18;
char* FUN_140a6bc70(void* storage, void* heap);
char* FUN_140a6b850(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a88ea0(void* source, BSTValueEventSink_HUDNotificationDisplayEvent* sink);
void FUN_140a87700(void* source, BSTValueEventSink_HUDNotificationDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDNotificationDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDNotificationDisplayEvent::BSTValueEventSink_HUDNotificationDisplayEvent()
{
    char* source = DAT_145a64c38;
    if (!source) {
        source = FUN_140a6bc70(DAT_145a650b0, DAT_1458cec18 + 0x10);
        DAT_145a64c38 = source;
    }
    FUN_140a88ea0(source + 0x10, this);
    BSTValueEventSink_HUDNotificationDisplayEvent* self = this;
    char* requests = DAT_145a64c08;
    if (!requests) {
        requests = FUN_140a6b850(DAT_145a64e10, DAT_1458cec18 + 0x10);
        DAT_145a64c08 = requests;
    }
    FUN_140a87700(requests + 0x10, &self);
}
}   // namespace f4m_140a85920

// @f4 0x140a859d0
namespace f4m_140a859d0 {
// vtable of BSTValueEventSink<HUDObjectiveDisplayEvent> (src: RTTI)
extern const void* const DAT_142d181d8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a859d0 {
    const void* const* vtable;
    SinkVtableSlot140a859d0() : vtable(DAT_142d181d8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a859d0 {
    bool value;
    SinkFlag140a859d0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a859d0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a859d0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDObjectiveDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDObjectiveDisplayEvent {
public: // members
    BSTValueEventSink_HUDObjectiveDisplayEvent();

    SinkVtableSlot140a859d0 vtable;
    uint8_t value[16];
    SinkFlag140a859d0 hasValue;
    uint8_t pad19[7];
    SinkFlag140a859d0 pending;
    uint8_t pad21[7];
    SinkLock140a859d0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64c30;
extern char* DAT_145a64c00;
extern uint8_t DAT_145a65040[];
extern uint8_t DAT_145a64da0[];
extern char* DAT_1458cec18;
char* FUN_140a6bd20(void* storage, void* heap);
char* FUN_140a6b900(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a89050(void* source, BSTValueEventSink_HUDObjectiveDisplayEvent* sink);
void FUN_140a87a00(void* source, BSTValueEventSink_HUDObjectiveDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDObjectiveDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDObjectiveDisplayEvent::BSTValueEventSink_HUDObjectiveDisplayEvent()
{
    char* source = DAT_145a64c30;
    if (!source) {
        source = FUN_140a6bd20(DAT_145a65040, DAT_1458cec18 + 0x10);
        DAT_145a64c30 = source;
    }
    FUN_140a89050(source + 0x10, this);
    BSTValueEventSink_HUDObjectiveDisplayEvent* self = this;
    char* requests = DAT_145a64c00;
    if (!requests) {
        requests = FUN_140a6b900(DAT_145a64da0, DAT_1458cec18 + 0x10);
        DAT_145a64c00 = requests;
    }
    FUN_140a87a00(requests + 0x10, &self);
}
}   // namespace f4m_140a859d0

// @f4 0x140a85a80
namespace f4m_140a85a80 {
// Value event ShowingExperienceEvent.  src: RTTI
class ShowingExperienceEvent {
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

extern GlobalEventSourceHolder* DAT_145a64c40;
extern GlobalEventSourceHolder* DAT_145a64c10;
extern char DAT_145a65120[];
extern char DAT_145a64e80[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a6be80(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a6ba60(void* buffer, void* manager);
void FUN_140a89200(void* source, BSTEventSink<ShowingExperienceEvent>* sink);
void FUN_140a87d00(void* source, BSTValueRequestEvent<ShowingExperienceEvent>* event);

template <>
BSTValueEventSink<ShowingExperienceEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a64c40;
    if (!holder) {
        holder = FUN_140a6be80(DAT_145a65120, DAT_1458cec18 + 0x10);
        DAT_145a64c40 = holder;
    }
    FUN_140a89200(holder->source, this);

    BSTValueRequestEvent<ShowingExperienceEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a64c10;
    if (!requestHolder) {
        requestHolder = FUN_140a6ba60(DAT_145a64e80, DAT_1458cec18 + 0x10);
        DAT_145a64c10 = requestHolder;
    }
    FUN_140a87d00(requestHolder->source, &request);
}
}   // namespace f4m_140a85a80

// @f4 0x140a85b30
namespace f4m_140a85b30 {
// The event type the source holds.  src: RTTI
class CanDisplayNextHUDObjective {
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

extern EventHub* DAT_145a64c20;
extern char DAT_145a64f60;
extern HubKey* DAT_1458cec18;
EventHub* FUN_140a6b7a0(void* storage, void* key);
void FUN_140a88b40(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void FUN_140a86f80(BSTValueEventSource<CanDisplayNextHUDObjective>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<CanDisplayNextHUDObjective>::BSTValueEventSource(const CanDisplayNextHUDObjective& initial)
    : current(initial)
{
    if (!DAT_145a64c20)
        DAT_145a64c20 = FUN_140a6b7a0(&DAT_145a64f60, DAT_1458cec18->key);
    FUN_140a88b40(DAT_145a64c20->dispatcher, this);
    FUN_140a86f80(this);
}
}   // namespace f4m_140a85b30

// @f4 0x140a85bb0
namespace f4m_140a85bb0 {
// The event type the source holds.  src: RTTI
class ObjectivesInWayOfXP {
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

extern EventHub* DAT_145a65700;
extern char DAT_145a65710;
extern HubKey* DAT_1458cec18;
EventHub* FUN_140a85c60(void* storage, void* key);
void FUN_140a88cf0(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void FUN_140a87050(BSTValueEventSource<ObjectivesInWayOfXP>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<ObjectivesInWayOfXP>::BSTValueEventSource(const ObjectivesInWayOfXP& initial)
    : current(initial)
{
    if (!DAT_145a65700)
        DAT_145a65700 = FUN_140a85c60(&DAT_145a65710, DAT_1458cec18->key);
    FUN_140a88cf0(DAT_145a65700->dispatcher, this);
    FUN_140a87050(this);
}
}   // namespace f4m_140a85bb0

// @f4 0x140a85dc0
namespace f4m_140a85dc0 {
// src: reasoned name. An optional pair of strings (flag at +0x10) followed by a byte at +0x18.
struct OptionalStringPairWithByte {
    void* first;      // 00
    void* second;     // 08
    bool present;     // 10
    char unk11[7];    // 11
    uint8_t trailing; // 18
};

void FUN_141b42770(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings when
// the other has a value, then the trailing byte; returns the copy.
OptionalStringPairWithByte* FUN_140a85dc0(OptionalStringPairWithByte* optional, const OptionalStringPairWithByte* other)
{
    optional->present = false;
    if (other->present) {
        FUN_141b42770(&optional->first, &other->first);
        FUN_141b42770(&optional->second, &other->second);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140a85dc0

// @f4 0x140a85e20
namespace f4m_140a85e20 {
struct FlagsRecordB;

void FUN_141b42770(FlagsRecordB* self, const FlagsRecordB* rhs);

struct FlagsRecordB {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint8_t hasValue;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t flag18;
};

static inline void CopyTwoFlags_140a85e20(FlagsRecordB* dst, const FlagsRecordB* src)
{
    dst->unk08 = src->unk08;
    dst->unk09 = src->unk09;
}

FlagsRecordB* FUN_140a85e20(FlagsRecordB* self, const FlagsRecordB* rhs)
{
    uint8_t* present = &self->hasValue;
    *present = 0;
    if (rhs->hasValue != 0)
    {
        FUN_141b42770(self, rhs);
        CopyTwoFlags_140a85e20(self, rhs);
        *present = 1;
    }
    self->flag18 = rhs->flag18;
    return self;
}
}   // namespace f4m_140a85e20

// @f4 0x140a85ef0
namespace f4m_140a85ef0 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a85ef0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::FUN_140a85ef0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a85ef0

// @f4 0x140a85f30
namespace f4m_140a85f30 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a85f30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkObjectivesInWayOfXPPtrArray::FUN_140a85f30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a85f30

// @f4 0x140a85f70
namespace f4m_140a85f70 {
struct Item_140a85f70
{
    virtual void* Delete(uint32_t flags);
};

struct SmallArray_140a85f70
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        Item_140a85f70* local[8];
        Item_140a85f70** heap;
    };
    BSTArrayBase base;          // 0x48

    void FUN_140a85f70();
};

void FUN_141b11be0(void* self);
void FUN_141b10fc0(BSTArrayBase* base);

void SmallArray_140a85f70::FUN_140a85f70()
{
    uint32_t inl = capacityAndFlags >> 31;
    Item_140a85f70** first = local;
    if (!inl)
        first = heap;
    if (first)
    {
        uint32_t count = base.size;
        Item_140a85f70** items = local;
        if (!inl)
            items = heap;
        if (count != 0)
        {
            for (uint64_t i = count; i != 0; --i, ++items)
            {
                if (*items)
                    (*items)->Delete(1);
            }
        }
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140a85f70
