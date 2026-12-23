// src/f4staging/f4blk_140a00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140a04020
namespace f4m_140a04020 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a048b0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a602b0;   // the static object
extern LazyResult* DAT_145a601c8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a04020(LazyArgument* argument)
{
    if (!DAT_145a601c8) {
        DAT_145a601c8 = FUN_140a048b0(&DAT_145a602b0, argument);
    }
}
}   // namespace f4m_140a04020

// @f4 0x140a04050
namespace f4m_140a04050 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a04960(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60240;   // the static object
extern LazyResult* DAT_145a601c0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a04050(LazyArgument* argument)
{
    if (!DAT_145a601c0) {
        DAT_145a601c0 = FUN_140a04960(&DAT_145a60240, argument);
    }
}
}   // namespace f4m_140a04050

// @f4 0x140a04080
namespace f4m_140a04080 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a04080(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a04080

// @f4 0x140a040e0
namespace f4m_140a040e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a040e0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a040e0

// @f4 0x140a04140
namespace f4m_140a04140 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a04140(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a04140

// @f4 0x140a041a0
namespace f4m_140a041a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a041a0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a041a0

// @f4 0x140a04200
namespace f4m_140a04200 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a04200(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a04200

// @f4 0x140a04260
namespace f4m_140a04260 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a04260(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a04260

// @f4 0x140a042c0
namespace f4m_140a042c0 {
// 0x140a042c0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a601c8;
extern "C" char DAT_145a602b0;
extern "C" void* DAT_1458cec18;
extern "C" void* FUN_140a048b0(void*, void*);
extern "C" void FUN_140a05c10(void*, void*);

void FUN_140a042c0(void* self) {
    void* p = DAT_145a601c8;
    if (!p) {
        p = FUN_140a048b0(&DAT_145a602b0, (char*)DAT_1458cec18 + 0x10);
        DAT_145a601c8 = p;
    }
    FUN_140a05c10((char*)p + 0x10, self);
}
}   // namespace f4m_140a042c0

// @f4 0x140a04400
namespace f4m_140a04400 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a04400(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a04400

// @f4 0x140a04420
namespace f4m_140a04420 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a04420(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a04420

// @f4 0x140a04440
namespace f4m_140a04440 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a04440(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a04440

// @f4 0x140a044a0
namespace f4m_140a044a0 {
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
struct LockedLists140A044A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A044A0();
};

// Starts unlocked with empty lists.
LockedLists140A044A0::LockedLists140A044A0() : flag(false)
{
}
}   // namespace f4m_140a044a0

// @f4 0x140a04510
namespace f4m_140a04510 {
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
struct LockedLists140A04510 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A04510();
};

// Starts unlocked with empty lists.
LockedLists140A04510::LockedLists140A04510() : flag(false)
{
}
}   // namespace f4m_140a04510

// @f4 0x140a04580
namespace f4m_140a04580 {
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
struct LockedLists140A04580 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A04580();
};

// Starts unlocked with empty lists.
LockedLists140A04580::LockedLists140A04580() : flag(false)
{
}
}   // namespace f4m_140a04580

// @f4 0x140a04740
namespace f4m_140a04740 {
// Value event for the wide subtitle display.  src: RTTI
class ShowingWideSubtitleEvent {
public:
    bool showing;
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

extern GlobalEventSourceHolder* DAT_145a601c0;
extern GlobalEventSourceHolder* DAT_145a601c8;
extern char DAT_145a60240[];
extern char DAT_145a602b0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a04960(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a048b0(void* buffer, void* manager);
void FUN_140a063d0(void* source, BSTEventSink<ShowingWideSubtitleEvent>* sink);
void FUN_140a05c10(void* source, BSTValueRequestEvent<ShowingWideSubtitleEvent>* event);

template <>
BSTValueEventSink<ShowingWideSubtitleEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a601c0;
    if (!holder) {
        holder = FUN_140a04960(DAT_145a60240, DAT_1458cec18 + 0x10);
        DAT_145a601c0 = holder;
    }
    FUN_140a063d0(holder->source, this);

    BSTValueRequestEvent<ShowingWideSubtitleEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a601c8;
    if (!requestHolder) {
        requestHolder = FUN_140a048b0(DAT_145a602b0, DAT_1458cec18 + 0x10);
        DAT_145a601c8 = requestHolder;
    }
    FUN_140a05c10(requestHolder->source, &request);
}
}   // namespace f4m_140a04740

// @f4 0x140a04a40
namespace f4m_140a04a40 {
struct BSTEventSinkMeleeAttackJustReleasedEvent;  // BSTEventSink<MeleeAttackJustReleasedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMeleeAttackJustReleasedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a04a40();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMeleeAttackJustReleasedEventPtrArray::FUN_140a04a40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a04a40

// @f4 0x140a04a80
namespace f4m_140a04a80 {
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a04a80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray::FUN_140a04a80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a04a80

// @f4 0x140a04ac0
namespace f4m_140a04ac0 {
struct BSTEventSinkShowingWideSubtitleEvent;  // BSTEventSink<ShowingWideSubtitleEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingWideSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a04ac0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingWideSubtitleEventPtrArray::FUN_140a04ac0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a04ac0

// @f4 0x140a04b00
namespace f4m_140a04b00 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140a04b00(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 8;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140a04b00

// @f4 0x140a04bb0
namespace f4m_140a04bb0 {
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
    void FUN_140a04bb0();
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

void ObjectStub::FUN_140a04bb0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a04bb0

// @f4 0x140a04c50
namespace f4m_140a04c50 {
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
    void FUN_140a04c50();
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

void ObjectStub::FUN_140a04c50()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a04c50

// @f4 0x140a04cf0
namespace f4m_140a04cf0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t count;
};

void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(ArrayCount* count);
void FUN_141b11250(ArrayStorage* storage);

struct OwnedArray
{
    ArrayStorage storage;
    ArrayCount size;

    void Destroy()
    {
        if (storage.entries)
        {
            FUN_141b111f0(&storage);
            size.count = 0;
        }
        FUN_141b10fc0(&size);
        FUN_141b11250(&storage);
    }
};

struct ArrayGroup
{
    void* vtable;
    OwnedArray first;
    OwnedArray second;
    OwnedArray third;
};

void FUN_140a04cf0(ArrayGroup* group)
{
    group->third.Destroy();
    group->second.Destroy();
    group->first.Destroy();
}
}   // namespace f4m_140a04cf0

// @f4 0x140a04d90
namespace f4m_140a04d90 {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void FUN_141b427e0(Object* object);

void FUN_140a04d90(Object* object)
{
    if (object->unknown008 != 0)
    {
        FUN_141b427e0(object);
        object->unknown008 = 0;
    }
}
}   // namespace f4m_140a04d90

// @f4 0x140a04e40
namespace f4m_140a04e40 {
// BSTValueEventSink<ShowingWideSubtitleEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingWideSubtitleEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingWideSubtitleEvent> and of its base BSTEventSink<ShowingWideSubtitleEvent> (src: RTTI)
extern const void* const DAT_142d136b8[];
extern const void* const DAT_142d136a0[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a601c0;
// BSTEventSource<ShowingWideSubtitleEvent>::UnregisterSink
void FUN_140a06860(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingWideSubtitleEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingWideSubtitleEvent(BSTValueEventSink_ShowingWideSubtitleEvent* sink)
{
    sink->vtable = DAT_142d136b8;
    if (DAT_145a601c0) {
        FUN_140a06860(DAT_145a601c0 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d136a0;
}
}   // namespace f4m_140a04e40

// @f4 0x140a04e90
namespace f4m_140a04e90 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a601b8;

struct EventSource140a04e90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a04e90();
};
// BSTEventSource destructor.
void FUN_140a04bb0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a04e90::FUN_140a04e90()
{
    FUN_140a04bb0(source);
    vftable = DAT_142c4b900;
    DAT_145a601b8 = NULL;
}
}   // namespace f4m_140a04e90

// @f4 0x140a04ec0
namespace f4m_140a04ec0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a601c8;

struct EventSource140a04ec0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a04ec0();
};
// BSTEventSource destructor.
void FUN_140a04c50(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a04ec0::FUN_140a04ec0()
{
    FUN_140a04c50(source);
    vftable = DAT_142c4b900;
    DAT_145a601c8 = NULL;
}
}   // namespace f4m_140a04ec0

// @f4 0x140a04ef0
namespace f4m_140a04ef0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a601c0;

struct EventSource140a04ef0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a04ef0();
};
// BSTEventSource destructor.
void FUN_140a04cf0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a04ef0::FUN_140a04ef0()
{
    FUN_140a04cf0(source);
    vftable = DAT_142c4b900;
    DAT_145a601c0 = NULL;
}
}   // namespace f4m_140a04ef0

// @f4 0x140a04f50
namespace f4m_140a04f50 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140a04f50 {
    char unk0[0x330];  // 0
    char part330[8];    // 330
    char unk338[0xa8];  // 338
    char part3e0[8];    // 3e0
    char part3e8[8];    // 3e8
    char part3f0[8];    // 3f0
};

void FUN_141b41e60(void* part);  // destroys one member
void FUN_1420f16d0(void* part);  // destroys one member
void FUN_140a05030(MemberChain_140a04f50* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void FUN_140a04f50(MemberChain_140a04f50* object)
{
    FUN_141b41e60(object->part3f0);
    FUN_141b41e60(object->part3e8);
    FUN_141b41e60(object->part3e0);
    FUN_1420f16d0(object->part330);
    FUN_140a05030(object);
}
}   // namespace f4m_140a04f50

// @f4 0x140a04fa0
namespace f4m_140a04fa0 {
struct Object_140a04fa0;
struct Object2_140a04fa0;

struct Object_140a04fa0
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

struct Object2_140a04fa0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void FUN_141b10fc0(void*);
void FUN_141b111f0(Object2_140a04fa0*);
void FUN_141b11250(Object2_140a04fa0*);
void FUN_141b41e60(void*);
void FUN_1420f16d0(Object_140a04fa0*);

void FUN_140a04fa0(Object_140a04fa0* apArg1)
{
    Object2_140a04fa0* sub = (Object2_140a04fa0*)&apArg1->mc8;
    void* value7 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value6 = sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_1420f16d0(apArg1);
}
}   // namespace f4m_140a04fa0
