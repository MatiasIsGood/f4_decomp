// src/f4staging/f4blk_140ad0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ad6000
namespace f4m_140ad6000 {
extern unsigned char DAT_145a669e0[];
extern void* DAT_145a66968;
void* FUN_140ad6b20(void*, void*);

void FUN_140ad6000(void* apArg1)
{
    if (DAT_145a66968 == 0)
    {
        DAT_145a66968 = FUN_140ad6b20(DAT_145a669e0, apArg1);
    }
}
}   // namespace f4m_140ad6000

// @f4 0x140ad6030
namespace f4m_140ad6030 {
extern unsigned char DAT_145a66970[];
extern void* DAT_145a66960;
void* FUN_140ad6a70(void*, void*);

void FUN_140ad6030(void* apArg1)
{
    if (DAT_145a66960 == 0)
    {
        DAT_145a66960 = FUN_140ad6a70(DAT_145a66970, apArg1);
    }
}
}   // namespace f4m_140ad6030

// @f4 0x140ad6060
namespace f4m_140ad6060 {
extern unsigned char DAT_145a669e0[];
extern void* DAT_145a66968;
void* FUN_140ad6b20(void*, void*);

void FUN_140ad6060(void* apArg1)
{
    if (DAT_145a66968 == 0)
    {
        DAT_145a66968 = FUN_140ad6b20(DAT_145a669e0, apArg1);
    }
}
}   // namespace f4m_140ad6060

// @f4 0x140ad6090
namespace f4m_140ad6090 {
namespace Scaleform
{
namespace GFx
{

struct Value
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    uint64_t mValue;
    uint64_t DataAux;
};

}
}

struct UsesBSGFXFunctionHandler
{
    uint64_t data20;
    uint64_t data28;
    uint64_t data30;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    Scaleform::GFx::Value InvokeAndReturnT(const char* apMemberName);
};

extern "C" void FUN_140a41b80(void* array);
extern "C" void FUN_1420b9c30(void* objectInterface, Scaleform::GFx::Value* value, void* data);
extern "C" void FUN_1420b9c80(void* objectInterface, Scaleform::GFx::Value* value, void* data);
extern "C" void FUN_1420f06d0(Scaleform::GFx::Value* value);
extern "C" bool FUN_1420f0aa0(BSGFxObject* obj, const char* memberName, Scaleform::GFx::Value* value);

// src: PC_PDB_2019 0x140ad6090
Scaleform::GFx::Value BSGFxObject::InvokeAndReturnT(const char* apMemberName)
{
    Scaleform::GFx::Value gfxReturn;
    uint8_t reserved[0x20];
    FUN_1420f06d0(&gfxReturn);
    FUN_1420f0aa0(this, apMemberName, &gfxReturn);

    Scaleform::GFx::Value result;
    uint32_t type = gfxReturn.Type;
    uint64_t value = gfxReturn.mValue;
    uint64_t dataAux = gfxReturn.DataAux;

    result.Type = type;
    result.pObjectInterface = nullptr;
    result.mValue = value;
    result.DataAux = dataAux;

    uint32_t flags = type;
    flags >>= 6;
    if (static_cast<uint8_t>(flags) & 1)
    {
        result.pObjectInterface = gfxReturn.pObjectInterface;
        FUN_1420b9c30(gfxReturn.pObjectInterface, &result, reinterpret_cast<void*>(gfxReturn.mValue));
    }

    FUN_140a41b80(reserved);

    flags = gfxReturn.Type;
    flags >>= 6;
    if (static_cast<uint8_t>(flags) & 1)
    {
        FUN_1420b9c80(gfxReturn.pObjectInterface, &gfxReturn, reinterpret_cast<void*>(gfxReturn.mValue));
    }

    return result;
}
}   // namespace f4m_140ad6090

// @f4 0x140ad6210
namespace f4m_140ad6210 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent* a, const BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*& key, BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ad6210

// @f4 0x140ad6270
namespace f4m_140ad6270 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ad6270

// @f4 0x140ad62d0
namespace f4m_140ad62d0 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTEventSink<HUDSubtitleDisplayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDSubtitleDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDSubtitleDisplayEvent* a, const BSTEventSinkHUDSubtitleDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDSubtitleDisplayEventPtrArray& array, BSTEventSinkHUDSubtitleDisplayEvent*& key, BSTEventSinkHUDSubtitleDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDSubtitleDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ad62d0

// @f4 0x140ad6330
namespace f4m_140ad6330 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDSubtitleDisplayEventPtrArray& array, BSTEventSinkHUDSubtitleDisplayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDSubtitleDisplayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ad6330

// @f4 0x140ad6390
namespace f4m_140ad6390 {
struct Manager140ad6390 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ad6390 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ad6390* DAT_145a66960;
extern Source140ad6390* DAT_1458cec18;
extern char DAT_145a66970[];
Manager140ad6390* FUN_140ad6a70(void* storage, void* source);
void FUN_140ad7f20(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ad6390(void* item)
{
    Manager140ad6390* manager = DAT_145a66960;
    if (manager == NULL)
    {
        manager = FUN_140ad6a70(DAT_145a66970, DAT_1458cec18->data);
        DAT_145a66960 = manager;
    }
    FUN_140ad7f20(manager->items, item);
}
}   // namespace f4m_140ad6390

// @f4 0x140ad63e0
namespace f4m_140ad63e0 {
struct Manager140ad63e0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ad63e0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ad63e0* DAT_145a60a38;
extern Source140ad63e0* DAT_1458cec18;
extern char DAT_145a60a50[];
Manager140ad63e0* FUN_140a1e4f0(void* storage, void* source);
void FUN_140ad8220(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ad63e0(void* item)
{
    Manager140ad63e0* manager = DAT_145a60a38;
    if (manager == NULL)
    {
        manager = FUN_140a1e4f0(DAT_145a60a50, DAT_1458cec18->data);
        DAT_145a60a38 = manager;
    }
    FUN_140ad8220(manager->items, item);
}
}   // namespace f4m_140ad63e0

// @f4 0x140ad6430
namespace f4m_140ad6430 {
struct Manager140ad6430 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ad6430 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ad6430* DAT_145a601c0;
extern Source140ad6430* DAT_1458cec18;
extern char DAT_145a60240[];
Manager140ad6430* FUN_140a04960(void* storage, void* source);
void FUN_140ad8520(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ad6430(void* item)
{
    Manager140ad6430* manager = DAT_145a601c0;
    if (manager == NULL)
    {
        manager = FUN_140a04960(DAT_145a60240, DAT_1458cec18->data);
        DAT_145a601c0 = manager;
    }
    FUN_140ad8520(manager->items, item);
}
}   // namespace f4m_140ad6430

// @f4 0x140ad6480
namespace f4m_140ad6480 {
struct Manager140ad6480 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ad6480 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ad6480* DAT_145a60a40;
extern Source140ad6480* DAT_1458cec18;
extern char DAT_145a60ac0[];
Manager140ad6480* FUN_140a1e440(void* storage, void* source);
void FUN_140ad8bb0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ad6480(void* item)
{
    Manager140ad6480* manager = DAT_145a60a40;
    if (manager == NULL)
    {
        manager = FUN_140a1e440(DAT_145a60ac0, DAT_1458cec18->data);
        DAT_145a60a40 = manager;
    }
    FUN_140ad8bb0(manager->items, item);
}
}   // namespace f4m_140ad6480

// @f4 0x140ad65d0
namespace f4m_140ad65d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ad65d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ad65d0

// @f4 0x140ad65f0
namespace f4m_140ad65f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ad65f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ad65f0

// @f4 0x140ad66a0
namespace f4m_140ad66a0 {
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
struct LockedLists140AD66A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AD66A0();
};

// Starts unlocked with empty lists.
LockedLists140AD66A0::LockedLists140AD66A0() : flag(false)
{
}
}   // namespace f4m_140ad66a0

// @f4 0x140ad6710
namespace f4m_140ad6710 {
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
struct LockedLists140AD6710 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AD6710();
};

// Starts unlocked with empty lists.
LockedLists140AD6710::LockedLists140AD6710() : flag(false)
{
}
}   // namespace f4m_140ad6710

// @f4 0x140ad6780
namespace f4m_140ad6780 {
// src: reasoned name. An optional pair of strings: both strings and whether there are any (+0x10).
struct OptionalStringPairCopy {
    void* first;   // 00
    void* second;  // 08
    bool present;  // 10
};

void FUN_141b42770(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of an optional's copy constructor, written out as a free function). Copies both
// strings when the other has a value; returns the copy.
OptionalStringPairCopy* FUN_140ad6780(OptionalStringPairCopy* optional, const OptionalStringPairCopy* other)
{
    optional->present = false;
    if (other->present) {
        FUN_141b42770(&optional->first, &other->first);
        FUN_141b42770(&optional->second, &other->second);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140ad6780

// @f4 0x140ad68b0
namespace f4m_140ad68b0 {
// vtable of BSTValueEventSink<HUDSubtitleDisplayEvent> (src: RTTI)
extern const void* const DAT_142d19a68[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ad68b0 {
    const void* const* vtable;
    SinkVtableSlot140ad68b0() : vtable(DAT_142d19a68) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ad68b0 {
    bool value;
    SinkFlag140ad68b0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ad68b0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ad68b0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDSubtitleDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDSubtitleDisplayEvent {
public: // members
    BSTValueEventSink_HUDSubtitleDisplayEvent();

    SinkVtableSlot140ad68b0 vtable;
    uint8_t value[16];
    SinkFlag140ad68b0 hasValue;
    uint8_t pad19[7];
    SinkFlag140ad68b0 pending;
    uint8_t pad21[7];
    SinkLock140ad68b0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a66968;
extern char* DAT_145a66960;
extern uint8_t DAT_145a669e0[];
extern uint8_t DAT_145a66970[];
extern char* DAT_1458cec18;
char* FUN_140ad6b20(void* storage, void* heap);
char* FUN_140ad6a70(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140ad8f10(void* source, BSTValueEventSink_HUDSubtitleDisplayEvent* sink);
void FUN_140ad7f20(void* source, BSTValueEventSink_HUDSubtitleDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDSubtitleDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDSubtitleDisplayEvent::BSTValueEventSink_HUDSubtitleDisplayEvent()
{
    char* source = DAT_145a66968;
    if (!source) {
        source = FUN_140ad6b20(DAT_145a669e0, DAT_1458cec18 + 0x10);
        DAT_145a66968 = source;
    }
    FUN_140ad8f10(source + 0x10, this);
    BSTValueEventSink_HUDSubtitleDisplayEvent* self = this;
    char* requests = DAT_145a66960;
    if (!requests) {
        requests = FUN_140ad6a70(DAT_145a66970, DAT_1458cec18 + 0x10);
        DAT_145a66960 = requests;
    }
    FUN_140ad7f20(requests + 0x10, &self);
}
}   // namespace f4m_140ad68b0

// @f4 0x140ad6960
namespace f4m_140ad6960 {
// The event type the source holds.  src: RTTI
class ShowingLongSubtitleEvent {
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

extern EventHub* DAT_145a60a40;
extern char DAT_145a60ac0;
extern HubKey* DAT_1458cec18;
EventHub* FUN_140a1e440(void* storage, void* key);
void FUN_140ad8bb0(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void FUN_140ad7970(BSTValueEventSource<ShowingLongSubtitleEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<ShowingLongSubtitleEvent>::BSTValueEventSource(const ShowingLongSubtitleEvent& initial)
    : current(initial)
{
    if (!DAT_145a60a40)
        DAT_145a60a40 = FUN_140a1e440(&DAT_145a60ac0, DAT_1458cec18->key);
    FUN_140ad8bb0(DAT_145a60a40->dispatcher, this);
    FUN_140ad7970(this);
}
}   // namespace f4m_140ad6960

// @f4 0x140ad69e0
namespace f4m_140ad69e0 {
// The event type the source holds.  src: RTTI
class ShowingWideSubtitleEvent {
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

extern EventHub* DAT_145a601c8;
extern char DAT_145a602b0;
extern HubKey* DAT_1458cec18;
EventHub* FUN_140a048b0(void* storage, void* key);
void FUN_140ad8d60(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void FUN_140ad7a40(BSTValueEventSource<ShowingWideSubtitleEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<ShowingWideSubtitleEvent>::BSTValueEventSource(const ShowingWideSubtitleEvent& initial)
    : current(initial)
{
    if (!DAT_145a601c8)
        DAT_145a601c8 = FUN_140a048b0(&DAT_145a602b0, DAT_1458cec18->key);
    FUN_140ad8d60(DAT_145a601c8->dispatcher, this);
    FUN_140ad7a40(this);
}
}   // namespace f4m_140ad69e0

// @f4 0x140ad6bd0
namespace f4m_140ad6bd0 {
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
OptionalStringPairWithByte* FUN_140ad6bd0(OptionalStringPairWithByte* optional, const OptionalStringPairWithByte* other)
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
}   // namespace f4m_140ad6bd0

// @f4 0x140ad6c30
namespace f4m_140ad6c30 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b42770(NiObject* object1, NiObject* object2);

NiObject* FUN_140ad6c30(NiObject* object1, NiObject* object2)
{
    FUN_141b42770(object1, object2);
    FUN_141b42770(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140ad6c30

// @f4 0x140ad6ca0
namespace f4m_140ad6ca0 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ad6ca0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::FUN_140ad6ca0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ad6ca0

// @f4 0x140ad6ce0
namespace f4m_140ad6ce0 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ad6ce0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDSubtitleDisplayEventPtrArray::FUN_140ad6ce0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ad6ce0

// @f4 0x140ad6db0
namespace f4m_140ad6db0 {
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
void FUN_140ad6db0(Object* object) {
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
}   // namespace f4m_140ad6db0

// @f4 0x140ad6e50
namespace f4m_140ad6e50 {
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
void FUN_140ad6e50(Object* object) {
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
}   // namespace f4m_140ad6e50

// @f4 0x140ad6ef0
namespace f4m_140ad6ef0 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ad6ef0(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140ad6ef0

// @f4 0x140ad6fe0
namespace f4m_140ad6fe0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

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

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingLongSubtitleEvent): the event; its value is one byte.
class ShowingLongSubtitleEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingLongSubtitleEvent>>* DAT_145a60a40;  // where requests come from

void FUN_140ad9390(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140ad7970(BSTValueEventSource<ShowingLongSubtitleEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingLongSubtitleEvent>::~BSTValueEventSource()
{
    if (DAT_145a60a40) {
        FUN_140ad9390(DAT_145a60a40->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140ad7970(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingLongSubtitleEvent>'s destructor, written out as a free function).
void FUN_140ad6fe0(BSTValueEventSource<ShowingLongSubtitleEvent>* source)
{
    source->BSTValueEventSource<ShowingLongSubtitleEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140ad6fe0
