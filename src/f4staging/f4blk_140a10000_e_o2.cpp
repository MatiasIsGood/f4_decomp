// src/f4staging/f4blk_140a10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140a1e050
namespace f4m_140a1e050 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_140a1e050(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140a1e050

// @f4 0x140a1e180
namespace f4m_140a1e180 {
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
struct LockedLists140A1E180 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A1E180();
};

// Starts unlocked with empty lists.
LockedLists140A1E180::LockedLists140A1E180() : flag(false)
{
}
}   // namespace f4m_140a1e180

// @f4 0x140a1e1f0
namespace f4m_140a1e1f0 {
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
struct LockedLists140A1E1F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A1E1F0();
};

// Starts unlocked with empty lists.
LockedLists140A1E1F0::LockedLists140A1E1F0() : flag(false)
{
}
}   // namespace f4m_140a1e1f0

// @f4 0x140a1e260
namespace f4m_140a1e260 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140a1e260(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140a1e260

// @f4 0x140a1e380
namespace f4m_140a1e380 {
// Value event ShowingLongSubtitleEvent.  src: RTTI
class ShowingLongSubtitleEvent {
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

extern GlobalEventSourceHolder* DAT_145a60a38;
extern GlobalEventSourceHolder* DAT_145a60a40;
extern char DAT_145a60a50[];
extern char DAT_145a60ac0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a1e4f0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a1e440(void* buffer, void* manager);
void FUN_140a206b0(void* source, BSTEventSink<ShowingLongSubtitleEvent>* sink);
void FUN_140a20140(void* source, BSTValueRequestEvent<ShowingLongSubtitleEvent>* event);

template <>
BSTValueEventSink<ShowingLongSubtitleEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a60a38;
    if (!holder) {
        holder = FUN_140a1e4f0(DAT_145a60a50, DAT_1458cec18 + 0x10);
        DAT_145a60a38 = holder;
    }
    FUN_140a206b0(holder->source, this);

    BSTValueRequestEvent<ShowingLongSubtitleEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a60a40;
    if (!requestHolder) {
        requestHolder = FUN_140a1e440(DAT_145a60ac0, DAT_1458cec18 + 0x10);
        DAT_145a60a40 = requestHolder;
    }
    FUN_140a20140(requestHolder->source, &request);
}
}   // namespace f4m_140a1e380

// @f4 0x140a1e6f0
namespace f4m_140a1e6f0 {
struct HUDCompassMarker;  // HUDCompassMarker
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<HUDCompassMarker*, BSScrapArrayAllocator>
struct HUDCompassMarkerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140a1e6f0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDCompassMarkerPtrArrayScrap::FUN_140a1e6f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140a1e6f0

// @f4 0x140a1e720
namespace f4m_140a1e720 {
struct HUDMarkerData;  // HUDMarkerData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<HUDMarkerData*, BSScrapArrayAllocator>
struct HUDMarkerDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140a1e720();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDMarkerDataPtrArrayScrap::FUN_140a1e720()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140a1e720

// @f4 0x140a1e750
namespace f4m_140a1e750 {
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a1e750();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray::FUN_140a1e750()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a1e750

// @f4 0x140a1e790
namespace f4m_140a1e790 {
struct BSTEventSinkShowingLongSubtitleEvent;  // BSTEventSink<ShowingLongSubtitleEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingLongSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a1e790();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingLongSubtitleEventPtrArray::FUN_140a1e790()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a1e790

// @f4 0x140a1e7d0
namespace f4m_140a1e7d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140a1e7d0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140a1e7d0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140a1e7d0

// @f4 0x140a1e800
namespace f4m_140a1e800 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140a1e800();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140a1e800()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140a1e800

// @f4 0x140a1e830
namespace f4m_140a1e830 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10fc0(BSTArrayBase* base);                  // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void FUN_140a1e830(OwnedItemArray* array)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    FUN_141b10fc0(array);
    FUN_141b11250(array);
}
}   // namespace f4m_140a1e830

// @f4 0x140a1e8a0
namespace f4m_140a1e8a0 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10fc0(BSTArrayBase* base);                  // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void FUN_140a1e8a0(OwnedItemArray* array)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    FUN_141b10fc0(array);
    FUN_141b11250(array);
}
}   // namespace f4m_140a1e8a0

// @f4 0x140a1e9c0
namespace f4m_140a1e9c0 {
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
    void FUN_140a1e9c0();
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

void ObjectStub::FUN_140a1e9c0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a1e9c0

// @f4 0x140a1ea60
namespace f4m_140a1ea60 {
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
    void FUN_140a1ea60();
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

void ObjectStub::FUN_140a1ea60()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a1ea60

// @f4 0x140a1eb00
namespace f4m_140a1eb00 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_140a1eb00 {
    uint8_t data[0x38];
};

struct Page_140a1eb00 {
    Item_140a1eb00 items[48];
    Page_140a1eb00* next;
};

struct ChunkQueue_140a1eb00 {
    uint64_t unk00;
    Page_140a1eb00* head;
    Page_140a1eb00** tailNext;
    Page_140a1eb00* tail;
    Page_140a1eb00* freeList;
    Item_140a1eb00* headPtr;
    Item_140a1eb00* curItem;
    uint32_t count;

    void PopFrontPage(Page_140a1eb00* cur, Page_140a1eb00* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_140a1eb00();
};

// Drains remaining 56-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140a1eb00::~ChunkQueue_140a1eb00() {
    while (count != 0) {
        Page_140a1eb00* cur = head;
        ++curItem;
        if (curItem >= &cur->items[48]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140a1eb00* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_140a1eb00

// @f4 0x140a1ec80
namespace f4m_140a1ec80 {
// BSTValueEventSink<ShowingLongSubtitleEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingLongSubtitleEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingLongSubtitleEvent> and of its base BSTEventSink<ShowingLongSubtitleEvent> (src: RTTI)
extern const void* const DAT_142d14508[];
extern const void* const DAT_142d144f0[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60a38;
// BSTEventSource<ShowingLongSubtitleEvent>::UnregisterSink
void FUN_140a20c40(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingLongSubtitleEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingLongSubtitleEvent(BSTValueEventSink_ShowingLongSubtitleEvent* sink)
{
    sink->vtable = DAT_142d14508;
    if (DAT_145a60a38) {
        FUN_140a20c40(DAT_145a60a38 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d144f0;
}
}   // namespace f4m_140a1ec80

// @f4 0x140a1ecd0
namespace f4m_140a1ecd0 {
struct RegisteredObject140a1ecd0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a1e9c0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60a40;

void FUN_140a1ecd0(RegisteredObject140a1ecd0* self)
{
    FUN_140a1e9c0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60a40 = nullptr;
}
}   // namespace f4m_140a1ecd0

// @f4 0x140a1ed00
namespace f4m_140a1ed00 {
struct RegisteredObject140a1ed00 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a1ea60(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60a38;

void FUN_140a1ed00(RegisteredObject140a1ed00* self)
{
    FUN_140a1ea60(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60a38 = nullptr;
}
}   // namespace f4m_140a1ed00

// @f4 0x140a1ed80
namespace f4m_140a1ed80 {
// Destructor of a record holding a value event sink for ShowingLongSubtitleEvent (+0x568) after another part (+0, destroyed by
// FUN_140a1edf0). The sink unregisters from the global ShowingLongSubtitleEvent source (DAT_145a60a38, sink list at +0x10,
// FUN_140a20c40) and drops its stored value. Record name unknown.
// src: RTTI (BSTEventSink<ShowingLongSubtitleEvent>, BSTValueEventSink<ShowingLongSubtitleEvent>)

// src: RTTI (ShowingLongSubtitleEvent)
class ShowingLongSubtitleEvent
{
public:
    bool showing;
};

struct EventSource140a1ed80
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource140a1ed80* DAT_145a60a38;   // the ShowingLongSubtitleEvent source
void FUN_140a20c40(void* sinks, void* sink) throw();   // removes a sink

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
        if (hasValue)
            hasValue = false;
    }

    T value;
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource140a1ed80* source = DAT_145a60a38;
        if (source)
            FUN_140a20c40(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart140a1ed80
{
    ~FirstPart140a1ed80() throw() { FUN_140a1edf0(); }
    void FUN_140a1edf0() throw();

    char unk00[0x568];
};

struct Record140a1ed80
{
    ~Record140a1ed80();

    FirstPart140a1ed80 first;                        // 00
    BSTValueEventSink<ShowingLongSubtitleEvent> subtitleSink;   // 568
};

Record140a1ed80::~Record140a1ed80()
{
}
}   // namespace f4m_140a1ed80

// @f4 0x140a1edf0
namespace f4m_140a1edf0 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140a1edf0 {
    char unk0[0xf8];  // 0
    char partf8[8];    // f8
    char unk100[0xa8];  // 100
    char part1a8[8];    // 1a8
    char unk1b0[0xa8];  // 1b0
    char part258[8];    // 258
    char unk260[0xa8];  // 260
    char part308[8];    // 308
    char unk310[0xa8];  // 310
    char part3b8[8];    // 3b8
    char unk3c0[0x10];  // 3c0
    char part3d0[8];    // 3d0
    char unk3d8[0xa8];  // 3d8
    char part480[8];    // 480
    char unk488[0xa8];  // 488
    char part530[8];    // 530
    char unk538[0x10];  // 538
    char part548[8];    // 548
};

void FUN_140a1e830(void* part);  // destroys one member
void FUN_140a1e8a0(void* part);  // destroys one member
void FUN_1420f16d0(void* part);  // destroys one member
void FUN_140a04fa0(MemberChain_140a1edf0* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void FUN_140a1edf0(MemberChain_140a1edf0* object)
{
    FUN_140a1e830(object->part548);
    FUN_140a1e8a0(object->part530);
    FUN_1420f16d0(object->part480);
    FUN_1420f16d0(object->part3d0);
    FUN_140a1e8a0(object->part3b8);
    FUN_1420f16d0(object->part308);
    FUN_1420f16d0(object->part258);
    FUN_1420f16d0(object->part1a8);
    FUN_1420f16d0(object->partf8);
    FUN_140a04fa0(object);
}
}   // namespace f4m_140a1edf0
