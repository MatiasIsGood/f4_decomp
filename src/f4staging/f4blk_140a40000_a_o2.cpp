// src/f4staging/f4blk_140a40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a4a0d0
namespace f4m_140a4a0d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a4a0d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a4a0d0

// @f4 0x140a4a0f0
namespace f4m_140a4a0f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a4a0f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a4a0f0

// @f4 0x140a4a1c0
namespace f4m_140a4a1c0 {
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
struct LockedLists140A4A1C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A4A1C0();
};

// Starts unlocked with empty lists.
LockedLists140A4A1C0::LockedLists140A4A1C0() : flag(false)
{
}
}   // namespace f4m_140a4a1c0

// @f4 0x140a4a230
namespace f4m_140a4a230 {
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
struct LockedLists140A4A230 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A4A230();
};

// Starts unlocked with empty lists.
LockedLists140A4A230::LockedLists140A4A230() : flag(false)
{
}
}   // namespace f4m_140a4a230

// @f4 0x140a4a2e0
namespace f4m_140a4a2e0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140a4a2e0 {
    void* data;
};

struct FUN_140a4a2e0_Struct {
    BSFixedString_140a4a2e0 str0;
    BSFixedString_140a4a2e0 str8;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
};

extern "C" FUN_140a4a2e0_Struct* FUN_140a4a2e0(FUN_140a4a2e0_Struct* self, const FUN_140a4a2e0_Struct* other)
{
    self->unk18 = 0;
    FUN_141b41d70(&self->str0, &other->str0);
    FUN_141b41d70(&self->str8, &other->str8);
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a4a2e0

// @f4 0x140a4a410
namespace f4m_140a4a410 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140a4a2e0 {
    void* data;
};

struct FUN_140a4a2e0_Struct {
    BSFixedString_140a4a2e0 str0;
    BSFixedString_140a4a2e0 str8;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
};

extern "C" FUN_140a4a2e0_Struct* FUN_140a4a410(FUN_140a4a2e0_Struct* self, const FUN_140a4a2e0_Struct* other)
{
    self->unk18 = 0;
    FUN_141b41d70(&self->str0, &other->str0);
    FUN_141b41d70(&self->str8, &other->str8);
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a4a410

// @f4 0x140a4a470
namespace f4m_140a4a470 {
// Value event CanDisplayNextHUDMessage.  src: RTTI
class CanDisplayNextHUDMessage {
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

extern GlobalEventSourceHolder* DAT_145a61bb0;
extern GlobalEventSourceHolder* DAT_145a61b78;
extern char DAT_145a61fb0[];
extern char DAT_145a61ca0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a413d0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a41060(void* buffer, void* manager);
void FUN_140a4d270(void* source, BSTEventSink<CanDisplayNextHUDMessage>* sink);
void FUN_140a4bfa0(void* source, BSTValueRequestEvent<CanDisplayNextHUDMessage>* event);

template <>
BSTValueEventSink<CanDisplayNextHUDMessage>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a61bb0;
    if (!holder) {
        holder = FUN_140a413d0(DAT_145a61fb0, DAT_1458cec18 + 0x10);
        DAT_145a61bb0 = holder;
    }
    FUN_140a4d270(holder->source, this);

    BSTValueRequestEvent<CanDisplayNextHUDMessage> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a61b78;
    if (!requestHolder) {
        requestHolder = FUN_140a41060(DAT_145a61ca0, DAT_1458cec18 + 0x10);
        DAT_145a61b78 = requestHolder;
    }
    FUN_140a4bfa0(requestHolder->source, &request);
}
}   // namespace f4m_140a4a470

// @f4 0x140a4a520
namespace f4m_140a4a520 {
// Value event HasHUDMessagesEvent.  src: RTTI
class HasHUDMessagesEvent {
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

extern GlobalEventSourceHolder* DAT_145a61bb8;
extern GlobalEventSourceHolder* DAT_145a61b70;
extern char DAT_145a62020[];
extern char DAT_145a61c30[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a415e0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a41270(void* buffer, void* manager);
void FUN_140a4d420(void* source, BSTEventSink<HasHUDMessagesEvent>* sink);
void FUN_140a4c2a0(void* source, BSTValueRequestEvent<HasHUDMessagesEvent>* event);

template <>
BSTValueEventSink<HasHUDMessagesEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a61bb8;
    if (!holder) {
        holder = FUN_140a415e0(DAT_145a62020, DAT_1458cec18 + 0x10);
        DAT_145a61bb8 = holder;
    }
    FUN_140a4d420(holder->source, this);

    BSTValueRequestEvent<HasHUDMessagesEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a61b70;
    if (!requestHolder) {
        requestHolder = FUN_140a41270(DAT_145a61c30, DAT_1458cec18 + 0x10);
        DAT_145a61b70 = requestHolder;
    }
    FUN_140a4c2a0(requestHolder->source, &request);
}
}   // namespace f4m_140a4a520

// @f4 0x140a4a5d0
namespace f4m_140a4a5d0 {
extern "C" void* DAT_142d16b20[];
extern "C" uint8_t* DAT_145a61b98;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a61e60[];
extern "C" uint8_t* FUN_140a41110(void* guard, uint8_t* arg);
extern "C" void FUN_140a4d0c0(void* mgrPlus10, void* self);
extern "C" void FUN_140a4b750(void* self);

struct LockFields_140a4a5d0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a4a5d0() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a4a5d0 {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase_140a4a5d0() { flag = 0; }
};

struct EventSink_140a4a5d0 {
    void* vtbl;
    EventSink_140a4a5d0() { vtbl = DAT_142d16b20; }
};

struct EventSource_140a4a5d0 : EventSink_140a4a5d0, PadBase_140a4a5d0 {
    uint8_t pad_mid[0x7];
    LockFields_140a4a5d0 lock;
    EventSource_140a4a5d0();
};

// Constructs the 7_BSTValueEventSource_VHUDMessageDisplayDataEven value event source and registers it with its manager.
// src: reasoned name
EventSource_140a4a5d0::EventSource_140a4a5d0()
{
    if (!DAT_145a61b98) {
        DAT_145a61b98 = FUN_140a41110(DAT_145a61e60, DAT_1458cec18 + 0x10);
    }
    FUN_140a4d0c0(DAT_145a61b98 + 0x10, this);
    FUN_140a4b750(this);
}
}   // namespace f4m_140a4a5d0

// @f4 0x140a4a7e0
namespace f4m_140a4a7e0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140a4a2e0 {
    void* data;
};

struct FUN_140a4a2e0_Struct {
    BSFixedString_140a4a2e0 str0;
    BSFixedString_140a4a2e0 str8;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
};

extern "C" FUN_140a4a2e0_Struct* FUN_140a4a7e0(FUN_140a4a2e0_Struct* self, const FUN_140a4a2e0_Struct* other)
{
    self->unk18 = 0;
    FUN_141b41d70(&self->str0, &other->str0);
    FUN_141b41d70(&self->str8, &other->str8);
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a4a7e0

// @f4 0x140a4a880
namespace f4m_140a4a880 {
// FUN_140a4a880 assigns one small record to another: it first transfers the
// reference-counted pointer with the shared helper, then copies the payload.
// The callee's real name is unknown, so it is kept as FUN_141b41d70.

extern "C" void FUN_141b41d70(void* destination, const void* source);

struct Payload {
    void* object;   // +0x00: reference-counted pointer
    int valueA;     // +0x08
    int valueB;     // +0x0c
    int valueC;     // +0x10
};

extern "C" Payload* FUN_140a4a880(Payload* self, const Payload* other)
{
    FUN_141b41d70(self, other);
    self->valueA = other->valueA;
    self->valueB = other->valueB;
    self->valueC = other->valueC;
    return self;
}
}   // namespace f4m_140a4a880

// @f4 0x140a4a8c0
namespace f4m_140a4a8c0 {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a4a8c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDInventoryChangeMessageEventPtrArray::FUN_140a4a8c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a4a8c0

// @f4 0x140a4a900
namespace f4m_140a4a900 {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a4a900();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowHUDMessageEventPtrArray::FUN_140a4a900()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a4a900

// @f4 0x140a4a9f0
namespace f4m_140a4a9f0 {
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
    void FUN_140a4a9f0();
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

void ObjectStub::FUN_140a4a9f0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a4a9f0

// @f4 0x140a4aa90
namespace f4m_140a4aa90 {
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
    void FUN_140a4aa90();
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

void ObjectStub::FUN_140a4aa90()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a4aa90

// @f4 0x140a4ac40
namespace f4m_140a4ac40 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a4ac40 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_140a4ac40 {
    QueueElem_140a4ac40 items[8];
    QueuePage_140a4ac40* next;
};

struct PagedQueue_140a4ac40 {
    QueuePage_140a4ac40* headPage;
    QueuePage_140a4ac40** tailNextPtr;
    QueuePage_140a4ac40* tailPage;
    QueuePage_140a4ac40* freePages;
    QueueElem_140a4ac40* writePtr;
    QueueElem_140a4ac40* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140a4ac40* queue, QueuePage_140a4ac40* page);

inline void PagedQueue_140a4ac40::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a4ac40* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy BSFixedString-keyed paged queue entries and release all pages)
void DestroyPagedQueue_140a4ac40(PagedQueue_140a4ac40* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a4ac40();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140a4ac40* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140a4ac40

// @f4 0x140a4ada0
namespace f4m_140a4ada0 {
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void FUN_140a4ada0(OptionalStringPairF18* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a4ada0

// @f4 0x140a4add0
namespace f4m_140a4add0 {
// BSTValueEventSink<CanDisplayNextHUDMessage>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CanDisplayNextHUDMessage {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CanDisplayNextHUDMessage> and of its base BSTEventSink<CanDisplayNextHUDMessage> (src: RTTI)
extern const void* const DAT_142d16b50[];
extern const void* const DAT_142d16b38[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a61bb0;
// BSTEventSource<CanDisplayNextHUDMessage>::UnregisterSink
void FUN_140a4de30(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CanDisplayNextHUDMessage> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CanDisplayNextHUDMessage(BSTValueEventSink_CanDisplayNextHUDMessage* sink)
{
    sink->vtable = DAT_142d16b50;
    if (DAT_145a61bb0) {
        FUN_140a4de30(DAT_145a61bb0 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d16b38;
}
}   // namespace f4m_140a4add0

// @f4 0x140a4ae20
namespace f4m_140a4ae20 {
// BSTValueEventSink<HasHUDMessagesEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_HasHUDMessagesEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<HasHUDMessagesEvent> and of its base BSTEventSink<HasHUDMessagesEvent> (src: RTTI)
extern const void* const DAT_142d16b80[];
extern const void* const DAT_142d16b68[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a61bb8;
// BSTEventSource<HasHUDMessagesEvent>::UnregisterSink
void FUN_140a4dfd0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<HasHUDMessagesEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_HasHUDMessagesEvent(BSTValueEventSink_HasHUDMessagesEvent* sink)
{
    sink->vtable = DAT_142d16b80;
    if (DAT_145a61bb8) {
        FUN_140a4dfd0(DAT_145a61bb8 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d16b68;
}
}   // namespace f4m_140a4ae20

// @f4 0x140a4aee0
namespace f4m_140a4aee0 {
struct RegisteredObject140a4aee0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a4a9f0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a620d0;

void FUN_140a4aee0(RegisteredObject140a4aee0* self)
{
    FUN_140a4a9f0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a620d0 = nullptr;
}
}   // namespace f4m_140a4aee0

// @f4 0x140a4af10
namespace f4m_140a4af10 {
struct RegisteredObject140a4af10 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a4aa90(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a620d8;

void FUN_140a4af10(RegisteredObject140a4af10* self)
{
    FUN_140a4aa90(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a620d8 = nullptr;
}
}   // namespace f4m_140a4af10

// @f4 0x140a4af60
namespace f4m_140a4af60 {
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void FUN_140a4af60(OptionalStringPairF18* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a4af60
