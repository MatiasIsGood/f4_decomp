// src/f4staging/f4blk_140a80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140a8c0d0
namespace f4m_140a8c0d0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x118 bytes inline (count after the inline space).
struct SmallArray118 : public BSTSmallArrayHeapAllocator<0x118>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray118* FUN_140a8c0d0(SmallArray118* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_140a8c0d0

// @f4 0x140a8c110
namespace f4m_140a8c110 {
// Value event ControlsRemappedEvent.  src: RTTI
class ControlsRemappedEvent {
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

extern GlobalEventSourceHolder* DAT_145a65870;
extern GlobalEventSourceHolder* DAT_145a65878;
extern char DAT_145a65960[];
extern char DAT_145a659d0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a8c400(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a8c2a0(void* buffer, void* manager);
void FUN_140a8eeb0(void* source, BSTEventSink<ControlsRemappedEvent>* sink);
void FUN_140a8e280(void* source, BSTValueRequestEvent<ControlsRemappedEvent>* event);

template <>
BSTValueEventSink<ControlsRemappedEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65870;
    if (!holder) {
        holder = FUN_140a8c400(DAT_145a65960, DAT_1458cec18 + 0x10);
        DAT_145a65870 = holder;
    }
    FUN_140a8eeb0(holder->source, this);

    BSTValueRequestEvent<ControlsRemappedEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65878;
    if (!requestHolder) {
        requestHolder = FUN_140a8c2a0(DAT_145a659d0, DAT_1458cec18 + 0x10);
        DAT_145a65878 = requestHolder;
    }
    FUN_140a8e280(requestHolder->source, &request);
}
}   // namespace f4m_140a8c110

// @f4 0x140a8c1c0
namespace f4m_140a8c1c0 {
// The value a quick-container state event carries. Only the storage of the
// event's optional wrapper is described here; the payload type itself lives in
// its own unit.  src: PDB 1.10.155
struct QuickContainerStateData;

// BSTOptional<QuickContainerStateData>: aligned storage for the payload and the
// flag telling whether a value is present.  src: PDB 1.10.155
struct __declspec(align(8)) QuickContainerStateOptional {
    unsigned char AlignedBuffer[184];  // 0x00
    bool hasValue;                     // 0xb8
};

// BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData: the pending
// value plus the flag saying an event was received.  src: PDB 1.10.155
struct __declspec(align(8)) QuickContainerStateEventData {
    QuickContainerStateOptional OptionalValue;  // 0x00
    bool EventReceived;                         // 0xc0
};

// BSTValueRequestEvent<QuickContainerStateEvent>: the sink that asked for the
// current value.  src: PDB 1.10.155
struct QuickContainerStateRequestEvent {
    struct QuickContainerStateEventSink* rValueEventSink;  // 0x00
};

// The sink half of a global value event: the vftable, the cached value and the
// lock guarding it.  src: PDB 1.10.155
struct QuickContainerStateEventSink {
    void* __vftable;                               // 0x00
    QuickContainerStateEventData EventDataStruct;  // 0x08
    // The real lock counts are volatile, so the pair can be read back whole
    // after the two count stores.
    union {
        BSSpinLock DataLock;  // 0xd0
        struct {
            unsigned int mOwningThread;
            volatile unsigned int mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
};

// BSTEventSource<T>: the sink list of one event, reached inside a global event
// source object.  src: PDB 1.10.155
struct BSTEventSourceOfQuickContainerState {
    BSSpinLock mLock;  // 0x00
};

struct BSTEventSourceOfQuickContainerStateRequest {
    BSSpinLock mLock;  // 0x00
};

// BSTGlobalEvent::EventSource<T>: the event source registered with the global
// event dispatcher; the base sits behind its vftable pair.  src: PDB 1.10.155
struct QuickContainerStateEventSource {
    void* __vftable;                                  // 0x00
    unsigned char pad08[8];                           // 0x08
    BSTEventSourceOfQuickContainerState eventSource;  // 0x10
};

struct QuickContainerStateRequestEventSource {
    void* __vftable;                                         // 0x00
    unsigned char pad08[8];                                  // 0x08
    BSTEventSourceOfQuickContainerStateRequest eventSource;  // 0x10
};

// The global event dispatcher: its vftable pair, then the kill switch every
// static event source is handed.  src: PDB 1.10.155
struct BSTGlobalEventDispatcher {
    void* __vftable;              // 0x00
    unsigned char pad08[8];       // 0x08
    void* pEventSourceSDMKiller;  // 0x10
};

extern "C" const unsigned char DAT_142d18560[];
extern "C" BSTGlobalEventDispatcher* DAT_1458cec18;
extern "C" QuickContainerStateEventSource* DAT_145a65868;
extern "C" QuickContainerStateRequestEventSource* DAT_145a65860;
extern "C" unsigned char DAT_145a65880[];
extern "C" unsigned char DAT_145a658f0[];

extern "C" QuickContainerStateRequestEventSource* FUN_140a8c350(unsigned char* pBuffer, void* pSDMKiller);
extern "C" QuickContainerStateEventSource* FUN_140a8c4b0(unsigned char* pBuffer, void* pSDMKiller);
extern "C" void FUN_140a8e580(BSTEventSourceOfQuickContainerStateRequest* pSource, QuickContainerStateRequestEvent* pRequest);
extern "C" void FUN_140a8f060(BSTEventSourceOfQuickContainerState* pSource, QuickContainerStateEventSink* pSink);

// BSTValueEventSink<QuickContainerStateEvent>::BSTValueEventSink<QuickContainerStateEvent>.  src: PDB 1.10.155
QuickContainerStateEventSink* FUN_140a8c1c0(QuickContainerStateEventSink* self)
{
    self->__vftable = (void*)DAT_142d18560;
    // Clear the cached value block, then the lock that guards it.
    QuickContainerStateEventData* pData = &self->EventDataStruct;
    pData->OptionalValue.hasValue = false;
    pData->EventReceived = false;
    self->DataLock.owningThread = 0;
    self->mLockCount = 0;
    (void)self->mLockPair;

    QuickContainerStateEventSource* pSource = DAT_145a65868;
    if (pSource == nullptr) {
        pSource = FUN_140a8c4b0(DAT_145a658f0, &DAT_1458cec18->pEventSourceSDMKiller);
        DAT_145a65868 = pSource;
    }
    FUN_140a8f060(&pSource->eventSource, self);

    QuickContainerStateRequestEvent request;
    request.rValueEventSink = self;
    QuickContainerStateRequestEventSource* pRequestSource = DAT_145a65860;
    if (pRequestSource == nullptr) {
        pRequestSource = FUN_140a8c350(DAT_145a65880, &DAT_1458cec18->pEventSourceSDMKiller);
        DAT_145a65860 = pRequestSource;
    }
    FUN_140a8e580(&pRequestSource->eventSource, &request);
    return self;
}
}   // namespace f4m_140a8c1c0

// @f4 0x140a8c590
namespace f4m_140a8c590 {
extern "C" void FUN_140a8f960(void* self);

struct Obj_140a8c590 {
    uint8_t unk00[0xb8];
    uint8_t flagB8;
    uint8_t unkB9[7];
    uint8_t flagC0;
};

extern "C" Obj_140a8c590* FUN_140a8c590(Obj_140a8c590* self, Obj_140a8c590* other)
{
    self->flagB8 = 0;
    if (other->flagB8 != 0) {
        FUN_140a8f960(self);
        self->flagB8 = 1;
    }
    self->flagC0 = other->flagC0;
    return self;
}
}   // namespace f4m_140a8c590

// @f4 0x140a8c620
namespace f4m_140a8c620 {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a8c620();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray::FUN_140a8c620()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a8c620

// @f4 0x140a8c660
namespace f4m_140a8c660 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a8c660();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray::FUN_140a8c660()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a8c660

// @f4 0x140a8c6a0
namespace f4m_140a8c6a0 {
struct BufferStorage
{
    void* data;
    uint32_t capacity;
};
struct Buffer
{
    BufferStorage storage;
    uint32_t size;
};

void FUN_141b111f0(BufferStorage* storage);
void FUN_141b10fc0(uint32_t* size);
void FUN_141b11250(BufferStorage* storage);

void FUN_140a8c6a0(Buffer* buffer)
{
    if (buffer->storage.data)
    {
        FUN_141b111f0(&buffer->storage);
        buffer->size = 0;
    }
    FUN_141b10fc0(&buffer->size);
    FUN_141b11250(&buffer->storage);
}
}   // namespace f4m_140a8c6a0

// @f4 0x140a8c6e0
namespace f4m_140a8c6e0 {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a8c6e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkQuickContainerStateEventPtrArray::FUN_140a8c6e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a8c6e0

// @f4 0x140a8c720
namespace f4m_140a8c720 {
extern "C" void FUN_140a8de90(void* self, uint32_t index, uint32_t count);
extern "C" void FUN_141b11be0(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct Container_140a8c720 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint8_t unk10[0x110];
    uint32_t count;
};

extern "C" void FUN_140a8c720(Container_140a8c720* self)
{
    void* data;
    if ((self->flags & 0x80000000U) != 0) {
        data = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        data = self->data;
    }

    if (data != nullptr) {
        FUN_140a8de90(self, 0, self->count);
        FUN_141b11be0(self);
        self->count = 0;
    }

    FUN_141b10fc0(&self->count);
}
}   // namespace f4m_140a8c720

// @f4 0x140a8c770
namespace f4m_140a8c770 {
extern "C" {
void FUN_141b427e0(void* elem);
void FUN_141b11be0(void* arr);
void FUN_141b10fc0(void* member);
}

struct _140a8c770_Elem {
    uint8_t bytes[24];
};

struct _SmallArr_140a8c770 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[120];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140a8c770();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140a8c770::Clear_140a8c770() {
    if (Data()) {
        uint32_t n = size;
        _140a8c770_Elem* p = (_140a8c770_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b427e0(&p[i]);
        }
        FUN_141b11be0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_140a8c770

// @f4 0x140a8c860
namespace f4m_140a8c860 {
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
void FUN_140a8c860(Object* object) {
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
}   // namespace f4m_140a8c860

// @f4 0x140a8c900
namespace f4m_140a8c900 {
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
void FUN_140a8c900(Object* object) {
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
}   // namespace f4m_140a8c900

// @f4 0x140a8c9a0
namespace f4m_140a8c9a0 {
// The BSTArray base destructors are not declared in the shared header yet.
void FUN_141b10fc0(void* p);
void FUN_141b11250(void* p);

// One of the array members held by the owner object.
struct ArrayMember {
    BSTArrayHeapAllocator heap; // data and capacity of the allocated block
    uint32_t count;             // number of elements currently stored
};

// Owner object that holds three of the array members above.
struct Owner {
    uint64_t unk00;
    ArrayMember first;
    ArrayMember second;
    ArrayMember third;
};

// FUN_140a8c9a0
void FUN_140a8c9a0(Owner* owner)
{
    ArrayMember* member = &owner->third;
    if (member->heap.data != nullptr) {
        member->heap.Deallocate();
        member->count = 0;
    }
    FUN_141b10fc0(&member->count);
    FUN_141b11250(&member->heap);

    member = &owner->second;
    if (member->heap.data != nullptr) {
        member->heap.Deallocate();
        member->count = 0;
    }
    FUN_141b10fc0(&member->count);
    FUN_141b11250(&member->heap);

    member = &owner->first;
    if (member->heap.data != nullptr) {
        member->heap.Deallocate();
        member->count = 0;
    }
    FUN_141b10fc0(&member->count);
    return FUN_141b11250(&member->heap);
}
}   // namespace f4m_140a8c9a0

// @f4 0x140a8ca40
namespace f4m_140a8ca40 {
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
void FUN_140a8ca40(Object* object) {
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
}   // namespace f4m_140a8ca40

// @f4 0x140a8cae0
namespace f4m_140a8cae0 {
void FUN_141b427e0(void* string);  // BSFixedString's destructor
void FUN_141b41e60(void* string);  // the wide string's destructor

// src: reasoned name. An object holding an optional value whose tail is three strings (+0x90, +0x98, +0xa0) and
// whose flag is at +0xb8.
struct OptionalStringRecordB8 {
    char value[0x90];   // 00 (its head is destroyed by 0x140a8c770)
    void* string90;     // 90
    void* string98;     // 98
    void* stringA0;     // a0
    char unkA8[0x10];   // a8
    bool present;       // b8
};

void FUN_140a8c770(OptionalStringRecordB8* record);  // destroys the head of the value

// src: reasoned name (one instance of an optional reset template). Destroys the held value (strings last to
// first, then the head) and clears the flag.
void FUN_140a8cae0(OptionalStringRecordB8* record)
{
    if (record->present) {
        FUN_141b427e0(&record->stringA0);
        FUN_141b41e60(&record->string98);
        FUN_141b427e0(&record->string90);
        FUN_140a8c770(record);
        record->present = false;
    }
}
}   // namespace f4m_140a8cae0

// @f4 0x140a8cbf0
namespace f4m_140a8cbf0 {
struct ShapeRecord {
    void* shape;
    uint32_t ownership;
    void* shapeContext;
    void* material;
    void** children;
    uint32_t childCapacity;
    uint32_t childGrowth;
    uint32_t childCount;
    uint32_t childFlags;
};

struct ShapeStorage {
    uint32_t capacityFlags;
    union {
        ShapeRecord* heapRecords;
        ShapeRecord inlineRecords[5];
    };

    ShapeRecord* entries() {
        return capacityFlags & 0x80000000u ? inlineRecords : heapRecords;
    }
};

struct ArraySize {
    uint32_t count;
    void FUN_141b10fc0();
};

extern void FUN_140a8de90(ShapeStorage* storage, uint32_t first, uint32_t count);
extern void FUN_141b11be0(ShapeStorage* storage);

struct SmallShapeArray {
    ShapeStorage storage;
    ArraySize size;

    void FUN_140a8cbf0();
};

void SmallShapeArray::FUN_140a8cbf0() {
    if (storage.entries()) {
        FUN_140a8de90(&storage, 0, size.count);
        FUN_141b11be0(&storage);
        size.count = 0;
    }
    size.FUN_141b10fc0();
}
}   // namespace f4m_140a8cbf0

// @f4 0x140a8cc50
namespace f4m_140a8cc50 {
// BSTValueEventSink<ControlsRemappedEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ControlsRemappedEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ControlsRemappedEvent> and of its base BSTEventSink<ControlsRemappedEvent> (src: RTTI)
extern const void* const DAT_142d18590[];
extern const void* const DAT_142d18578[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65870;
// BSTEventSource<ControlsRemappedEvent>::UnregisterSink
void FUN_140a8f3e0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ControlsRemappedEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ControlsRemappedEvent(BSTValueEventSink_ControlsRemappedEvent* sink)
{
    sink->vtable = DAT_142d18590;
    if (DAT_145a65870) {
        FUN_140a8f3e0(DAT_145a65870 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d18578;
}
}   // namespace f4m_140a8cc50

// @f4 0x140a8cd30
namespace f4m_140a8cd30 {
struct RegisteredObject140a8cd30 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a8c860(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65878;

void FUN_140a8cd30(RegisteredObject140a8cd30* self)
{
    FUN_140a8c860(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65878 = nullptr;
}
}   // namespace f4m_140a8cd30

// @f4 0x140a8cd60
namespace f4m_140a8cd60 {
struct RegisteredObject140a8cd60 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a8c900(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65860;

void FUN_140a8cd60(RegisteredObject140a8cd60* self)
{
    FUN_140a8c900(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65860 = nullptr;
}
}   // namespace f4m_140a8cd60

// @f4 0x140a8cd90
namespace f4m_140a8cd90 {
struct RegisteredObject140a8cd90 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a8c9a0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65870;

void FUN_140a8cd90(RegisteredObject140a8cd90* self)
{
    FUN_140a8c9a0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65870 = nullptr;
}
}   // namespace f4m_140a8cd90

// @f4 0x140a8cdc0
namespace f4m_140a8cdc0 {
// vtable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>
extern const void* const DAT_142c4b900;

// Singleton that listens for KillSDMEvent and owns a member at +0x10.
struct KillSDMEventListener {
    const void* vtable;
    void* unknown08;
    uint8_t member10[0x8];
};

extern KillSDMEventListener* DAT_145a65868; // the singleton instance

void FUN_140a8ca40(void* member);

// src: reasoned name (destructor: tears down the member at +0x10, drops to the BSTEventSink<KillSDMEvent> base and
// clears the singleton pointer)
void KillSDMEventListener_Destroy(KillSDMEventListener* listener)
{
    FUN_140a8ca40(listener->member10);
    listener->vtable = &DAT_142c4b900;
    DAT_145a65868 = 0;
}
}   // namespace f4m_140a8cdc0

// @f4 0x140a8ce00
namespace f4m_140a8ce00 {
// FUN_140a8ce00: when the record is set up, releases its three name strings and the rest of its
// state, then marks it as not set up.

struct NameString
{
    void* data;
};

void FUN_141b427e0(NameString* a_name);
void FUN_141b41e60(NameString* a_name);

struct NamedRecord
{
    void FUN_140a8ce00();
    void FUN_140a8c770();

    unsigned char pad00[0x90];
    NameString name90;
    NameString name98;
    NameString nameA0;
    unsigned char padA8[0x10];
    bool initialized;
};

void NamedRecord::FUN_140a8ce00()
{
    if (initialized) {
        FUN_141b427e0(&nameA0);
        FUN_141b41e60(&name98);
        FUN_141b427e0(&name90);
        FUN_140a8c770();
        initialized = false;
    }
}
}   // namespace f4m_140a8ce00

// @f4 0x140a8ce50
namespace f4m_140a8ce50 {
struct GFxObjectInterface;

struct GFxValue
{
    GFxObjectInterface* objectInterface;
    uint32_t type;
    void* managedData;
    uintptr_t auxiliaryData;
};

struct MovieCallback;

struct MovieCallbackList
{
    MovieCallback** entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t nextIndex;
};

struct ScaleformString
{
    uintptr_t data;
};

struct MovieBindings
{
    GFxValue target;
    MovieCallbackList callbacks;
    ScaleformString propertyNames[7];
    void* bindingContext;
    ScaleformString eventNames[3];
};

void FUN_141b427e0(ScaleformString* string);
void FUN_140a41b80(MovieCallbackList* callbacks);
void FUN_1420b9c80(GFxObjectInterface* objectInterface, GFxValue* value, void* managedData);

void FUN_140a8ce50(MovieBindings* bindings)
{
    FUN_141b427e0(&bindings->eventNames[2]);
    FUN_141b427e0(&bindings->eventNames[1]);
    FUN_141b427e0(&bindings->eventNames[0]);
    FUN_141b427e0(&bindings->propertyNames[6]);
    FUN_141b427e0(&bindings->propertyNames[5]);
    FUN_141b427e0(&bindings->propertyNames[4]);
    FUN_141b427e0(&bindings->propertyNames[3]);
    FUN_141b427e0(&bindings->propertyNames[2]);
    FUN_141b427e0(&bindings->propertyNames[1]);
    FUN_141b427e0(&bindings->propertyNames[0]);
    FUN_140a41b80(&bindings->callbacks);

    GFxValue& value = bindings->target;
    const bool managed = (static_cast<uint8_t>(value.type >> 6) & 1) ? true : false;
    if (managed)
    {
        FUN_1420b9c80(value.objectInterface, &value, value.managedData);
        value.objectInterface = 0;
    }
    value.type = 0;
}
}   // namespace f4m_140a8ce50

// @f4 0x140a8cf10
namespace f4m_140a8cf10 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140a8cf10 {
    char unk0[0x90];  // 0
    char part90[8];    // 90
    char part98[8];    // 98
    char parta0[8];    // a0
};

void FUN_141b41e60(void* part);  // destroys one member
void FUN_141b427e0(void* part);  // destroys one member
void FUN_140a8c770(MemberChain_140a8cf10* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void FUN_140a8cf10(MemberChain_140a8cf10* object)
{
    FUN_141b427e0(object->parta0);
    FUN_141b41e60(object->part98);
    FUN_141b427e0(object->part90);
    FUN_140a8c770(object);
}
}   // namespace f4m_140a8cf10

// @f4 0x140a8cf50
namespace f4m_140a8cf50 {
uint64_t FUN_141b427e0(uint64_t);
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_140a8c770(uint64_t);
uint64_t FUN_140a8f960();
uint64_t FUN_140a8fa60();

uint64_t FUN_140a8cf50(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == arg1)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0xb8);
        if (!(value1 == 0)) {
            const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0xb8);
            if (!(value2 == 0)) {
                const uint64_t callResult1 = FUN_140a8fa60();
                return arg1;
            }
            const uint64_t callResult1 = FUN_140a8f960();
            *reinterpret_cast<uint8_t*>(arg1 + 0xb8) = 1;
            return arg1;
        }
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0xb8);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = FUN_141b427e0((arg1 + 0xa0));
            FUN_141b41e60(arg1 + 0x98);
            FUN_141b427e0(arg1 + 0x90);
            FUN_140a8c770(arg1);
            *reinterpret_cast<uint8_t*>(arg1 + 0xb8) = 0;
            return arg1;
        }
        return arg1;
    }
    return arg1;
}
}   // namespace f4m_140a8cf50
