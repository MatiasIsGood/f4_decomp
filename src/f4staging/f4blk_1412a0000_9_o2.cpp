// src/f4staging/f4blk_1412a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1412a9000
namespace f4m_1412a9000 {
// FUN_1412a9000: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a9000 {
public:
    virtual ~Inner_1412a9000();
};

struct Object_1412a9000 {
    Inner_1412a9000* object;  // 00

    void FUN_1412a9000();
};

void Object_1412a9000::FUN_1412a9000()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a9000

// @f4 0x1412a9030
namespace f4m_1412a9030 {
// FUN_1412a9030: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a9030 {
public:
    virtual ~Inner_1412a9030();
};

struct Object_1412a9030 {
    Inner_1412a9030* object;  // 00

    void FUN_1412a9030();
};

void Object_1412a9030::FUN_1412a9030()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a9030

// @f4 0x1412a9060
namespace f4m_1412a9060 {
struct Object_1412a9060
{
    virtual ~Object_1412a9060();
};

struct Owner_1412a9060
{
    void FUN_1412a9060();

    Object_1412a9060* object; // 0x00
};

// Deletes the owned object and clears the pointer.
void Owner_1412a9060::FUN_1412a9060()
{
    if (object)
    {
        delete object;
    }
    object = NULL;
}
}   // namespace f4m_1412a9060

// @f4 0x1412a9090
namespace f4m_1412a9090 {
// FUN_1412a9090: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a9090 {
public:
    virtual ~Inner_1412a9090();
};

struct Object_1412a9090 {
    Inner_1412a9090* object;  // 00

    void FUN_1412a9090();
};

void Object_1412a9090::FUN_1412a9090()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a9090

// @f4 0x1412a90c0
namespace f4m_1412a90c0 {
// FUN_1412a90c0: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a90c0 {
public:
    virtual ~Inner_1412a90c0();
};

struct Object_1412a90c0 {
    Inner_1412a90c0* object;  // 00

    void FUN_1412a90c0();
};

void Object_1412a90c0::FUN_1412a90c0()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a90c0

// @f4 0x1412a90f0
namespace f4m_1412a90f0 {
// FUN_1412a90f0: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a90f0 {
public:
    virtual ~Inner_1412a90f0();
};

struct Object_1412a90f0 {
    Inner_1412a90f0* object;  // 00

    void FUN_1412a90f0();
};

void Object_1412a90f0::FUN_1412a90f0()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a90f0

// @f4 0x1412a9120
namespace f4m_1412a9120 {
// FUN_1412a9120: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a9120 {
public:
    virtual ~Inner_1412a9120();
};

struct Object_1412a9120 {
    Inner_1412a9120* object;  // 00

    void FUN_1412a9120();
};

void Object_1412a9120::FUN_1412a9120()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a9120

// @f4 0x1412a9150
namespace f4m_1412a9150 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1412a9150(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412a9150

// @f4 0x1412a91a0
namespace f4m_1412a91a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1412a91a0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412a91a0

// @f4 0x1412a91f0
namespace f4m_1412a91f0 {
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t FUN_1412a91f0(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::FUN_1412a91f0(Resource* const& resource, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t index = start; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}
}   // namespace f4m_1412a91f0

// @f4 0x1412a9240
namespace f4m_1412a9240 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1412a9240(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412a9240

// @f4 0x1412a9290
namespace f4m_1412a9290 {
extern unsigned char DAT_145adc2f0[];
extern void* DAT_145adc2e0;
void* FUN_1412a9780(void*, void*);

void FUN_1412a9290(void* apArg1)
{
    if (DAT_145adc2e0 == 0)
    {
        DAT_145adc2e0 = FUN_1412a9780(DAT_145adc2f0, apArg1);
    }
}
}   // namespace f4m_1412a9290

// @f4 0x1412a92c0
namespace f4m_1412a92c0 {
extern unsigned char DAT_145adc2f0[];
extern void* DAT_145adc2e0;
void* FUN_1412a9780(void*, void*);

void FUN_1412a92c0(void* apArg1)
{
    if (DAT_145adc2e0 == 0)
    {
        DAT_145adc2e0 = FUN_1412a9780(DAT_145adc2f0, apArg1);
    }
}
}   // namespace f4m_1412a92c0

// @f4 0x1412a92f0
namespace f4m_1412a92f0 {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSAppPausedEvent>*, BSTEventSink<BGSAppPausedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSAppPausedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSAppPausedEvent* a, const BSTEventSinkBGSAppPausedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBGSAppPausedEventPtrArray& array, BSTEventSinkBGSAppPausedEvent*& key, BSTEventSinkBGSAppPausedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSAppPausedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412a92f0

// @f4 0x1412a9350
namespace f4m_1412a9350 {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSAppPausedEventPtrArray& array, BSTEventSinkBGSAppPausedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSAppPausedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412a9350

// @f4 0x1412a93b0
namespace f4m_1412a93b0 {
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

extern Owner* DAT_145adc2e0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145adc2f0;
Owner* FUN_1412a9780(Pool* pool, Part* part);
void FUN_1412aba50(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_1412a93b0(Item* item)
{
    if (!DAT_145adc2e0)
        DAT_145adc2e0 = FUN_1412a9780(&DAT_145adc2f0, &DAT_1458cec18->part);
    FUN_1412aba50(&DAT_145adc2e0->part, item);
}
}   // namespace f4m_1412a93b0

// @f4 0x1412a9400
namespace f4m_1412a9400 {
struct Manager1412a9400 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source1412a9400 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager1412a9400* DAT_145a65b20;
extern Source1412a9400* DAT_1458cec18;
extern char DAT_145a65ca0[];
Manager1412a9400* FUN_140a9ba20(void* storage, void* source);
void FUN_1412abd50(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_1412a9400(void* item)
{
    Manager1412a9400* manager = DAT_145a65b20;
    if (manager == NULL)
    {
        manager = FUN_140a9ba20(DAT_145a65ca0, DAT_1458cec18->data);
        DAT_145a65b20 = manager;
    }
    FUN_1412abd50(manager->items, item);
}
}   // namespace f4m_1412a9400

// @f4 0x1412a9450
namespace f4m_1412a9450 {
struct Manager1412a9450 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source1412a9450 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager1412a9450* DAT_145a65b40;
extern Source1412a9450* DAT_1458cec18;
extern char DAT_145a65e60[];
Manager1412a9450* FUN_140a9bc30(void* storage, void* source);
void FUN_1412ac5d0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_1412a9450(void* item)
{
    Manager1412a9450* manager = DAT_145a65b40;
    if (manager == NULL)
    {
        manager = FUN_140a9bc30(DAT_145a65e60, DAT_1458cec18->data);
        DAT_145a65b40 = manager;
    }
    FUN_1412ac5d0(manager->items, item);
}
}   // namespace f4m_1412a9450

// @f4 0x1412a94c0
namespace f4m_1412a94c0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1412a94c0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1412a94c0

// @f4 0x1412a94e0
namespace f4m_1412a94e0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412a94e0: construct the array allocator and base, then return it.
void* FUN_1412a94e0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412a94e0

// @f4 0x1412a9570
namespace f4m_1412a9570 {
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
struct LockedLists1412A9570 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412A9570();
};

// Starts unlocked with empty lists.
LockedLists1412A9570::LockedLists1412A9570() : flag(false)
{
}
}   // namespace f4m_1412a9570

// @f4 0x1412a96c0
namespace f4m_1412a96c0 {
// Value event BlockPipboyOpeningEvent.  src: RTTI
class BlockPipboyOpeningEvent {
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

extern GlobalEventSourceHolder* DAT_145a65b40;
extern GlobalEventSourceHolder* DAT_145a65b20;
extern char DAT_145a65e60[];
extern char DAT_145a65ca0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a9bc30(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a9ba20(void* buffer, void* manager);
void FUN_1412ac5d0(void* source, BSTEventSink<BlockPipboyOpeningEvent>* sink);
void FUN_1412abd50(void* source, BSTValueRequestEvent<BlockPipboyOpeningEvent>* event);

template <>
BSTValueEventSink<BlockPipboyOpeningEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65b40;
    if (!holder) {
        holder = FUN_140a9bc30(DAT_145a65e60, DAT_1458cec18 + 0x10);
        DAT_145a65b40 = holder;
    }
    FUN_1412ac5d0(holder->source, this);

    BSTValueRequestEvent<BlockPipboyOpeningEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65b20;
    if (!requestHolder) {
        requestHolder = FUN_140a9ba20(DAT_145a65ca0, DAT_1458cec18 + 0x10);
        DAT_145a65b20 = requestHolder;
    }
    FUN_1412abd50(requestHolder->source, &request);
}
}   // namespace f4m_1412a96c0

// @f4 0x1412a9910
namespace f4m_1412a9910 {
// PipboyHandler vtable.  src: RTTI (class key)
extern "C" char DAT_142d8bb58[];
// Initialises the handler sub-object at +0x18.  src: reasoned name
extern "C" void FUN_1412a96c0(void* sub);

// Pipboy handler object.  src: RTTI
struct PipboyHandler {
    char** vtbl;        // +0
    uint8_t field8;     // +8
    char pad009[7];
    uint8_t field10;    // +0x10
    uint8_t field11;    // +0x11
    char pad012[6];
    char member18[1];   // +0x18
};

// Constructs a Pipboy handler.  src: reasoned name
PipboyHandler* FUN_1412a9910(PipboyHandler* self)
{
    self->field8 = 1;
    self->field10 = 0;
    self->field11 = 0;
    self->vtbl = (char**)DAT_142d8bb58;
    FUN_1412a96c0(self->member18);
    return self;
}
}   // namespace f4m_1412a9910

// @f4 0x1412a9980
namespace f4m_1412a9980 {
struct BSTEventSinkBGSAppPausedEvent;  // BSTEventSink<BGSAppPausedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSAppPausedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSAppPausedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1412a9980();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSAppPausedEventPtrArray::FUN_1412a9980()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412a9980

// @f4 0x1412a99c0
namespace f4m_1412a99c0 {
struct BSInputEventUser;  // BSInputEventUser
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>
struct BSInputEventUserPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1412a99c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSInputEventUserPtrArray::FUN_1412a99c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412a99c0

// @f4 0x1412a9a70
namespace f4m_1412a9a70 {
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
void FUN_1412a9a70(Object* object) {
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
}   // namespace f4m_1412a9a70

// @f4 0x1412a9b70
namespace f4m_1412a9b70 {
// BSTValueEventSink<BlockPipboyOpeningEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_BlockPipboyOpeningEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<BlockPipboyOpeningEvent> and of its base BSTEventSink<BlockPipboyOpeningEvent> (src: RTTI)
extern const void* const DAT_142d8bb40[];
extern const void* const DAT_142d8bb28[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65b40;
// BSTEventSource<BlockPipboyOpeningEvent>::UnregisterSink
void FUN_1412accd0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<BlockPipboyOpeningEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_BlockPipboyOpeningEvent(BSTValueEventSink_BlockPipboyOpeningEvent* sink)
{
    sink->vtable = DAT_142d8bb40;
    if (DAT_145a65b40) {
        FUN_1412accd0(DAT_145a65b40 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d8bb28;
}
}   // namespace f4m_1412a9b70

// @f4 0x1412a9bc0
namespace f4m_1412a9bc0 {
struct FUN_1412a9bc0_Object {
    void** vtable;
    uint8_t reserved[8];
    uint8_t member[1];
};

void FUN_1412a9a70(void* member);

extern void* DAT_142c4b900[];
extern void* DAT_145adc2e0;

// Destructor: destroys the embedded member, resets the vtable and clears the global instance pointer.
void FUN_1412a9bc0(FUN_1412a9bc0_Object* object)
{
    FUN_1412a9a70(object->member);
    object->vtable = DAT_142c4b900;
    DAT_145adc2e0 = 0;
}
}   // namespace f4m_1412a9bc0

// @f4 0x1412a9c00
namespace f4m_1412a9c00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct SharedHandler;

int FUN_141b22460(SharedHandler* handler) throw();

// Receiver of input events.  src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    uint8_t pad08[0x10];
};

// Input user that shares a handler; the last release frees it.
class SharedHandlerInputUser : public BSInputEventUser
{
public:
    void FUN_1412a9c00();

    SharedHandler* handler;  // 0x18
};

// Destructor: releases the shared handler.
void SharedHandlerInputUser::FUN_1412a9c00()
{
    SharedHandler* held = handler;
    if (held && FUN_141b22460(held) == 0)
        GameHeapFree(held);
    this->BSInputEventUser::~BSInputEventUser();
}
}   // namespace f4m_1412a9c00

// @f4 0x1412a9cc0
namespace f4m_1412a9cc0 {
class BlockPipboyOpeningEvent { public: uint8_t value; };

// src: RTTI (??_7?$BSTEventSink@...@@6B@)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event* event, void* source);
};

void FUN_1412accd0(void* source, void* sink) throw();

struct ValueEventSourceSingleton {
    void* pad00[2];
    char source[1];     // BSTEventSource<...> at +0x10
};

extern ValueEventSourceSingleton* DAT_145a65b40;

inline void UnregisterValueSink(BSTEventSink<BlockPipboyOpeningEvent>* sink) {
    if (DAT_145a65b40)
        FUN_1412accd0(DAT_145a65b40->source, sink);
}

// src: RTTI (??_7?$BSTValueEventSink@...@@6B@)
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    struct Optional {
        Event value;
        bool hasValue;
        ~Optional() throw() {
            if (hasValue)
                hasValue = false;
        }
    };

    virtual ~BSTValueEventSink() throw() { UnregisterValueSink(this); }
    virtual int ProcessEvent(const Event* event, void* source);

    Optional value;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser() throw() {}
    void* inputState;
};

class __declspec(novtable) PipboyOpeningUser_FUN_1412a9cc0 : public BSInputEventUser {
public:
    ~PipboyOpeningUser_FUN_1412a9cc0() throw();
    void* pad10;
    BSTValueEventSink<BlockPipboyOpeningEvent> sink;    // 0x18
};

PipboyOpeningUser_FUN_1412a9cc0::~PipboyOpeningUser_FUN_1412a9cc0() throw() {
}
}   // namespace f4m_1412a9cc0

// @f4 0x1412a9e10
namespace f4m_1412a9e10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BlockPipboyOpeningEvent;

// src: RTTI (BSTEventSink<BlockPipboyOpeningEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_1412a9e10(unsigned int flags);
};

template <>
void* BSTEventSink<BlockPipboyOpeningEvent>::FUN_1412a9e10(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412a9e10

// @f4 0x1412a9e60
namespace f4m_1412a9e60 {
extern const void* const DAT_142d8bb40[];
extern unsigned char* DAT_145a65b40;
void FUN_1412accd0(void* source, void* sink);
extern const void* const DAT_142d8bb28[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTValueEventSinkOfBlockPipboyOpeningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTValueEventSinkOfBlockPipboyOpeningEvent(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d8bb40;
    if (DAT_145a65b40) {
        FUN_1412accd0(DAT_145a65b40 + 0x10, object);
    }
    auto active = static_cast<unsigned char*>(object) + 9;
    if (*active) {
        *active = 0;
    }
    *static_cast<const void* const**>(object) = DAT_142d8bb28;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1412a9e60

// @f4 0x1412a9ef0
namespace f4m_1412a9ef0 {
extern void* DAT_145adc2e0;
extern const void* const DAT_142c4b900[];
void FUN_1412a9a70(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfBGSAppPausedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfBGSAppPausedEvent(void* object, uint32_t flags) {
    FUN_1412a9a70(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145adc2e0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1412a9ef0

// @f4 0x1412a9f60
namespace f4m_1412a9f60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412a9c00(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412a9f60(void* apArg1, int apArg2)
{
    FUN_1412a9c00(apArg1, apArg2);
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
}   // namespace f4m_1412a9f60

// @f4 0x1412a9fc0
namespace f4m_1412a9fc0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* FUN_1412a9fc0(unsigned int flags);
};

void* BSInputEventUser::FUN_1412a9fc0(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412a9fc0
