// src/f4staging/f4blk_140a30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a32170
namespace f4m_140a32170 {
// FUN_140a32170: adds a_item to the locked list under the list's lock.

struct ReadWriteLock
{
    volatile long writerThread;
    volatile long lockValue;
};

void FUN_141b10930(ReadWriteLock* a_lock) throw();
void FUN_141b10bf0(ReadWriteLock* a_lock) throw();

struct ScopedLock
{
    explicit ScopedLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedLock() throw()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    ReadWriteLock* lock;
};

struct ItemList
{
    void FUN_140a31ee0(void** a_item) throw();
};

struct LockedItemList
{
    void FUN_140a32170(void* a_item);

    ReadWriteLock lock;
    unsigned char pad08[8];
    ItemList items;
};

void LockedItemList::FUN_140a32170(void* a_item)
{
    ScopedLock locker(&lock);
    void* item = a_item;
    items.FUN_140a31ee0(&item);
}
}   // namespace f4m_140a32170

// @f4 0x140a321b0
namespace f4m_140a321b0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a32980(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61250;   // the static object
extern LazyResult* DAT_145a61240;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a321b0(LazyArgument* argument)
{
    if (!DAT_145a61240) {
        DAT_145a61240 = FUN_140a32980(&DAT_145a61250, argument);
    }
}
}   // namespace f4m_140a321b0

// @f4 0x140a321e0
namespace f4m_140a321e0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a32a30(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a612c0;   // the static object
extern LazyResult* DAT_145a61248;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a321e0(LazyArgument* argument)
{
    if (!DAT_145a61248) {
        DAT_145a61248 = FUN_140a32a30(&DAT_145a612c0, argument);
    }
}
}   // namespace f4m_140a321e0

// @f4 0x140a32210
namespace f4m_140a32210 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a32980(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61250;   // the static object
extern LazyResult* DAT_145a61240;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a32210(LazyArgument* argument)
{
    if (!DAT_145a61240) {
        DAT_145a61240 = FUN_140a32980(&DAT_145a61250, argument);
    }
}
}   // namespace f4m_140a32210

// @f4 0x140a32240
namespace f4m_140a32240 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a32a30(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a612c0;   // the static object
extern LazyResult* DAT_145a61248;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a32240(LazyArgument* argument)
{
    if (!DAT_145a61248) {
        DAT_145a61248 = FUN_140a32a30(&DAT_145a612c0, argument);
    }
}
}   // namespace f4m_140a32240

// @f4 0x140a32270
namespace f4m_140a32270 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a32270(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a32270

// @f4 0x140a322d0
namespace f4m_140a322d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a322d0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a322d0

// @f4 0x140a32330
namespace f4m_140a32330 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a32330(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a32330

// @f4 0x140a32390
namespace f4m_140a32390 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a32390(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a32390

// @f4 0x140a323f0
namespace f4m_140a323f0 {
struct Manager140a323f0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a323f0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a323f0* DAT_145a61248;
extern Source140a323f0* DAT_1458cec18;
extern char DAT_145a612c0[];
Manager140a323f0* FUN_140a32a30(void* storage, void* source);
void FUN_140a33b80(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a323f0(void* item)
{
    Manager140a323f0* manager = DAT_145a61248;
    if (manager == NULL)
    {
        manager = FUN_140a32a30(DAT_145a612c0, DAT_1458cec18->data);
        DAT_145a61248 = manager;
    }
    FUN_140a33b80(manager->items, item);
}
}   // namespace f4m_140a323f0

// @f4 0x140a32440
namespace f4m_140a32440 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140a316d0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140a31860(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140a32440(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140a316d0(list, key, 0, last);
            if (found != 0) {
                FUN_140a31860(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140a31860(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140a32440

// @f4 0x140a32530
namespace f4m_140a32530 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a32530(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a32530

// @f4 0x140a32550
namespace f4m_140a32550 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a32550(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a32550

// @f4 0x140a32570
namespace f4m_140a32570 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a32570Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, Unknown140a32570Functor& functor, uint32_t count, uint32_t itemSize);

// A 12-byte item: three 32-bit values.
struct Unknown140a32570Item {
    float x;
    float y;
    float z;
};

static const uint32_t kUnknown140a32570ItemSize = 0xc;

// A position in a BSTArray.
template <class T>
class Unknown140a32570Iterator {
public:
    explicit Unknown140a32570Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140a32570Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140a32570Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 12-byte items on the heap allocator.
class Unknown140a32570 {
public:
    Unknown140a32570(const Unknown140a32570& other);

    Unknown140a32570Item* Data() const { return static_cast<Unknown140a32570Item*>(allocator.data); }

    Unknown140a32570Iterator<const Unknown140a32570Item> begin() const
    {
        const Unknown140a32570Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140a32570Iterator<const Unknown140a32570Item>(first);
    }
    Unknown140a32570Iterator<const Unknown140a32570Item> end() const
    {
        const Unknown140a32570Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140a32570Iterator<const Unknown140a32570Item>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown140a32570Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, kUnknown140a32570ItemSize);
        functor.vtable = DAT_142c496c8;
    }

    void Add(const Unknown140a32570Item& item)
    {
        Unknown140a32570Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown140a32570ItemSize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140a32570Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies the items of other.
Unknown140a32570::Unknown140a32570(const Unknown140a32570& other)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Add(item);
    }
}
}   // namespace f4m_140a32570

// @f4 0x140a32670
namespace f4m_140a32670 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a32670(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a32670

// @f4 0x140a326f0
namespace f4m_140a326f0 {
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
struct LockedLists140A326F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A326F0();
};

// Starts unlocked with empty lists.
LockedLists140A326F0::LockedLists140A326F0() : flag(false)
{
}
}   // namespace f4m_140a326f0

// @f4 0x140a32760
namespace f4m_140a32760 {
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
struct LockedLists140A32760 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A32760();
};

// Starts unlocked with empty lists.
LockedLists140A32760::LockedLists140A32760() : flag(false)
{
}
}   // namespace f4m_140a32760

// @f4 0x140a327d0
namespace f4m_140a327d0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void FUN_140a32570(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* FUN_140a327d0(OptionalInPlaceF18* optional)
{
    optional->present = false;
    FUN_140a32570(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a327d0

// @f4 0x140a328e0
namespace f4m_140a328e0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void FUN_140a32570(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* FUN_140a328e0(OptionalInPlaceF18* optional)
{
    optional->present = false;
    FUN_140a32570(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a328e0

// @f4 0x140a32910
namespace f4m_140a32910 {
extern "C" void* DAT_142d15980[];
extern "C" uint8_t* DAT_145a61240;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a61250[];
extern "C" uint8_t* FUN_140a32980(void* guard, uint8_t* arg);
extern "C" void FUN_140a34190(void* mgrPlus10, void* self);
extern "C" void FUN_140a33630(void* self);

struct LockFields_140a32910 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a32910() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a32910 {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase_140a32910() { flag = 0; }
};

struct EventSink_140a32910 {
    void* vtbl;
    EventSink_140a32910() { vtbl = DAT_142d15980; }
};

struct EventSource_140a32910 : EventSink_140a32910, PadBase_140a32910 {
    uint8_t pad_mid[0x7];
    LockFields_140a32910 lock;
    EventSource_140a32910();
};

// Constructs the 7_BSTValueEventSource_VExplosiveIndicatorResultE value event source and registers it with its manager.
// src: reasoned name
EventSource_140a32910::EventSource_140a32910()
{
    if (!DAT_145a61240) {
        DAT_145a61240 = FUN_140a32980(DAT_145a61250, DAT_1458cec18 + 0x10);
    }
    FUN_140a34190(DAT_145a61240 + 0x10, this);
    FUN_140a33630(this);
}
}   // namespace f4m_140a32910

// @f4 0x140a32ae0
namespace f4m_140a32ae0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void FUN_140a32570(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* FUN_140a32ae0(OptionalInPlaceF18* optional)
{
    optional->present = false;
    FUN_140a32570(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a32ae0

// @f4 0x140a32b30
namespace f4m_140a32b30 {
void FUN_140a32570(void* apThis);

void* FUN_140a32b30(void* apThis)
{
	FUN_140a32570(apThis);
	return apThis;
}
}   // namespace f4m_140a32b30

// @f4 0x140a32b50
namespace f4m_140a32b50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a32b50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a32b50

// @f4 0x140a32b70
namespace f4m_140a32b70 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140a32b70(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140a32b70

// @f4 0x140a32bb0
namespace f4m_140a32bb0 {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a32bb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkExplosiveIndicatorResultEventPtrArray::FUN_140a32bb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a32bb0

// @f4 0x140a32bf0
namespace f4m_140a32bf0 {
struct HUDExplosiveIndicatorData;  // HUDExplosiveIndicatorData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a32bf0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HUDExplosiveIndicatorDataArray::FUN_140a32bf0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a32bf0

// @f4 0x140a32c90
namespace f4m_140a32c90 {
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
    void FUN_140a32c90();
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

void ObjectStub::FUN_140a32c90()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a32c90

// @f4 0x140a32d30
namespace f4m_140a32d30 {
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
    void FUN_140a32d30();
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

void ObjectStub::FUN_140a32d30()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a32d30

// @f4 0x140a32dd0
namespace f4m_140a32dd0 {
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void FUN_140a32dd0(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        FUN_141b10fc0(&optional->array);
        FUN_141b11250(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a32dd0

// @f4 0x140a32e70
namespace f4m_140a32e70 {
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void FUN_140a32e70(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        FUN_141b10fc0(&optional->array);
        FUN_141b11250(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a32e70

// @f4 0x140a32f30
namespace f4m_140a32f30 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61240;

struct EventSource140a32f30 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a32f30();
};
// BSTEventSource destructor.
void FUN_140a32c90(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a32f30::FUN_140a32f30()
{
    FUN_140a32c90(source);
    vftable = DAT_142c4b900;
    DAT_145a61240 = NULL;
}
}   // namespace f4m_140a32f30

// @f4 0x140a32f60
namespace f4m_140a32f60 {
struct RegisteredObject140a32f60 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a32d30(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61248;

void FUN_140a32f60(RegisteredObject140a32f60* self)
{
    FUN_140a32d30(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61248 = nullptr;
}
}   // namespace f4m_140a32f60

// @f4 0x140a32f90
namespace f4m_140a32f90 {
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void FUN_140a32f90(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        FUN_141b10fc0(&optional->array);
        FUN_141b11250(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a32f90

// @f4 0x140a32fd0
namespace f4m_140a32fd0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140a32fd0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140a32fd0
