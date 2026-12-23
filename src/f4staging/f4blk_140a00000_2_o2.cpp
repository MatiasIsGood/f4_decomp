// src/f4staging/f4blk_140a00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a020f0
namespace f4m_140a020f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a020f0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a020f0

// @f4 0x140a02140
namespace f4m_140a02140 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a02140(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a02140

// @f4 0x140a02190
namespace f4m_140a02190 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a024a0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60100;   // the static object
extern LazyResult* DAT_145a600f8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a02190(LazyArgument* argument)
{
    if (!DAT_145a600f8) {
        DAT_145a600f8 = FUN_140a024a0(&DAT_145a60100, argument);
    }
}
}   // namespace f4m_140a02190

// @f4 0x140a021c0
namespace f4m_140a021c0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a024a0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60100;   // the static object
extern LazyResult* DAT_145a600f8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a021c0(LazyArgument* argument)
{
    if (!DAT_145a600f8) {
        DAT_145a600f8 = FUN_140a024a0(&DAT_145a60100, argument);
    }
}
}   // namespace f4m_140a021c0

// @f4 0x140a021f0
namespace f4m_140a021f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a021f0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a021f0

// @f4 0x140a02250
namespace f4m_140a02250 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a02250(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a02250

// @f4 0x140a022b0
namespace f4m_140a022b0 {
// 0x140a022b0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a600f8;
extern "C" char DAT_145a60100;
extern "C" void* DAT_1458cec18;
extern "C" void* FUN_140a024a0(void*, void*);
extern "C" void FUN_140a02a40(void*, void*);

void FUN_140a022b0(void* self) {
    void* p = DAT_145a600f8;
    if (!p) {
        p = FUN_140a024a0(&DAT_145a60100, (char*)DAT_1458cec18 + 0x10);
        DAT_145a600f8 = p;
    }
    FUN_140a02a40((char*)p + 0x10, self);
}
}   // namespace f4m_140a022b0

// @f4 0x140a02320
namespace f4m_140a02320 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a02320(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a02320

// @f4 0x140a02350
namespace f4m_140a02350 {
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
struct LockedLists140A02350 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A02350();
};

// Starts unlocked with empty lists.
LockedLists140A02350::LockedLists140A02350() : flag(false)
{
}
}   // namespace f4m_140a02350

// @f4 0x140a02550
namespace f4m_140a02550 {
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEvent;  // BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a02550();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray::FUN_140a02550()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a02550

// @f4 0x140a025a0
namespace f4m_140a025a0 {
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
    void FUN_140a025a0();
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

void ObjectStub::FUN_140a025a0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a025a0

// @f4 0x140a026a0
namespace f4m_140a026a0 {
extern void FUN_140a025a0(void *pEventSource);
extern const void *DAT_142c4b900[];
extern unsigned __int64 DAT_145a600f8;

void FUN_140a026a0(void *pThis)
{
    FUN_140a025a0((char *)pThis + 0x10);
    *(const void **)pThis = DAT_142c4b900;
    DAT_145a600f8 = 0;
}
}   // namespace f4m_140a026a0

// @f4 0x140a026f0
namespace f4m_140a026f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct UIAdvanceMenusFunctionCompleteEvent;

// src: RTTI (BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a026f0(unsigned int flags);
};

template <>
void* BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>::FUN_140a026f0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a026f0

// @f4 0x140a02740
namespace f4m_140a02740 {
extern void* DAT_145a600f8;
extern const void* const DAT_142c4b900[];
void FUN_140a025a0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfUIAdvanceMenusFunctionCompleteEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfUIAdvanceMenusFunctionCompleteEvent(void* object, uint32_t flags) {
    FUN_140a025a0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a600f8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a02740

// @f4 0x140a027b0
namespace f4m_140a027b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a01e60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a027b0(void* apArg1, int apArg2)
{
    FUN_140a01e60(apArg1, apArg2);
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
}   // namespace f4m_140a027b0

// @f4 0x140a02810
namespace f4m_140a02810 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a02810(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a02810

// @f4 0x140a02870
namespace f4m_140a02870 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a02870(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a02870

// @f4 0x140a028b0
namespace f4m_140a028b0 {
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEvent;  // BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>

// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a028b0

// @f4 0x140a02910
namespace f4m_140a02910 {
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
};

extern BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent* g_145a600f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSingleton::KillSDM()
{
    if (g_145a600f8) {
        g_145a600f8->~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
        g_145a600f8 = nullptr;
    }
}
}   // namespace f4m_140a02910

// @f4 0x140a02940
namespace f4m_140a02940 {
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
};

extern BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent* g_145a600f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>
struct BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSDMBase::KillSDM()
{
    if (g_145a600f8) {
        g_145a600f8->~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
        g_145a600f8 = nullptr;
    }
}
}   // namespace f4m_140a02940

// @f4 0x140a02970
namespace f4m_140a02970 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a02970(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a02970

// @f4 0x140a029a0
namespace f4m_140a029a0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct UIAdvanceMenusFunctionCompleteEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent >* g_145a600f8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a600f8) {
        g_145a600f8->~EventSource();
        g_145a600f8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a029a0

// @f4 0x140a02a40
namespace f4m_140a02a40 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void FUN_140a02a40(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a02a40(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a02a40

// @f4 0x140a02bf0
namespace f4m_140a02bf0 {
void FUN_140a02bf0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a02bf0

// @f4 0x140a02c50
namespace f4m_140a02c50 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a02bf0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a02c50(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a02c50(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a02bf0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a02c50

// @f4 0x140a02f50
namespace f4m_140a02f50 {
extern "C" void* DAT_142d13550;
extern "C" void* DAT_142d13308;
extern "C" void* DAT_145a600f8;
extern "C" void* DAT_1458cd0a0;
extern "C" void* DAT_145a60168;
extern "C" void FUN_140a02c50(void* source, void* sink);
extern "C" void* FUN_140ae5ca0(void* name);
extern "C" void FUN_140ae5ad0(void* renderer);
extern "C" bool FUN_141b6e100(void* entry);
extern "C" void FUN_14000e6f0(void* queue, void* entry);
extern "C" void FUN_141b41e60(void* str);

// src: PC_PDB_2019 0x140a02f50
void FUN_140a02f50(void* self)
{
    *(void**)self = &DAT_142d13550;

    void* source = DAT_145a600f8;
    if (source)
        FUN_140a02c50((char*)source + 0x10, self);

    void* name = (char*)self + 0x10;
    void* renderer = FUN_140ae5ca0(name);
    if (renderer)
        FUN_140ae5ad0(renderer);

    void* entry = *(void**)((char*)self + 0x18);
    if (entry) {
        void* db = DAT_1458cd0a0;
        if (FUN_141b6e100(entry)) {
            uint32_t current = *(uint32_t*)((char*)db + 0x8b700);
            const uint32_t* pCurrent = &current;
            const uint32_t& previous = *pCurrent + 0x1ff;
            void* queue = (char*)db + 0x88700 + (size_t)(previous % 0x200) * 24;
            FUN_14000e6f0(queue, entry);
        }
    }

    FUN_141b41e60(name);
    *(void**)self = &DAT_142d13308;
    DAT_145a60168 = 0;
}
}   // namespace f4m_140a02f50
