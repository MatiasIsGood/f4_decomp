// src/f4staging/f4blk_140aa0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140aad010
namespace f4m_140aad010 {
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
struct LockedLists140AAD010 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AAD010();
};

// Starts unlocked with empty lists.
LockedLists140AAD010::LockedLists140AAD010() : flag(false)
{
}
}   // namespace f4m_140aad010

// @f4 0x140aad080
namespace f4m_140aad080 {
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
struct LockedLists140AAD080 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AAD080();
};

// Starts unlocked with empty lists.
LockedLists140AAD080::LockedLists140AAD080() : flag(false)
{
}
}   // namespace f4m_140aad080

// @f4 0x140aad1f0
namespace f4m_140aad1f0 {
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

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray68* FUN_140aad1f0(SmallArray68* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_140aad1f0

// @f4 0x140aad220
namespace f4m_140aad220 {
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

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray80* FUN_140aad220(SmallArray80* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_140aad220

// @f4 0x140aad2a0
namespace f4m_140aad2a0 {
extern const void* const DAT_142d19080[];

struct RadiationSourceCountEventSource
{
    const void* const* dispatch;
    uint32_t eventState;
    volatile bool hasValue;
    struct Counts { uint32_t active; uint32_t pending; };
    union { volatile Counts counts; volatile uint64_t countState; };

    RadiationSourceCountEventSource* FUN_140aad2a0();
    void Initialize()
    {
        dispatch = DAT_142d19080;
        hasValue = false;
        counts.active = 0;
        counts.pending = 0;
        // Read back the shared counters after resetting both halves.
        countState;
    }
};

struct EventSinks;
struct RadiationSourceRegistry { void* dispatch; void* owner; EventSinks* sinkStorage; };
struct RegistryStorage;
struct RegistryOwner { void* dispatch; void* state; void* sinkContext; };
extern RadiationSourceRegistry* DAT_145a66000;
extern RegistryStorage DAT_145a66010;
extern RegistryOwner* DAT_1458cec18;

RadiationSourceRegistry* FUN_140aad4a0(RegistryStorage*, void*);
void FUN_140aafed0(void*, RadiationSourceCountEventSource*);
void FUN_140aae920(RadiationSourceCountEventSource*);

RadiationSourceCountEventSource* RadiationSourceCountEventSource::FUN_140aad2a0()
{
    Initialize();
    RadiationSourceRegistry* registry = DAT_145a66000;
    if (!registry)
    {
        registry = FUN_140aad4a0(&DAT_145a66010,
            &DAT_1458cec18->sinkContext);
        DAT_145a66000 = registry;
    }
    FUN_140aafed0(&registry->sinkStorage, this);
    FUN_140aae920(this);
    return this;
}
}   // namespace f4m_140aad2a0

// @f4 0x140aad310
namespace f4m_140aad310 {
// BSTValueEventSource<CurrentRadsDisplayMagnitude> constructor: registers the new source with its event manager.

// Value event for the displayed rads magnitude.  src: RTTI
struct CurrentRadsDisplayMagnitude {
    float magnitude;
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

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Source of a value event; listens for requests to resend its value.  src: RTTI
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    BSTValueEventSource();
    virtual int ProcessEvent(const BSTValueRequestEvent<T>& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65ed0;
extern char DAT_145a65ee0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140aa8400(void* buffer, void* manager);
void FUN_140ab0080(void* source, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >* sink);
void FUN_140aae9f0(BSTValueEventSource<CurrentRadsDisplayMagnitude>* source);

template <>
BSTValueEventSource<CurrentRadsDisplayMagnitude>::BSTValueEventSource()
{
    GlobalEventSourceHolder* holder = DAT_145a65ed0;
    if (!holder) {
        holder = FUN_140aa8400(DAT_145a65ee0, DAT_1458cec18 + 0x10);
        DAT_145a65ed0 = holder;
    }
    FUN_140ab0080(holder->source, this);
    FUN_140aae9f0(this);
}
}   // namespace f4m_140aad310

// @f4 0x140aad620
namespace f4m_140aad620 {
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

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArrayNoDtor68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_140aad620(SmallArrayNoDtor68* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_140aad620

// @f4 0x140aad660
namespace f4m_140aad660 {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140aad660();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCurrentRadiationSourceCountPtrArray::FUN_140aad660()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140aad660

// @f4 0x140aad6a0
namespace f4m_140aad6a0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140aad6a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::FUN_140aad6a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140aad6a0

// @f4 0x140aad6e0
namespace f4m_140aad6e0 {
struct ReleaseObject_140aad6e0
{
    virtual void unk00(int flags) = 0;

    long refCount;                          
};

struct SubArray_140aad6e0
{
    uint32_t size;                          
};

struct Owner_140aad6e0
{
    uint32_t flags;                         
    ReleaseObject_140aad6e0** items;        
    uint8_t unk10[0x78];                    
    SubArray_140aad6e0 subArray;            
};

void FUN_141b11be0(Owner_140aad6e0* owner);
void FUN_141b10fc0(SubArray_140aad6e0* array);

void FUN_140aad6e0(Owner_140aad6e0* owner)
{
    const uint32_t flags = owner->flags;
    const uint32_t inlineStorage = flags >> 31;

    ReleaseObject_140aad6e0** data = inlineStorage ? (ReleaseObject_140aad6e0**)&owner->items : owner->items;
    if (data != 0)
    {
        uint32_t count = owner->subArray.size;
        ReleaseObject_140aad6e0** slot = inlineStorage ? (ReleaseObject_140aad6e0**)&owner->items : owner->items;
        for (uint32_t i = 0; i < count; ++i)
        {
            ReleaseObject_140aad6e0* element = *slot;
            if (element != 0 && _InterlockedDecrement(&element->refCount) == 0)
                element->unk00(1);
            ++slot;
        }
        FUN_141b11be0(owner);
        owner->subArray.size = 0;
    }
    FUN_141b10fc0(&owner->subArray);
}
}   // namespace f4m_140aad6e0

// @f4 0x140aad8e0
namespace f4m_140aad8e0 {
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
void FUN_140aad8e0(Object* object) {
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
}   // namespace f4m_140aad8e0

// @f4 0x140aad980
namespace f4m_140aad980 {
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
void FUN_140aad980(Object* object) {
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
}   // namespace f4m_140aad980

// @f4 0x140aada80
namespace f4m_140aada80 {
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

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArrayNoDtor68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_140aada80(SmallArrayNoDtor68* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_140aada80

// @f4 0x140aadaf0
namespace f4m_140aadaf0 {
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

// src: RTTI (CurrentRadiationSourceCount): the event; its value is 4 bytes.
struct CurrentRadiationSourceCount {
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CurrentRadiationSourceCount>>* DAT_145a66000;  // where requests come from

void FUN_140ab0d40(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140aae920(BSTValueEventSource<CurrentRadiationSourceCount>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CurrentRadiationSourceCount>::~BSTValueEventSource()
{
    if (DAT_145a66000) {
        FUN_140ab0d40(DAT_145a66000->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140aae920(this);
    }
}

// src: RTTI (BSTValueEventSource<CurrentRadiationSourceCount>'s destructor, written out as a free function).
void FUN_140aadaf0(BSTValueEventSource<CurrentRadiationSourceCount>* source)
{
    source->BSTValueEventSource<CurrentRadiationSourceCount>::~BSTValueEventSource();
}
}   // namespace f4m_140aadaf0

// @f4 0x140aadb80
namespace f4m_140aadb80 {
extern "C" void* DAT_142d19020[];
extern "C" void* DAT_142d19008[];
extern "C" uint8_t* DAT_145a65ed0;
extern "C" void FUN_140ab0ee0(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140aae9f0(void* self);

struct AutoSpinLock_140aadb80 {
    BSSpinLock* lock;
    AutoSpinLock_140aadb80(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140aadb80() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140aadb80 {
    uint8_t val;
    ~FlagWrap_140aadb80() {
        if (val) val = 0;
    }
};

struct EventSink_140aadb80 {
    void* vtbl;
    ~EventSink_140aadb80() {
        vtbl = DAT_142d19008;
    }
};

struct EventSource_140aadb80 : EventSink_140aadb80 {
    uint8_t pad08[0x4];
    FlagWrap_140aadb80 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_140aadb80();
};

// Unregisters and clears the UCurrentRadsDisplayMagnitude value event source under spin-lock.
// src: reasoned name
EventSource_140aadb80::~EventSource_140aadb80()
{
    vtbl = DAT_142d19020;
    if (DAT_145a65ed0) {
        FUN_140ab0ee0(DAT_145a65ed0 + 0x10, this);
    }
    {
        AutoSpinLock_140aadb80 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140aae9f0(this);
    }
}
}   // namespace f4m_140aadb80

// @f4 0x140aadc10
namespace f4m_140aadc10 {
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

// src: RTTI (CurrentRadsPercentOfLethal): the event; its value is 4 bytes.
struct CurrentRadsPercentOfLethal {
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>* DAT_145a65610;  // where requests come from

void FUN_140ab1080(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140aaeac0(BSTValueEventSource<CurrentRadsPercentOfLethal>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CurrentRadsPercentOfLethal>::~BSTValueEventSource()
{
    if (DAT_145a65610) {
        FUN_140ab1080(DAT_145a65610->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140aaeac0(this);
    }
}

// src: RTTI (BSTValueEventSource<CurrentRadsPercentOfLethal>'s destructor, written out as a free function).
void FUN_140aadc10(BSTValueEventSource<CurrentRadsPercentOfLethal>* source)
{
    source->BSTValueEventSource<CurrentRadsPercentOfLethal>::~BSTValueEventSource();
}
}   // namespace f4m_140aadc10

// @f4 0x140aadca0
namespace f4m_140aadca0 {
struct RegisteredObject140aadca0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140aad8e0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66008;

void FUN_140aadca0(RegisteredObject140aadca0* self)
{
    FUN_140aad8e0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66008 = nullptr;
}
}   // namespace f4m_140aadca0

// @f4 0x140aadcd0
namespace f4m_140aadcd0 {
struct RegisteredObject140aadcd0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140aad980(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66000;

void FUN_140aadcd0(RegisteredObject140aadcd0* self)
{
    FUN_140aad980(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66000 = nullptr;
}
}   // namespace f4m_140aadcd0

// @f4 0x140aadef0
namespace f4m_140aadef0 {
class LazySource;

float FUN_140aaaf90(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_ptr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_ptr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_ptr8* FUN_140aadef0(LazyValue_f32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140aaaf90(cache->source));
    }
    return cache;
}
}   // namespace f4m_140aadef0

// @f4 0x140aadf30
namespace f4m_140aadf30 {
template <class T>
class BSTOptional
{
public:
    BSTOptional& operator=(const T& aValue)
    {
        if (bHasValue)
            Value = aValue;
        else
        {
            new (&Value) T(aValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

struct Lambda_140aab4b0
{
    bool FUN_140aab4b0() const;
    char pad00[8];
};

template <class F>
struct BSTCachedCalculation_Bool
{
    BSTOptional<bool> Cache;    // 0x00
    char pad02[6];
    F Calculation;              // 0x08

    bool& operator()()
    {
        if (!Cache.bHasValue)
        {
            bool value = Calculation.FUN_140aab4b0();
            Cache = value;
        }
        return Cache.Value;
    }
};

struct Target_140aadf30
{
    char pad000[0x180];
    unsigned int uiAmount;      // 0x180
};

struct Lambda_140aadf30
{
    BSTCachedCalculation_Bool<Lambda_140aab4b0>* pFlag;   // 0x08
    Target_140aadf30* pTarget;                              // 0x10

    unsigned int operator()() const { return (*pFlag)() ? pTarget->uiAmount : 0; }
};

struct BSTCachedCalculation_140aadf30
{
    BSTOptional<unsigned int> Cache;    // 0x00
    Lambda_140aadf30 Calculation;       // 0x08

    unsigned int& FUN_140aadf30();
};

// src: PC_PDB_2019 0x140aadf30 (BSTCachedCalculation<lambda>::operator())
unsigned int& BSTCachedCalculation_140aadf30::FUN_140aadf30()
{
    if (!Cache.bHasValue)
    {
        unsigned int value = Calculation();
        Cache = value;
    }
    return Cache.Value;
}
}   // namespace f4m_140aadf30

// @f4 0x140aadfa0
namespace f4m_140aadfa0 {
// src: reasoned
struct PipboyManager { bool QPipboyActive() const; };
class Actor;
namespace PowerArmor { bool QActorInPowerArmor(const Actor& a); }
extern PipboyManager* DAT_1459d9dd0;
extern Actor* DAT_145aa4388;
struct Cached_140aadfa0 {
    bool value;
    bool computed;
};
bool& FUN_140aadfa0(Cached_140aadfa0* self)
{
    if (!self->computed) {
        bool result;
        if (DAT_1459d9dd0->QPipboyActive() && !PowerArmor::QActorInPowerArmor(*DAT_145aa4388))
            result = true;
        else
            result = false;
        self->value = result;
        if (!self->computed)
            self->computed = true;
    }
    return self->value;
}
}   // namespace f4m_140aadfa0
