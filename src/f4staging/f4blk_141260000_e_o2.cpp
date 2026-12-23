// src/f4staging/f4blk_141260000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14126e010
namespace f4m_14126e010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14126e010(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14126e010

// @f4 0x14126e090
namespace f4m_14126e090 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14126e090(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14126e090

// @f4 0x14126e0b0
namespace f4m_14126e0b0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_14126e0b0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14126e0b0

// @f4 0x14126e0f0
namespace f4m_14126e0f0 {
struct Manager14126e0f0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source14126e0f0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager14126e0f0* DAT_145a64368;
extern Source14126e0f0* DAT_1458cec18;
extern char DAT_145a64a20[];
Manager14126e0f0* FUN_140a57590(void* storage, void* source);
void FUN_14126e900(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_14126e0f0(void* item)
{
    Manager14126e0f0* manager = DAT_145a64368;
    if (manager == NULL)
    {
        manager = FUN_140a57590(DAT_145a64a20, DAT_1458cec18->data);
        DAT_145a64368 = manager;
    }
    FUN_14126e900(manager->items, item);
}
}   // namespace f4m_14126e0f0

// @f4 0x14126e260
namespace f4m_14126e260 {
extern "C" void* DAT_142d870b8[];
extern "C" uint8_t* DAT_145a64358;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64940[];
extern "C" uint8_t* FUN_140a570c0(void* guard, uint8_t* arg);
extern "C" void FUN_14126ecc0(void* mgrPlus10, void* self);
extern "C" void FUN_14126e680(void* self);

struct LockFields_14126e260 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_14126e260() : owningThread(0), lockCount(0) {}
};

struct PadBase_14126e260 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_14126e260() { flag = 0; }
};

struct EventSink_14126e260 {
    void* vtbl;
    EventSink_14126e260() { vtbl = DAT_142d870b8; }
};

struct EventSource_14126e260 : EventSink_14126e260, PadBase_14126e260 {
    uint8_t pad_mid[0x3];
    LockFields_14126e260 lock;
    EventSource_14126e260();
};

// Constructs the 7_BSTValueEventSource_VFaderMenuDisplayState_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_14126e260::EventSource_14126e260()
{
    if (!DAT_145a64358) {
        DAT_145a64358 = FUN_140a570c0(DAT_145a64940, DAT_1458cec18 + 0x10);
    }
    FUN_14126ecc0(DAT_145a64358 + 0x10, this);
    FUN_14126e680(this);
}
}   // namespace f4m_14126e260

// @f4 0x14126e2d0
namespace f4m_14126e2d0 {
extern unsigned char DAT_143806230[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void FUN_14126e840();
void* FUN_1420419c0(void*);
void FUN_142043cf0(void*, void*, void (*)(), void*);

void* FUN_14126e2d0(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = FUN_1420419c0(DAT_145a66dd0);
    }
    FUN_142043cf0(DAT_1458d0898, DAT_143806230, FUN_14126e840, object2);
    return object;
}
}   // namespace f4m_14126e2d0

// @f4 0x14126e3e0
namespace f4m_14126e3e0 {
extern "C" void* DAT_142d870b8[];
extern "C" void* DAT_142d870a0[];
extern "C" uint8_t* DAT_145a64358;
extern "C" void FUN_14126efc0(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_14126e680(void* self);

struct AutoSpinLock_14126e3e0 {
    BSSpinLock* lock;
    AutoSpinLock_14126e3e0(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_14126e3e0() {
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

struct FlagWrap_14126e3e0 {
    uint8_t val;
    ~FlagWrap_14126e3e0() {
        if (val) val = 0;
    }
};

struct EventSink_14126e3e0 {
    void* vtbl;
    ~EventSink_14126e3e0() {
        vtbl = DAT_142d870a0;
    }
};

struct EventSource_14126e3e0 : EventSink_14126e3e0 {
    uint8_t pad08[0x10];
    FlagWrap_14126e3e0 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_14126e3e0();
};

// Unregisters and clears the VFaderMenuDisplayState value event source under spin-lock.
// src: reasoned name
EventSource_14126e3e0::~EventSource_14126e3e0()
{
    vtbl = DAT_142d870b8;
    if (DAT_145a64358) {
        FUN_14126efc0(DAT_145a64358 + 0x10, this);
    }
    {
        AutoSpinLock_14126e3e0 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_14126e680(this);
    }
}
}   // namespace f4m_14126e3e0

// @f4 0x14126e480
namespace f4m_14126e480 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14126e480 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14126e480 {
    RefCounted14126e480* object;

    SmartPointer14126e480* FUN_14126e480(const SmartPointer14126e480& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14126e480* SmartPointer14126e480::FUN_14126e480(const SmartPointer14126e480& other)
{
    RefCounted14126e480* newObject = other.object;
    RefCounted14126e480* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14126e480

// @f4 0x14126e4c0
namespace f4m_14126e4c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_14126e4c0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_14126e4c0

// @f4 0x14126e568
namespace f4m_14126e568 {
struct FaderMenuPrimaryBase_14126e568 {
    virtual ~FaderMenuPrimaryBase_14126e568();
    char pad[0x8];
};

struct FaderMenuSecondaryBase_14126e568 {
    virtual ~FaderMenuSecondaryBase_14126e568();
};

class FaderMenu : public FaderMenuPrimaryBase_14126e568, public FaderMenuSecondaryBase_14126e568 {
public:
    // src: RTTI 0x14126e568
    virtual ~FaderMenu();
};


template <class T>
void InstantiateVtable_14126e568() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14126e568<FaderMenu>();
}   // namespace f4m_14126e568

// @f4 0x14126e580
namespace f4m_14126e580 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FaderMenuDisplayState;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VFaderMenuDisplayState@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14126e580

// @f4 0x14126e5d0
namespace f4m_14126e5d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14126e3e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14126e5d0(void* apArg1, int apArg2)
{
    FUN_14126e3e0(apArg1, apArg2);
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
}   // namespace f4m_14126e5d0

// @f4 0x14126e630
namespace f4m_14126e630 {
extern "C" void FUN_14126d4e0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_14126e630(unsigned int flag);
};

void *ObjectStub::FUN_14126e630(unsigned int flag)
{
    FUN_14126d4e0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_14126e630

// @f4 0x14126e780
namespace f4m_14126e780 {
extern "C" {
    void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
    void FUN_14126e680(void* obj);
}

struct _LockGuard_14126e780 {
    BSSpinLock* lock;
    _LockGuard_14126e780(BSSpinLock* l) : lock(l) { FUN_1400244d0(l, 0); }
    ~_LockGuard_14126e780() {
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

struct _Obj_14126e780 {
    uint8_t pad00[0x18];
    uint8_t flag;
    uint8_t pad_mid[0x3];
    BSSpinLock lock;

    // Acquires the object spinlock, clears dirty flag, and calls reset helper.
    // src: reasoned name
    void LockedReset_14126e780();
};

void _Obj_14126e780::LockedReset_14126e780() {
    _LockGuard_14126e780 guard(&lock);
    if (flag) {
        flag = 0;
    }
    FUN_14126e680(this);
}
}   // namespace f4m_14126e780

// @f4 0x14126e900
namespace f4m_14126e900 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14126e900Functor {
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
        Unknown14126e900Functor functor;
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

class UnknownEvent14126e900;
class Unknown14126e900;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14126e900 {
public:
    virtual ~UnknownSink14126e900();
    virtual int ProcessEvent(const UnknownEvent14126e900* event, Unknown14126e900* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14126e900 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14126e900*> sinks;
    BSTArray<UnknownSink14126e900*> pendingRegisters;
    BSTArray<UnknownSink14126e900*> pendingUnregisters;
    int8_t notifying;

    void FUN_14126e900(const UnknownEvent14126e900* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14126e900::FUN_14126e900(const UnknownEvent14126e900* event)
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
}   // namespace f4m_14126e900

// @f4 0x14126ecc0
namespace f4m_14126ecc0 {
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
void FUN_14126ecc0(RegistrationLists* lists, void* item)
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
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_14126ecc0

// @f4 0x14126ef30
namespace f4m_14126ef30 {
struct SpinLock;
void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);

struct SpinLock
{
    uint32_t ownerThread;
    long recursionCount;

    void Leave()
    {
        const long count = recursionCount;
        if (count - 1 == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&recursionCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&recursionCount);
        }
    }
};

struct UpdateAccess
{
    SpinLock* lock;

    void Enter(SpinLock& target)
    {
        lock = &target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Leave();
    }
};

struct Rectangle
{
    float left;
    float top;
    float right;
    float bottom;
};

struct OptionalRectangle
{
    Rectangle bounds;
    bool valid;
};

struct Viewport
{
    virtual ~Viewport();
    OptionalRectangle rectangle;
    SpinLock lock;

    bool FUN_14126ef30(const Rectangle& bounds);
};

bool FUN_14126ee90(OptionalRectangle* current, const Rectangle& bounds);
void FUN_14126e680(Viewport* viewport);

bool Viewport::FUN_14126ef30(const Rectangle& bounds)
{
    UpdateAccess access;
    access.Enter(lock);

    const bool changed = FUN_14126ee90(&rectangle, bounds);
    if (changed)
        FUN_14126e680(this);

    access.Leave();
    return changed;
}
}   // namespace f4m_14126ef30

// @f4 0x14126efc0
namespace f4m_14126efc0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a62120(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_14126efc0(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140a62120(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14126efc0
