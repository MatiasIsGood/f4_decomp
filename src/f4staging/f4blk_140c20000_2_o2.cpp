// src/f4staging/f4blk_140c20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140c22010
namespace f4m_140c22010 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140c22010(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c22010

// @f4 0x140c22050
namespace f4m_140c22050 {
void FUN_1400115b0(void* apArg1);

int FUN_140c22050(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140c22050

// @f4 0x140c22090
namespace f4m_140c22090 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140c22090(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c22090

// @f4 0x140c221d0
namespace f4m_140c221d0 {
struct Manager140c221d0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140c221d0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140c221d0* DAT_145a65b28;
extern Source140c221d0* DAT_1458cec18;
extern char DAT_145a65d10[];
Manager140c221d0* FUN_140a9bce0(void* storage, void* source);
void FUN_140c22a40(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140c221d0(void* item)
{
    Manager140c221d0* manager = DAT_145a65b28;
    if (manager == NULL)
    {
        manager = FUN_140a9bce0(DAT_145a65d10, DAT_1458cec18->data);
        DAT_145a65b28 = manager;
    }
    FUN_140c22a40(manager->items, item);
}
}   // namespace f4m_140c221d0

// @f4 0x140c22220
namespace f4m_140c22220 {
struct Registry_140c22220
{
    uint8_t unk00[0x10];
    uint8_t items[1]; // 0x10
};

struct Settings_140c22220
{
    uint8_t unk00[0x10];
    uint8_t source[1]; // 0x10
};

struct Factory_140c22220;

extern Registry_140c22220* DAT_145a65b30;
extern Settings_140c22220* DAT_1458cec18;
extern Factory_140c22220   DAT_145a65d80;

Registry_140c22220* FUN_140a9bad0(Factory_140c22220* factory, void* source);
void                FUN_140c22e50(void* items, void* item);

// Adds the item to the registry, creating the registry on first use.
void FUN_140c22220(void* item)
{
    Registry_140c22220* registry = DAT_145a65b30;
    if (!registry)
    {
        registry = FUN_140a9bad0(&DAT_145a65d80, DAT_1458cec18->source);
        DAT_145a65b30 = registry;
    }
    FUN_140c22e50(registry->items, item);
}
}   // namespace f4m_140c22220

// @f4 0x140c22270
namespace f4m_140c22270 {
struct Node_140c22270;
struct Leaf_140c22270;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140c22270 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140c22270* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140c22270* AsLeaf();
};

struct Node_140c22270 {
    uint8_t unk00[0x128];
    Object_140c22270** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140c219a0(void* visitor, Leaf_140c22270* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140c22270(Object_140c22270* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140c22270* leaf = object->AsLeaf()) {
            result = FUN_140c219a0(visitor, leaf);
        } else if (Node_140c22270* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140c22270* child = node->children[i];
                result = FUN_140c22270(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140c22270

// @f4 0x140c22430
namespace f4m_140c22430 {
// The event type the source holds.  src: RTTI
class IsPipboyActiveEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a65b30;
extern char DAT_145a65d80;
extern HubKey* DAT_1458cec18;
EventHub* FUN_140a9bad0(void* storage, void* key);
void FUN_140c22e50(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void FUN_140c22840(BSTValueEventSource<IsPipboyActiveEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<IsPipboyActiveEvent>::BSTValueEventSource(const IsPipboyActiveEvent& initial)
    : current(initial)
{
    if (!DAT_145a65b30)
        DAT_145a65b30 = FUN_140a9bad0(&DAT_145a65d80, DAT_1458cec18->key);
    FUN_140c22e50(DAT_145a65b30->dispatcher, this);
    FUN_140c22840(this);
}
}   // namespace f4m_140c22430

// @f4 0x140c22540
namespace f4m_140c22540 {
extern "C" void* DAT_142d2acb8[];
extern "C" void* DAT_142d2aca0[];
extern "C" uint8_t* DAT_145a65b30;
extern "C" void FUN_140c23190(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140c22840(void* self);

struct AutoSpinLock_140c22540 {
    BSSpinLock* lock;
    AutoSpinLock_140c22540(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140c22540() {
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

struct FlagWrap_140c22540 {
    uint8_t val;
    ~FlagWrap_140c22540() {
        if (val) val = 0;
    }
};

struct EventSink_140c22540 {
    void* vtbl;
    ~EventSink_140c22540() {
        vtbl = DAT_142d2aca0;
    }
};

struct EventSource_140c22540 : EventSink_140c22540 {
    uint8_t pad08[0x1];
    FlagWrap_140c22540 flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource_140c22540();
};

// Unregisters and clears the VIsPipboyActiveEvent value event source under spin-lock.
// src: reasoned name
EventSource_140c22540::~EventSource_140c22540()
{
    vtbl = DAT_142d2acb8;
    if (DAT_145a65b30) {
        FUN_140c23190(DAT_145a65b30 + 0x10, this);
    }
    {
        AutoSpinLock_140c22540 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140c22840(this);
    }
}
}   // namespace f4m_140c22540

// @f4 0x140c22690
namespace f4m_140c22690 {
void FUN_1404338f0(void* c, void* v);
void FUN_140433d30(void* c, void* v);
struct SubCollection { char entries[0x18]; };
struct Registration { char prefix[0x68]; SubCollection list; };
struct Update { Registration* registration; };
struct Owner { void* store; bool add; bool pending; };
int FUN_140c22690(Owner* self, Update* update)
{
    Registration* registration = update->registration;
    if (!registration) { self->pending = false; return 1; }
    if (self->pending) { self->pending = false; return 1; }
    if (self->add) { FUN_1404338f0(&registration->list, self->store); self->pending = false; return 1; }
    FUN_140433d30(&registration->list, self->store);
    self->pending = false;
    return 1;
}
}   // namespace f4m_140c22690

// @f4 0x140c22730
namespace f4m_140c22730 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IsPipboyActiveEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VIsPipboyActiveEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c22730

// @f4 0x140c22780
namespace f4m_140c22780 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IsPipboyActiveEvent;

template <class T> class BSTValueEventSource;

void FUN_140c22540(BSTValueEventSource<IsPipboyActiveEvent>* object);  // BSTValueEventSource<IsPipboyActiveEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<IsPipboyActiveEvent>'s vtable, .?AV?$BSTValueEventSource@VIsPipboyActiveEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<IsPipboyActiveEvent>* object, unsigned int flags)
{
    FUN_140c22540(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c22780

// @f4 0x140c227e0
namespace f4m_140c227e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140c1eef0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140c227e0(void* apArg1, int apArg2)
{
    FUN_140c1eef0(apArg1, apArg2);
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
}   // namespace f4m_140c227e0

// @f4 0x140c22840
namespace f4m_140c22840 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65b28;
extern char DAT_145a65d10;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a9bce0(void* table, char* name);
void FUN_140c22a40(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140c22840(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65b28)
            DAT_145a65b28 = FUN_140a9bce0(&DAT_145a65d10, DAT_1458cec18 + 0x10);
        FUN_140c22a40(&DAT_145a65b28->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65b28)
            DAT_145a65b28 = FUN_140a9bce0(&DAT_145a65d10, DAT_1458cec18 + 0x10);
        FUN_140c22a40(&DAT_145a65b28->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140c22840

// @f4 0x140c22a40
namespace f4m_140c22a40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c22a40Functor {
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
        Unknown140c22a40Functor functor;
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

class UnknownEvent140c22a40;
class Unknown140c22a40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140c22a40 {
public:
    virtual ~UnknownSink140c22a40();
    virtual int ProcessEvent(const UnknownEvent140c22a40* event, Unknown140c22a40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140c22a40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140c22a40*> sinks;
    BSTArray<UnknownSink140c22a40*> pendingRegisters;
    BSTArray<UnknownSink140c22a40*> pendingUnregisters;
    int8_t notifying;

    void FUN_140c22a40(const UnknownEvent140c22a40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140c22a40::FUN_140c22a40(const UnknownEvent140c22a40* event)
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
}   // namespace f4m_140c22a40

// @f4 0x140c22e50
namespace f4m_140c22e50 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    void FUN_140c22e50(BSTEventSink* sink);
};

void BSTEventSource::FUN_140c22e50(BSTEventSink* sink) {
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
}   // namespace f4m_140c22e50
