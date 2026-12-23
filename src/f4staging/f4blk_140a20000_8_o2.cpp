// src/f4staging/f4blk_140a20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a28150
namespace f4m_140a28150 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a28150(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a28150

// @f4 0x140a281a0
namespace f4m_140a281a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a281a0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a281a0

// @f4 0x140a281f0
namespace f4m_140a281f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a281f0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a281f0

// @f4 0x140a28240
namespace f4m_140a28240 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a28240(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a28240

// @f4 0x140a28290
namespace f4m_140a28290 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a28290(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a28290

// @f4 0x140a282e0
namespace f4m_140a282e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a282e0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a282e0

// @f4 0x140a28330
namespace f4m_140a28330 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a28d70(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60e90;   // the static object
extern LazyResult* DAT_145a60e70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a28330(LazyArgument* argument)
{
    if (!DAT_145a60e70) {
        DAT_145a60e70 = FUN_140a28d70(&DAT_145a60e90, argument);
    }
}
}   // namespace f4m_140a28330

// @f4 0x140a28360
namespace f4m_140a28360 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a28e20(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60f00;   // the static object
extern LazyResult* DAT_145a60e78;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a28360(LazyArgument* argument)
{
    if (!DAT_145a60e78) {
        DAT_145a60e78 = FUN_140a28e20(&DAT_145a60f00, argument);
    }
}
}   // namespace f4m_140a28360

// @f4 0x140a28390
namespace f4m_140a28390 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a28ed0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60f70;   // the static object
extern LazyResult* DAT_145a60e80;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a28390(LazyArgument* argument)
{
    if (!DAT_145a60e80) {
        DAT_145a60e80 = FUN_140a28ed0(&DAT_145a60f70, argument);
    }
}
}   // namespace f4m_140a28390

// @f4 0x140a283c0
namespace f4m_140a283c0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a28d70(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60e90;   // the static object
extern LazyResult* DAT_145a60e70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a283c0(LazyArgument* argument)
{
    if (!DAT_145a60e70) {
        DAT_145a60e70 = FUN_140a28d70(&DAT_145a60e90, argument);
    }
}
}   // namespace f4m_140a283c0

// @f4 0x140a283f0
namespace f4m_140a283f0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a28e20(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60f00;   // the static object
extern LazyResult* DAT_145a60e78;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a283f0(LazyArgument* argument)
{
    if (!DAT_145a60e78) {
        DAT_145a60e78 = FUN_140a28e20(&DAT_145a60f00, argument);
    }
}
}   // namespace f4m_140a283f0

// @f4 0x140a28420
namespace f4m_140a28420 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a28ed0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60f70;   // the static object
extern LazyResult* DAT_145a60e80;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a28420(LazyArgument* argument)
{
    if (!DAT_145a60e80) {
        DAT_145a60e80 = FUN_140a28ed0(&DAT_145a60f70, argument);
    }
}
}   // namespace f4m_140a28420

// @f4 0x140a28450
namespace f4m_140a28450 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a28450(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a28450

// @f4 0x140a284b0
namespace f4m_140a284b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a284b0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a284b0

// @f4 0x140a28510
namespace f4m_140a28510 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a28510(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a28510

// @f4 0x140a28570
namespace f4m_140a28570 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a28570(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a28570

// @f4 0x140a285d0
namespace f4m_140a285d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a285d0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a285d0

// @f4 0x140a28630
namespace f4m_140a28630 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a28630(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a28630

// @f4 0x140a28690
namespace f4m_140a28690 {
struct Manager140a28690 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a28690 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a28690* DAT_145a60e80;
extern Source140a28690* DAT_1458cec18;
extern char DAT_145a60f70[];
Manager140a28690* FUN_140a28ed0(void* storage, void* source);
void FUN_140a2a590(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a28690(void* item)
{
    Manager140a28690* manager = DAT_145a60e80;
    if (manager == NULL)
    {
        manager = FUN_140a28ed0(DAT_145a60f70, DAT_1458cec18->data);
        DAT_145a60e80 = manager;
    }
    FUN_140a2a590(manager->items, item);
}
}   // namespace f4m_140a28690

// @f4 0x140a287c0
namespace f4m_140a287c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a287c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a287c0

// @f4 0x140a287e0
namespace f4m_140a287e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a287e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a287e0

// @f4 0x140a28800
namespace f4m_140a28800 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// BSTArray of one element type: the heap block, then the element count.
struct ElementArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10

    ElementArray* FUN_140a28800();
};

// Constructor: an empty array.
ElementArray* ElementArray::FUN_140a28800()
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_140a28800

// @f4 0x140a28820
namespace f4m_140a28820 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a28820(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a28820

// @f4 0x140a28840
namespace f4m_140a28840 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a28840Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140a28840Functor& functor, uint32_t count, uint32_t itemSize);

class Actor;

// A handle to an Actor.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
struct Unknown140a28840Handle {
    uint32_t handle;
};

// One hit marker of the HUD.  src: PC_PDB_2019 HUDDirectionalHitIndicatorData
struct HUDDirectionalHitIndicatorData {
    HUDDirectionalHitIndicatorData(const HUDDirectionalHitIndicatorData& aCopy)
        : TimeHitOccurred(aCopy.TimeHitOccurred), AngleToPlayer(aCopy.AngleToPlayer), CalculatedAlpha(aCopy.CalculatedAlpha), hWhoHitMe(aCopy.hWhoHitMe), IsNew(aCopy.IsNew)
    {
    }

    uint64_t TimeHitOccurred;
    float AngleToPlayer;
    float CalculatedAlpha;
    Unknown140a28840Handle hWhoHitMe;
    bool IsNew;
};
// A position in a BSTArray.
template <class T>
class Unknown140a28840Iterator {
public:
    explicit Unknown140a28840Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown140a28840Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140a28840Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 0x140a28840
template <class T, class Allocator>
class BSTArray {
public:
    Unknown140a28840Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.data);
        }
        return Unknown140a28840Iterator<const T>(first);
    }
    Unknown140a28840Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.data) + base.size;
        }
        return Unknown140a28840Iterator<const T>(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140a28840Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown140a28840Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x140a28840
    BSTArray* FUN_140a28840(const BSTArray& aCopy);

    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator>
BSTArray<T, Allocator>* BSTArray<T, Allocator>::FUN_140a28840(const BSTArray& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}

template class BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>;
}   // namespace f4m_140a28840

// @f4 0x140a28950
namespace f4m_140a28950 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a28950(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a28950

// @f4 0x140a289e0
namespace f4m_140a289e0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a289e0 {
public:
    BSTEventSource_140a289e0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a289e0::BSTEventSource_140a289e0() : notifying(false)
{
}
}   // namespace f4m_140a289e0

// @f4 0x140a28a50
namespace f4m_140a28a50 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a28a50 {
public:
    BSTEventSource_140a28a50();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a28a50::BSTEventSource_140a28a50() : notifying(false)
{
}
}   // namespace f4m_140a28a50

// @f4 0x140a28ac0
namespace f4m_140a28ac0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a28ac0 {
public:
    BSTEventSource_140a28ac0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a28ac0::BSTEventSource_140a28ac0() : notifying(false)
{
}
}   // namespace f4m_140a28ac0

// @f4 0x140a28b30
namespace f4m_140a28b30 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void FUN_140a28840(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* FUN_140a28b30(OptionalInPlaceF18* optional)
{
    optional->present = false;
    FUN_140a28840(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a28b30

// @f4 0x140a28cd0
namespace f4m_140a28cd0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void FUN_140a28840(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* FUN_140a28cd0(OptionalInPlaceF18* optional)
{
    optional->present = false;
    FUN_140a28840(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a28cd0

// @f4 0x140a28d00
namespace f4m_140a28d00 {
extern "C" void* DAT_142d15388[];
extern "C" uint8_t* DAT_145a60e78;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a60f00[];
extern "C" uint8_t* FUN_140a28e20(void* guard, uint8_t* arg);
extern "C" void FUN_140a2adf0(void* mgrPlus10, void* self);
extern "C" void FUN_140a29f10(void* self);

struct LockFields_140a28d00 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a28d00() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a28d00 {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase_140a28d00() { flag = 0; }
};

struct EventSink_140a28d00 {
    void* vtbl;
    EventSink_140a28d00() { vtbl = DAT_142d15388; }
};

struct EventSource_140a28d00 : EventSink_140a28d00, PadBase_140a28d00 {
    uint8_t pad_mid[0x7];
    LockFields_140a28d00 lock;
    EventSource_140a28d00();
};

// Constructs the 7_BSTValueEventSource_VDirectionalHitIndicatorRe value event source and registers it with its manager.
// src: reasoned name
EventSource_140a28d00::EventSource_140a28d00()
{
    if (!DAT_145a60e78) {
        DAT_145a60e78 = FUN_140a28e20(DAT_145a60f00, DAT_1458cec18 + 0x10);
    }
    FUN_140a2adf0(DAT_145a60e78 + 0x10, this);
    FUN_140a29f10(this);
}
}   // namespace f4m_140a28d00

// @f4 0x140a28f80
namespace f4m_140a28f80 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void FUN_140a28840(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* FUN_140a28f80(OptionalInPlaceF18* optional)
{
    optional->present = false;
    FUN_140a28840(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a28f80
