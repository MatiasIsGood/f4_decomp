// src/f4staging/f4blk_141b10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b1d030
namespace f4m_141b1d030 {
extern void* DAT_145b5bd38;
extern void* DAT_145b5bd40;

void* FUN_141b1d380(void** list);

// Thread start and shutdown notifications.  src: modding community (CommonLibF4 BSThreadEvent)
struct BSThreadEvent {
    static void InitSDM();
};

// Sets up the thread event's shared data the first time it is needed.  src: modding community (CommonLibF4 + Address Library)
void BSThreadEvent::InitSDM()
{
    if (!DAT_145b5bd38) {
        DAT_145b5bd38 = FUN_141b1d380(&DAT_145b5bd40);
    }
}
}   // namespace f4m_141b1d030

// @f4 0x141b1d060
namespace f4m_141b1d060 {
struct Service_141b1d060
{
    char pad00[8];
    char sub[8];                // 0x08
};

extern Service_141b1d060* DAT_145b5bd38;

void FUN_141b1db80(void* sub, void* arg);

void FUN_141b1d060(void* arg)
{
    if (DAT_145b5bd38)
        FUN_141b1db80(DAT_145b5bd38->sub, arg);
}
}   // namespace f4m_141b1d060

// @f4 0x141b1d080
namespace f4m_141b1d080 {
// src: reasoned; the global at 0x145b5bd38 keeps a list at +8
struct Registry_145b5bd38 {
    void* unk00;     // 00
    char list[8];    // 08
};

extern Registry_145b5bd38* DAT_145b5bd38;

void FUN_141b1dd90(void* list, void* item);

// src: reasoned; FUN_141b1dd90 on the global registry list with the item, when the registry exists. Name unknown.
void FUN_141b1d080(void* item)
{
    Registry_145b5bd38* registry = DAT_145b5bd38;
    if (registry) {
        FUN_141b1dd90(registry->list, item);
    }
}
}   // namespace f4m_141b1d080

// @f4 0x141b1d0a0
namespace f4m_141b1d0a0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b5bd38;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_141b1d0a0() {
    if (DAT_145b5bd38) {
        DAT_145b5bd38->Destroy(false);
        DAT_145b5bd38 = nullptr;
    }
}
}   // namespace f4m_141b1d0a0

// @f4 0x141b1d100
namespace f4m_141b1d100 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b1d100(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b1d100

// @f4 0x141b1d150
namespace f4m_141b1d150 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141b1d150(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b1d150

// @f4 0x141b1d1a0
namespace f4m_141b1d1a0 {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTEventSink<BSThreadEvent::ThreadEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSThreadEvent_ThreadEventEqualFunctor {
    bool operator()(const BSTEventSinkBSThreadEvent_ThreadEvent* a, const BSTEventSinkBSThreadEvent_ThreadEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSThreadEvent_ThreadEventPtrArray& array, BSTEventSinkBSThreadEvent_ThreadEvent*& key, BSTEventSinkBSThreadEvent_ThreadEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSThreadEvent_ThreadEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b1d1a0

// @f4 0x141b1d200
namespace f4m_141b1d200 {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSThreadEvent_ThreadEventPtrArray& array, BSTEventSinkBSThreadEvent_ThreadEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSThreadEvent_ThreadEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b1d200

// @f4 0x141b1d260
namespace f4m_141b1d260 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b1d260: construct the array allocator and base, then return it.
void* FUN_141b1d260(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b1d260

// @f4 0x141b1d2a0
namespace f4m_141b1d2a0 {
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
struct LockedLists141B1D2A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B1D2A0();
};

// Starts unlocked with empty lists.
LockedLists141B1D2A0::LockedLists141B1D2A0() : flag(false)
{
}
}   // namespace f4m_141b1d2a0

// @f4 0x141b1d380
namespace f4m_141b1d380 {
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* base);

extern void* DAT_145b5bd38;
extern const void* const DAT_142e0b418[];

namespace BSThreadEvent {
namespace {

struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Source {
    Source();

    const void* const* vftable;
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
    uint8_t pad59[7];
};

// src: PC_PDB_2019 0x141b1d380
Source::Source() : notifying(false)
{
    void* storage = reinterpret_cast<uint8_t*>(this) + 0x60;
    DAT_145b5bd38 = storage ? reinterpret_cast<uint8_t*>(storage) - 0x60 : nullptr;
    vftable = DAT_142e0b418;
}

}
}
}   // namespace f4m_141b1d380

// @f4 0x141b1d430
namespace f4m_141b1d430 {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b1d430();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSThreadEvent_ThreadEventPtrArray::FUN_141b1d430()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b1d430

// @f4 0x141b1d490
namespace f4m_141b1d490 {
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
void FUN_141b1d490(Object* object) {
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
}   // namespace f4m_141b1d490

// @f4 0x141b1d5d0
namespace f4m_141b1d5d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0b418[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b5bd38;
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b1d490(void*, int);

void* FUN_141b1d5d0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0b418;
    DAT_145b5bd38 = 0;
    FUN_141b1d490(&apArg1->m8, apArg2);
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
}   // namespace f4m_141b1d5d0

// @f4 0x141b1d640
namespace f4m_141b1d640 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141b1d640(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141b1d640(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b1d640

// @f4 0x141b1d6a0
namespace f4m_141b1d6a0 {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSThreadEvent_ThreadEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSThreadEvent_ThreadEvent*));
}
}   // namespace f4m_141b1d6a0

// @f4 0x141b1d6e0
namespace f4m_141b1d6e0 {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSThreadEvent_ThreadEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b1d6e0

// @f4 0x141b1d740
namespace f4m_141b1d740 {
extern unsigned char DAT_145b5bd40[];
extern void* DAT_145b5bd38;
void* FUN_141b1d380(void*);

void FUN_141b1d740()
{
    if (DAT_145b5bd38 == 0)
    {
        DAT_145b5bd38 = FUN_141b1d380(DAT_145b5bd40);
    }
}
}   // namespace f4m_141b1d740

// @f4 0x141b1d770
namespace f4m_141b1d770 {
extern unsigned char DAT_145b5bd40[];
extern void* DAT_145b5bd38;
void* FUN_141b1d380(void*);

void FUN_141b1d770()
{
    if (DAT_145b5bd38 == 0)
    {
        DAT_145b5bd38 = FUN_141b1d380(DAT_145b5bd40);
    }
}
}   // namespace f4m_141b1d770

// @f4 0x141b1d7a0
namespace f4m_141b1d7a0 {
// BSThreadEvent::`anonymous_namespace'::Source: the singleton object (destroyed through its virtual destructor).
class BSThreadEvent_Anonymous_namespace_Source {
public:
    virtual ~BSThreadEvent_Anonymous_namespace_Source();
};

extern BSThreadEvent_Anonymous_namespace_Source* g_145b5bd38;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSThreadEvent::`anonymous_namespace'::Source,BSTSingletonSDMOpStaticBuffer>
struct BSThreadEvent_Anonymous_namespace_SourceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSThreadEvent_Anonymous_namespace_SourceSDM::KillSDM()
{
    if (g_145b5bd38) {
        g_145b5bd38->~BSThreadEvent_Anonymous_namespace_Source();
        g_145b5bd38 = nullptr;
    }
}
}   // namespace f4m_141b1d7a0

// @f4 0x141b1d7d0
namespace f4m_141b1d7d0 {
// BSThreadEvent::`anonymous_namespace'::Source: the singleton object (destroyed through its virtual destructor).
class BSThreadEvent_Anonymous_namespace_Source {
public:
    virtual ~BSThreadEvent_Anonymous_namespace_Source();
};

extern BSThreadEvent_Anonymous_namespace_Source* g_145b5bd38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSThreadEvent::`anonymous_namespace'::Source,BSTSingletonSDMOpStaticBuffer<BSThreadEvent::`anonymous_namespace'::Source>>>
struct BSThreadEvent_Anonymous_namespace_SourceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSThreadEvent_Anonymous_namespace_SourceSDMBase::KillSDM()
{
    if (g_145b5bd38) {
        g_145b5bd38->~BSThreadEvent_Anonymous_namespace_Source();
        g_145b5bd38 = nullptr;
    }
}
}   // namespace f4m_141b1d7d0

// @f4 0x141b1d800
namespace f4m_141b1d800 {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSThreadEvent_ThreadEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSThreadEvent_ThreadEvent*));
}
}   // namespace f4m_141b1d800

// @f4 0x141b1d830
namespace f4m_141b1d830 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b1d830Functor {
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
        Unknown141b1d830Functor functor;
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

class UnknownEvent141b1d830;
class Unknown141b1d830;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b1d830 {
public:
    virtual ~UnknownSink141b1d830();
    virtual int ProcessEvent(const UnknownEvent141b1d830* event, Unknown141b1d830* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b1d830 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b1d830*> sinks;
    BSTArray<UnknownSink141b1d830*> pendingRegisters;
    BSTArray<UnknownSink141b1d830*> pendingUnregisters;
    int8_t notifying;

    void FUN_141b1d830(const UnknownEvent141b1d830* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b1d830::FUN_141b1d830(const UnknownEvent141b1d830* event)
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
}   // namespace f4m_141b1d830

// @f4 0x141b1db80
namespace f4m_141b1db80 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_141b1db80(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141b1db80

// @f4 0x141b1dd30
namespace f4m_141b1dd30 {
void FUN_141b1dd30(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141b1dd30

// @f4 0x141b1dd90
namespace f4m_141b1dd90 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_141b1dd30(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b1dd90(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b1dd30(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b1dd90

// @f4 0x141b1df80
namespace f4m_141b1df80 {
struct DispatchObject141b1df80 { const void* dispatch; };
extern const char DAT_142e0b428[];

DispatchObject141b1df80* FUN_141b1df80(DispatchObject141b1df80* self)
{
    self->dispatch = DAT_142e0b428;
    return self;
}
}   // namespace f4m_141b1df80

// @f4 0x141b1dfa0
namespace f4m_141b1dfa0 {
// The destructor of IMemoryStoreBase: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase();
};

IMemoryStoreBase::~IMemoryStoreBase()
{
}
}   // namespace f4m_141b1dfa0

// @f4 0x141b1dfc0
namespace f4m_141b1dfc0 {
struct DispatchObject141b1dfc0 { const void* dispatch; };
extern const char DAT_142e0b458[];

DispatchObject141b1dfc0* FUN_141b1dfc0(DispatchObject141b1dfc0* self)
{
    self->dispatch = DAT_142e0b458;
    return self;
}
}   // namespace f4m_141b1dfc0

// @f4 0x141b1dfe0
namespace f4m_141b1dfe0 {
// src: RTTI
class IMemoryStoreBase
{
public:
    IMemoryStoreBase() {}
    virtual ~IMemoryStoreBase();

    void FUN_141b1dfe0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IMemoryStoreBase::FUN_141b1dfe0()
{
    this->IMemoryStoreBase::IMemoryStoreBase();
}
}   // namespace f4m_141b1dfe0
