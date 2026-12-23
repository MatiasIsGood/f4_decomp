// src/f4staging/f4blk_140e90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>

// @f4 0x140e950a0
namespace f4m_140e950a0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d43588[];
extern const void* const DAT_142d435a8[];

struct FixedString140e950a0 {
    const char* data;
};

struct FactoryManager140e950a0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140e950a0* FUN_1409c8300();
// Register a creator under a name.
void FUN_1409c8690(void* factories, const FixedString140e950a0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140e950a0 {
    const void* const* vftable;

    AutoRegisterCreator140e950a0* FUN_140e950a0(const FixedString140e950a0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140e950a0* AutoRegisterCreator140e950a0::FUN_140e950a0(const FixedString140e950a0& name)
{
    vftable = DAT_142d43588;
    void* self = this;
    FUN_1409c8690(FUN_1409c8300()->factories, name, self);
    vftable = DAT_142d435a8;
    return this;
}
}   // namespace f4m_140e950a0

// @f4 0x140e950f0
namespace f4m_140e950f0 {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *DAT_142d43588;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *FUN_1409c8300();
void FUN_1409c8690(void *manager, void *creator, RegisterObject **registered);

void *FUN_140e950f0(RegisterObject *self, void *creator)
{
    self->vtable = &DAT_142d43588;

    RegisterObject *registered = self;
    FUN_1409c8690(&FUN_1409c8300()->unk008, creator, &registered);

    return self;
}
}   // namespace f4m_140e950f0

// @f4 0x140e95140
namespace f4m_140e95140 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCopyGraphVariableChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const int& initial);
}   // namespace f4m_140e95140

// @f4 0x140e951a0
namespace f4m_140e951a0 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCopyGraphVariableChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140e951a0

// @f4 0x140e95200
namespace f4m_140e95200 {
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
PointerEntryArray* FUN_140e95200(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140e95200

// @f4 0x140e952d0
namespace f4m_140e952d0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140e952d0 {
    virtual ~RefCountedItem_140e952d0();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140e952d0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_140e952d0(RefCountedItemArray_140e952d0* array)
{
    RefCountedItem_140e952d0** items = static_cast<RefCountedItem_140e952d0**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140e952d0* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_140e952d0

// @f4 0x140e95360
namespace f4m_140e95360 {
// FUN_140e95360: runs FUN_140e952d0 on its part at +0x20, then FUN_140f1c6c0 on itself.
// src: reasoned (name unknown)
struct Inner_140e95360 {
    uint64_t unk00;  // 00

    void FUN_140e952d0();
};

struct Object_140e95360 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_140e95360 part;  // 20

    void FUN_140f1c6c0();
    void FUN_140e95360();
};

void Object_140e95360::FUN_140e95360()
{
    part.FUN_140e952d0();
    FUN_140f1c6c0();
}
}   // namespace f4m_140e95360

// @f4 0x140e95380
namespace f4m_140e95380 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_140e95380(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::FUN_140e95380(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e95380

// @f4 0x140e953d0
namespace f4m_140e953d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_140e953d0(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::FUN_140e953d0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e953d0

// @f4 0x140e95420
namespace f4m_140e95420 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140e95420(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140e95420

// @f4 0x140e95490
namespace f4m_140e95490 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140e95490(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140e95490

// @f4 0x140e95500
namespace f4m_140e95500 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MountInteraction;

class RefrInteraction;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VRefrInteraction@@@@)
template <>
struct IBSTCreator<RefrInteraction> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMountInteraction@@VRefrInteraction@@@@)
template <>
struct BSTDerivedCreator<MountInteraction, RefrInteraction> : public IBSTCreator<RefrInteraction> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MountInteraction, RefrInteraction>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MountInteraction, RefrInteraction>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MountInteraction, RefrInteraction>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e95500

// @f4 0x140e95550
namespace f4m_140e95550 {
// FUN_140e95550: MountInteraction, virtual function slot 0 (deleting destructor): tears down
// the member at +0x20 and the base interaction, then returns the object to the small-block
// pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct MountInteractionData
{
    void FUN_140e952d0();
};

struct MountInteraction
{
    MountInteraction* FUN_140e95550(unsigned int a_flags);
    void FUN_140f1c6c0();

    unsigned char pad00[0x20];
    MountInteractionData data;
};

MountInteraction* MountInteraction::FUN_140e95550(unsigned int a_flags)
{
    data.FUN_140e952d0();
    FUN_140f1c6c0();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140e95550

// @f4 0x140e955f0
namespace f4m_140e955f0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140e955f0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140e955f0

// @f4 0x140e95630
namespace f4m_140e95630 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140e95630(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140e95630

// @f4 0x140e956b0
namespace f4m_140e956b0 {
class MemoryManager;
class MountInteraction;
class RefrInteraction;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MountInteraction* FUN_140e93910(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MountInteraction, RefrInteraction> {
public:
    virtual ~BSTDerivedCreator();
    virtual MountInteraction* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MountInteraction* BSTDerivedCreator<MountInteraction, RefrInteraction>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x38;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140e93910(storage);
    }
    return nullptr;
}
}   // namespace f4m_140e956b0

// @f4 0x140e95700
namespace f4m_140e95700 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MountInteraction;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVSyncQueueObj@@)
class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj() {}
};

// src: RTTI (.?AVRefrInteraction@@)
class RefrInteraction : public SyncQueueObj {
public:
    virtual ~RefrInteraction() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MountInteraction, RefrInteraction>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MountInteraction, RefrInteraction>* creator, RefrInteraction* object)
{
    delete object;
}
}   // namespace f4m_140e95700

// @f4 0x140e95720
namespace f4m_140e95720 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140e95720
{
    NiRefObject** data;  // 00
};

void FUN_140e95720(RefObjectPtrArray_140e95720* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140e95720

// @f4 0x140e95770
namespace f4m_140e95770 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140e95770(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140e95770(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_140e95770

// @f4 0x140e957b0
namespace f4m_140e957b0 {
uint64_t FUN_140f63330(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint32_t FUN_140e957b0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    FUN_140f63330((arg1 + 0x20), arg1 + 0x10, static_cast<uint32_t>(static_cast<uint8_t>(arg2)), value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value3;
    return value3;
}
}   // namespace f4m_140e957b0

// @f4 0x140e957f0
namespace f4m_140e957f0 {
extern "C" void FUN_140f63310(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140e957f0(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    FUN_140f63310(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140e957f0

// @f4 0x140e95880
namespace f4m_140e95880 {
class Actor;

class ActorCopyGraphVariableChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140e95880(BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>* object)
{
}
}   // namespace f4m_140e95880

// @f4 0x140e95890
namespace f4m_140e95890 {
class Actor;

class ActorCopyGraphVariableChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140e95890(BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>* object)
{
}
}   // namespace f4m_140e95890

// @f4 0x140e958a0
namespace f4m_140e958a0 {
// The linker folds every out-of-line copy of the VC++ 2012 CRT inline
// time() to this one thunk, a tail call on the CRT's _time64 entry.

__time64_t FUN_140e958a0(__time64_t *timer)
{
    return _time64(timer);
}
}   // namespace f4m_140e958a0

// @f4 0x140e958b0
namespace f4m_140e958b0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140e958b0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140e958b0

// @f4 0x140e958d0
namespace f4m_140e958d0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140e958d0(void **item);
};

bool HolderStub::FUN_140e958d0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140e958d0

// @f4 0x140e95910
namespace f4m_140e95910 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_140e95910(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_140e95910

// @f4 0x140e95930
namespace f4m_140e95930 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_140e95930(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_140e95930

// @f4 0x140e95960
namespace f4m_140e95960 {
uint32_t *FUN_140e95960(uint32_t *destination, const uint32_t *source) {
  *destination = *source;
  return destination;
}
}   // namespace f4m_140e95960

// @f4 0x140e95970
namespace f4m_140e95970 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e95970(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e95970

// @f4 0x140e959c0
namespace f4m_140e959c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e959c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e959c0

// @f4 0x140e95a30
namespace f4m_140e95a30 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140e95a30(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140e95a30

// @f4 0x140e95a90
namespace f4m_140e95a90 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140e95a90(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140e95a90

// @f4 0x140e95ad0
namespace f4m_140e95ad0 {
struct Object;
struct Owner;
Owner* FUN_140ec2520(Object* object);
void FUN_140eee3b0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95ad0(Object* object)
{
    FUN_140eee3b0(FUN_140ec2520(object), object);
}
}   // namespace f4m_140e95ad0

// @f4 0x140e95b00
namespace f4m_140e95b00 {
struct Object;
struct Owner;
Owner* FUN_140ec2520(Object* object);
void FUN_140ef6480(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95b00(Object* object)
{
    FUN_140ef6480(FUN_140ec2520(object), object);
}
}   // namespace f4m_140e95b00

// @f4 0x140e95b30
namespace f4m_140e95b30 {
struct Object;
struct Owner;
Owner* FUN_140ec2600(Object* object);
void FUN_140eedcf0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95b30(Object* object)
{
    FUN_140eedcf0(FUN_140ec2600(object), object);
}
}   // namespace f4m_140e95b30

// @f4 0x140e95b60
namespace f4m_140e95b60 {
struct Object;
struct Owner;
Owner* FUN_140ec2600(Object* object);
void FUN_140ef5e00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95b60(Object* object)
{
    FUN_140ef5e00(FUN_140ec2600(object), object);
}
}   // namespace f4m_140e95b60

// @f4 0x140e95b90
namespace f4m_140e95b90 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec2600();
void FUN_140ee4cf0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e95b90()
{
    Scratch scratch;
    FUN_140ee4cf0(FUN_140ec2600(), &scratch);
}
}   // namespace f4m_140e95b90

// @f4 0x140e95bc0
namespace f4m_140e95bc0 {
struct Object;
struct Owner;
Owner* FUN_140ec26a0(Object* object);
void FUN_140eedea0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95bc0(Object* object)
{
    FUN_140eedea0(FUN_140ec26a0(object), object);
}
}   // namespace f4m_140e95bc0

// @f4 0x140e95bf0
namespace f4m_140e95bf0 {
struct Object;
struct Owner;
Owner* FUN_140ec26a0(Object* object);
void FUN_140ef5fa0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95bf0(Object* object)
{
    FUN_140ef5fa0(FUN_140ec26a0(object), object);
}
}   // namespace f4m_140e95bf0

// @f4 0x140e95c20
namespace f4m_140e95c20 {
// src: reasoned layout from this function: the record passed on
struct PointerIntsArgument {
    void* pointer;    // 00
    int32_t first;    // 08
    int32_t second;   // 0C
};

class TripleHandler;
TripleHandler* FUN_140ec26a0();                                              // the handler
void FUN_140ee4ff0(TripleHandler* handler, PointerIntsArgument* argument);   // takes the record

// src: the function's name is not known. Passes the three arguments, as one record, to the handler from FUN_140ec26a0.
void FUN_140e95c20(void* pointer, int32_t first, int32_t second)
{
    PointerIntsArgument argument = { pointer, first, second };
    FUN_140ee4ff0(FUN_140ec26a0(), &argument);
}
}   // namespace f4m_140e95c20

// @f4 0x140e95c50
namespace f4m_140e95c50 {
struct Object;
struct Owner;
Owner* FUN_140ec2740(Object* object);
void FUN_140eee050(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95c50(Object* object)
{
    FUN_140eee050(FUN_140ec2740(object), object);
}
}   // namespace f4m_140e95c50

// @f4 0x140e95c80
namespace f4m_140e95c80 {
struct Object;
struct Owner;
Owner* FUN_140ec2740(Object* object);
void FUN_140ef6140(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95c80(Object* object)
{
    FUN_140ef6140(FUN_140ec2740(object), object);
}
}   // namespace f4m_140e95c80

// @f4 0x140e95cb0
namespace f4m_140e95cb0 {
uint64_t FUN_140ec2740();
uint64_t FUN_140ee52f0(uint64_t, uint64_t);

uint64_t FUN_140e95cb0(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    outputValue1 = value1;
    const uint64_t callResult1 = FUN_140ec2740();
    const uint64_t callResult2 = FUN_140ee52f0(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140e95cb0

// @f4 0x140e95ce0
namespace f4m_140e95ce0 {
struct Object;
struct Owner;
Owner* FUN_140ec27e0(Object* object);
void FUN_140eee200(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95ce0(Object* object)
{
    FUN_140eee200(FUN_140ec27e0(object), object);
}
}   // namespace f4m_140e95ce0

// @f4 0x140e95d10
namespace f4m_140e95d10 {
struct Object;
struct Owner;
Owner* FUN_140ec27e0(Object* object);
void FUN_140ef62e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95d10(Object* object)
{
    FUN_140ef62e0(FUN_140ec27e0(object), object);
}
}   // namespace f4m_140e95d10

// @f4 0x140e95d40
namespace f4m_140e95d40 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec27e0();
void FUN_140ee55f0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e95d40()
{
    Scratch scratch;
    FUN_140ee55f0(FUN_140ec27e0(), &scratch);
}
}   // namespace f4m_140e95d40

// @f4 0x140e95d70
namespace f4m_140e95d70 {
struct Object;
struct Owner;
Owner* FUN_140ec2880(Object* object);
void FUN_140eee560(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95d70(Object* object)
{
    FUN_140eee560(FUN_140ec2880(object), object);
}
}   // namespace f4m_140e95d70

// @f4 0x140e95da0
namespace f4m_140e95da0 {
struct Object;
struct Owner;
Owner* FUN_140ec2880(Object* object);
void FUN_140ef6620(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95da0(Object* object)
{
    FUN_140ef6620(FUN_140ec2880(object), object);
}
}   // namespace f4m_140e95da0

// @f4 0x140e95dd0
namespace f4m_140e95dd0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140ec2880();
void FUN_140ee5bf0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e95dd0()
{
    Scratch scratch;
    FUN_140ee5bf0(FUN_140ec2880(), &scratch);
}
}   // namespace f4m_140e95dd0

// @f4 0x140e95e00
namespace f4m_140e95e00 {
struct Object;
struct Owner;
Owner* FUN_140ec2920(Object* object);
void FUN_140eee710(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95e00(Object* object)
{
    FUN_140eee710(FUN_140ec2920(object), object);
}
}   // namespace f4m_140e95e00

// @f4 0x140e95e30
namespace f4m_140e95e30 {
struct Object;
struct Owner;
Owner* FUN_140ec2920(Object* object);
void FUN_140ef67c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95e30(Object* object)
{
    FUN_140ef67c0(FUN_140ec2920(object), object);
}
}   // namespace f4m_140e95e30

// @f4 0x140e95e60
namespace f4m_140e95e60 {
void* FUN_140ec2920();
void FUN_140ee5ef0(void* apThis, int* apValue);

void FUN_140e95e60(int aiValue)
{
	int iValue = aiValue;
	FUN_140ee5ef0(FUN_140ec2920(), &iValue);
}
}   // namespace f4m_140e95e60

// @f4 0x140e95e90
namespace f4m_140e95e90 {
struct Object;
struct Owner;
Owner* FUN_140ec29c0(Object* object);
void FUN_140eee8c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95e90(Object* object)
{
    FUN_140eee8c0(FUN_140ec29c0(object), object);
}
}   // namespace f4m_140e95e90

// @f4 0x140e95ec0
namespace f4m_140e95ec0 {
struct Object;
struct Owner;
Owner* FUN_140ec29c0(Object* object);
void FUN_140ef6960(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95ec0(Object* object)
{
    FUN_140ef6960(FUN_140ec29c0(object), object);
}
}   // namespace f4m_140e95ec0

// @f4 0x140e95ef0
namespace f4m_140e95ef0 {
void* FUN_140ec29c0();
void FUN_140ee61f0(void* apThis, void** apValue);

void FUN_140e95ef0(void* apValue)
{
	void* pValue = apValue;
	FUN_140ee61f0(FUN_140ec29c0(), &pValue);
}
}   // namespace f4m_140e95ef0

// @f4 0x140e95f20
namespace f4m_140e95f20 {
struct Object;
struct Owner;
Owner* FUN_140ec2a60(Object* object);
void FUN_140eeea70(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95f20(Object* object)
{
    FUN_140eeea70(FUN_140ec2a60(object), object);
}
}   // namespace f4m_140e95f20

// @f4 0x140e95f50
namespace f4m_140e95f50 {
struct Object;
struct Owner;
Owner* FUN_140ec2a60(Object* object);
void FUN_140ef6b00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95f50(Object* object)
{
    FUN_140ef6b00(FUN_140ec2a60(object), object);
}
}   // namespace f4m_140e95f50

// @f4 0x140e95f80
namespace f4m_140e95f80 {
void* FUN_140ec2a60();
void FUN_140ee64f0(void* apThis, int* apValue);

void FUN_140e95f80(int aiValue)
{
	int iValue = aiValue;
	FUN_140ee64f0(FUN_140ec2a60(), &iValue);
}
}   // namespace f4m_140e95f80

// @f4 0x140e95fb0
namespace f4m_140e95fb0 {
struct Object;
struct Owner;
Owner* FUN_140ec2b00(Object* object);
void FUN_140eeedd0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95fb0(Object* object)
{
    FUN_140eeedd0(FUN_140ec2b00(object), object);
}
}   // namespace f4m_140e95fb0

// @f4 0x140e95fe0
namespace f4m_140e95fe0 {
struct Object;
struct Owner;
Owner* FUN_140ec2b00(Object* object);
void FUN_140ef6e40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e95fe0(Object* object)
{
    FUN_140ef6e40(FUN_140ec2b00(object), object);
}
}   // namespace f4m_140e95fe0
