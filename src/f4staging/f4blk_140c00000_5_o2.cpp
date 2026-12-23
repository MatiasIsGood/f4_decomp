// src/f4staging/f4blk_140c00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140c05010
namespace f4m_140c05010 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

class PipboyThrottleManager;
class PipboyValue;
// A change to a Pipboy value.  src: modding community (Buffout 4 PDB, name)
struct PipboyValueChangedEvent;

// A group of Pipboy values that sends their changes together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value);
    virtual ~PipboyDataGroup();

    BSCriticalSection section;
    PipboyThrottleManager* throttleManager;
    PipboyValue* value;
};

// src: modding community (Buffout 4 PDB)
PipboyDataGroup::PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value)
    : throttleManager(&throttleManager), value(&value)
{
}
}   // namespace f4m_140c05010

// @f4 0x140c050c0
namespace f4m_140c050c0 {
extern void* DAT_142c17530;
extern void* DAT_142c17538;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c050c0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[3](arg0);
    reinterpret_cast<void (*)(char*)>(DAT_142c17538)((arg0 + 0x60));
    char* value4 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[2](arg0);
    reinterpret_cast<void (*)(char*)>(DAT_142c17530)((arg0 + 0x60));
}
}   // namespace f4m_140c050c0

// @f4 0x140c05110
namespace f4m_140c05110 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

void FUN_140c05110(Object* apArg1)
{
    EnterCriticalSection(&apArg1->m60);
}
}   // namespace f4m_140c05110

// @f4 0x140c05130
namespace f4m_140c05130 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void FUN_140c05130(Object* apArg1)
{
    LeaveCriticalSection(&apArg1->m60);
}
}   // namespace f4m_140c05130

// @f4 0x140c05150
namespace f4m_140c05150 {
// src: reasoned name
struct Settings {
    char unknown000[0xc];
    bool enabled;
};

struct Part {
    char unknown000[1];
};

struct Tag {};

struct Object {
    void* unknown000;
    Part part;
    char unknown009[0x87];
    Settings* settings;

    void FUN_140c05150();
};

void FUN_140c056c0(Part* part, const Tag* tag);

// Updates the part when enabled.
void Object::FUN_140c05150()
{
    if (settings->enabled)
        FUN_140c056c0(&part, &Tag());
}
}   // namespace f4m_140c05150

// @f4 0x140c051b0
namespace f4m_140c051b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140c051b0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c051b0

// @f4 0x140c05200
namespace f4m_140c05200 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140c05200(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c05200

// @f4 0x140c05250
namespace f4m_140c05250 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent>*, BSTEventSink<PipboyValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPipboyValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPipboyValueChangedEvent* a, const BSTEventSinkPipboyValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPipboyValueChangedEventPtrArray& array, BSTEventSinkPipboyValueChangedEvent*& key, BSTEventSinkPipboyValueChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPipboyValueChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c05250

// @f4 0x140c052b0
namespace f4m_140c052b0 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPipboyValueChangedEventPtrArray& array, BSTEventSinkPipboyValueChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPipboyValueChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c052b0

// @f4 0x140c05310
namespace f4m_140c05310 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140c05310(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140c05310

// @f4 0x140c05350
namespace f4m_140c05350 {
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
struct LockedLists140C05350 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140C05350();
};

// Starts unlocked with empty lists.
LockedLists140C05350::LockedLists140C05350() : flag(false)
{
}
}   // namespace f4m_140c05350

// @f4 0x140c053c0
namespace f4m_140c053c0 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140c053c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPipboyValueChangedEventPtrArray::FUN_140c053c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140c053c0

// @f4 0x140c05420
namespace f4m_140c05420 {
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
void FUN_140c05420(Object* object) {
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
}   // namespace f4m_140c05420

// @f4 0x140c054c0
namespace f4m_140c054c0 {
uint64_t FUN_140c05420(uint64_t);

extern unsigned char DAT_142d2a038[];

uint64_t FUN_140c054c0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x60) - 0x60) = reinterpret_cast<uintptr_t>(DAT_142d2a038);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>((arg1 + 0x60)));
    return FUN_140c05420(arg1 + 0x8);
}
}   // namespace f4m_140c054c0

// @f4 0x140c05540
namespace f4m_140c05540 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2a038[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* FUN_140c05420(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140c05540(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d2a038;
    DeleteCriticalSection(&apArg1->m60);
    FUN_140c05420(&apArg1->m8);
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
}   // namespace f4m_140c05540

// @f4 0x140c055b0
namespace f4m_140c055b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140c055b0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140c055b0

// @f4 0x140c05610
namespace f4m_140c05610 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPipboyValueChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPipboyValueChangedEvent*));
}
}   // namespace f4m_140c05610

// @f4 0x140c05650
namespace f4m_140c05650 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPipboyValueChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c05650

// @f4 0x140c05690
namespace f4m_140c05690 {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPipboyValueChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPipboyValueChangedEvent*));
}
}   // namespace f4m_140c05690

// @f4 0x140c056c0
namespace f4m_140c056c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c056c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140c056c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140c056c0;
class Unknown140c056c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140c056c0 {
public:
    virtual ~UnknownSink140c056c0();
    virtual int ProcessEvent(const UnknownEvent140c056c0* event, Unknown140c056c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140c056c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140c056c0*> sinks;
    BSTArray<UnknownSink140c056c0*> pendingRegisters;
    BSTArray<UnknownSink140c056c0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140c056c0(const UnknownEvent140c056c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140c056c0::FUN_140c056c0(const UnknownEvent140c056c0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140c056c0

// @f4 0x140c059c0
namespace f4m_140c059c0 {
void FUN_140c059c0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140c059c0

// @f4 0x140c05ae0
namespace f4m_140c05ae0 {
// src: modding community -- global handle-manager table
extern char* DAT_1458cd0a0;
// src: modding community -- unregister a form handle from the manager
void FUN_14000eea0(char* manager, void* form, int handle);

class FormHandle {
public:
    int handle;
    bool FUN_140c05ae0(void** formOut);
};

bool FormHandle::FUN_140c05ae0(void** formOut) {
    void* form = *formOut;
    if (form) {
        FUN_14000eea0(DAT_1458cd0a0 + 0x200, form, handle);
    }
    return false;
}
}   // namespace f4m_140c05ae0

// @f4 0x140c05b30
namespace f4m_140c05b30 {
struct QueuedObject
{
    const void* const* vtable;  // 00
    uint32_t refCount;  // 08
    volatile uint32_t flags;  // 0C (atomic state flags)

    uint32_t GetState() const { return flags & 0x70000000; }
};

struct ObjectQueue;

void FUN_14000e040(ObjectQueue* queue, QueuedObject* object);

struct QueueOwner
{
    const void* const* vtable;  // 00

    // The pending-object queue at +0x100.
    ObjectQueue* GetQueue() { return reinterpret_cast<ObjectQueue*>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

extern QueueOwner* DAT_1458cd0a0;

struct QueueVisitor
{
    bool FUN_140c05b30(QueuedObject* const& object);
};

// Queues the object on the owner when it is waiting (state 1 or 2); always continues.
bool QueueVisitor::FUN_140c05b30(QueuedObject* const& object)
{
    QueuedObject* item = object;
    QueueOwner* owner = DAT_1458cd0a0;
    uint32_t state = item->GetState();
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(owner->GetQueue(), item);
        // The state is read again once queued; the value is not used.
        item->GetState();
    }
    return true;
}
}   // namespace f4m_140c05b30

// @f4 0x140c05b80
namespace f4m_140c05b80 {
// Builds a data manager: registers it as the singleton, creates its root object and, for each of its eleven data
// sections, a child value under a fixed key, then initialises the section with it and lists the sections.

// The heap allocator singleton and its initialisation state (2 once created).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);

// A value in the manager's tree (objects and arrays).
struct DataValue;

// An object value: a keyed set of child values.
struct DataObject
{
    uint64_t unk00[0x13];  // 00
};

// An array value.
struct DataArray
{
    uint64_t unk00[0x10];  // 00
};

struct DataSectionEvents
{
    uint64_t unk00;  // 00
};

struct DataManager
{
    void* unk000;                // 000
    DataObject root;             // 008
    uint64_t section0[0x27];     // 0A0
    uint64_t section1[0x15];     // 1D8
    uint64_t section2[0x1b];     // 280
    uint64_t section3[0x33];     // 358
    uint64_t section4[0x1d];     // 4F0
    uint64_t section5[0x28];     // 5D8
    uint64_t section6[0x1b];     // 718
    uint64_t section7[0x47];     // 7F0
    uint64_t section8[0x16];     // A28
    uint64_t section9[0x21];     // AD8
    uint64_t section10[0x1c];    // BE0
    void* sections[11];          // CC0
    DataSectionEvents events;    // D18
};

extern DataManager* DAT_1458d0af0;

extern BSFixedString DAT_145a69290;
extern BSFixedString DAT_145a69298;
extern BSFixedString DAT_145a692a0;
extern BSFixedString DAT_145a692a8;
extern BSFixedString DAT_145a692b0;
extern BSFixedString DAT_145a692b8;
extern BSFixedString DAT_145a692c0;
extern BSFixedString DAT_145a692c8;
extern BSFixedString DAT_145a692d0;
extern BSFixedString DAT_145a692d8;
extern BSFixedString DAT_145a692e0;

DataValue* FUN_140c312d0(void* storage, DataObject* parent);
DataValue* FUN_140c04160(void* storage, DataObject* parent);
void FUN_140c31a60(DataObject* object, const BSFixedString* key, DataValue* value);
void FUN_140c405b0(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c3f890(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c33450(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c0b7d0(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c350a0(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c47d90(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c1db40(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c23490(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c4b8a0(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c3ae40(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c44370(void* section, DataSectionEvents* events, DataValue* value);
void FUN_140c46a80(DataSectionEvents* events);

static inline void* AllocateBlock(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

static inline DataValue* AddObject(DataManager* manager, const BSFixedString* key)
{
    void* storage = AllocateBlock(sizeof(DataObject));
    DataValue* value = storage ? FUN_140c312d0(storage, &manager->root) : 0;
    FUN_140c31a60(&manager->root, key, value);
    return value;
}

static inline DataValue* AddArray(DataManager* manager, const BSFixedString* key)
{
    void* storage = AllocateBlock(sizeof(DataArray));
    DataValue* value = storage ? FUN_140c04160(storage, &manager->root) : 0;
    FUN_140c31a60(&manager->root, key, value);
    return value;
}

DataManager* FUN_140c05b80(DataManager* manager)
{
    DAT_1458d0af0 = manager;
    FUN_140c312d0(&manager->root, 0);

    FUN_140c405b0(manager->section0, &manager->events, AddObject(manager, &DAT_145a692b0));
    FUN_140c3f890(manager->section1, &manager->events, AddArray(manager, &DAT_145a692d8));
    FUN_140c33450(manager->section2, &manager->events, AddArray(manager, &DAT_145a692d0));
    FUN_140c0b7d0(manager->section3, &manager->events, AddObject(manager, &DAT_145a692c0));
    FUN_140c350a0(manager->section4, &manager->events, AddArray(manager, &DAT_145a692a8));
    FUN_140c47d90(manager->section5, &manager->events, AddArray(manager, &DAT_145a692c8));
    FUN_140c1db40(manager->section6, &manager->events, AddArray(manager, &DAT_145a69290));
    FUN_140c23490(manager->section7, &manager->events, AddObject(manager, &DAT_145a69298));
    FUN_140c4b8a0(manager->section8, &manager->events, AddArray(manager, &DAT_145a692a0));
    FUN_140c3ae40(manager->section9, &manager->events, AddObject(manager, &DAT_145a692b8));
    FUN_140c44370(manager->section10, &manager->events, AddObject(manager, &DAT_145a692e0));
    FUN_140c46a80(&manager->events);

    manager->sections[0] = manager->section0;
    manager->sections[1] = manager->section1;
    manager->sections[2] = manager->section2;
    manager->sections[3] = manager->section3;
    manager->sections[4] = manager->section4;
    manager->sections[5] = manager->section5;
    manager->sections[6] = manager->section6;
    manager->sections[7] = manager->section7;
    manager->sections[8] = manager->section8;
    manager->sections[9] = manager->section9;
    manager->sections[10] = manager->section10;
    return manager;
}
}   // namespace f4m_140c05b80
