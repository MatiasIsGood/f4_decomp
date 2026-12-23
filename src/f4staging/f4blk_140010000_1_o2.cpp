// src/f4staging/f4blk_140010000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x140011040
namespace f4m_140011040 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140010cf0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140011040(void* object, uint32_t flags)
{
    FUN_140010cf0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140011040

// @f4 0x1400110a0
namespace f4m_1400110a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400110a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400110a0

// @f4 0x1400110f0
namespace f4m_1400110f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400110f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400110f0

// @f4 0x140011140
namespace f4m_140011140 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureHeadtrack_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140011140

// @f4 0x140011190
namespace f4m_140011190 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140011190(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_140011190

// @f4 0x1400111f0
namespace f4m_1400111f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1400111f0(void* object, uint32_t flags)
{
    FUN_141b6d030(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400111f0

// @f4 0x140011250
namespace f4m_140011250 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<IProcedure> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IProcedure>* IBSTCreator_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140011250

// @f4 0x1400112a0
namespace f4m_1400112a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140010cf0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1400112a0(void* object, uint32_t flags)
{
    FUN_140010cf0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400112a0

// @f4 0x140011300
namespace f4m_140011300 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureHeadtrack, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureHeadtrack
{
public:
	virtual ~BGSProcedureHeadtrack() { FUN_140010cf0(this); }

	void* FUN_140011300(unsigned int flags);
};

void* BGSProcedureHeadtrack::FUN_140011300(unsigned int flags)
{
	this->BGSProcedureHeadtrack::~BGSProcedureHeadtrack();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140011300

// @f4 0x140011360
namespace f4m_140011360 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140011360(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140011360

// @f4 0x1400113b0
namespace f4m_1400113b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400113b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400113b0

// @f4 0x140011400
namespace f4m_140011400 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140011400(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140011400

// @f4 0x140011450
namespace f4m_140011450 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140011450(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140011450

// @f4 0x1400114a0
namespace f4m_1400114a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400114a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400114a0

// @f4 0x140011500
namespace f4m_140011500 {
class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
    public:
        virtual ~IAllocatorFunctor() throw() {}
    };
    uint32_t AddUninitialized(IAllocatorFunctor&, uint32_t, uint32_t) throw();
    uint32_t size;
};

class BSScrapArrayAllocator {};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

struct Item {
    void* p0;
    void* p1;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad;
    void* p20;
};

struct Outer {
    void* f0;
    Item* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

void FUN_1402f7bf0(Item*, Item*) throw();

uint32_t FUN_140011500(Outer* self, Item* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 0x28);
    functor.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xffffffff) {
        Item* dst = self->data + idx;
        if (dst) {
            FUN_1402f7bf0(dst, src);
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            void* p = src->p20;
            dst->p20 = p;
            p = src->p20;
            if (p)
                _InterlockedIncrement((long*)((char*)p + 8));
            dst->p20 = p;
        }
    }
    return idx;
}
}   // namespace f4m_140011500

// @f4 0x1400115b0
namespace f4m_1400115b0 {
class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
    public:
        virtual ~IAllocatorFunctor() throw() {}
    };
    uint32_t AddUninitialized(IAllocatorFunctor&, uint32_t, uint32_t) throw();
    uint32_t size;
};

class BSScrapArrayAllocator {};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

struct Item {
    void* p0;
    void* p1;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad;
    void* p20;
};

struct Outer {
    void* f0;
    Item* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

void FUN_1402f7bf0(Item*, Item*) throw();

uint32_t FUN_1400115b0(Outer* self, Item* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 0x28);
    functor.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xffffffff) {
        Item* dst = self->data + idx;
        if (dst) {
            FUN_1402f7bf0(dst, src);
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            void* p = src->p20;
            dst->p20 = p;
            p = src->p20;
            if (p)
                _InterlockedIncrement((long*)((char*)p + 8));
            dst->p20 = p;
        }
    }
    return idx;
}
}   // namespace f4m_1400115b0

// @f4 0x140011660
namespace f4m_140011660 {
struct EquippedItem;  // EquippedItem
class ScrapHeap;

// BSTArray<EquippedItem, BSScrapArrayAllocator>
struct EquippedItemArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedItemArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedItem) */);
}
}   // namespace f4m_140011660

// @f4 0x1400116a0
namespace f4m_1400116a0 {
struct EquippedWeapon;  // EquippedWeapon
class ScrapHeap;

// BSTArray<EquippedWeapon, BSScrapArrayAllocator>
struct EquippedWeaponArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedWeaponArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedWeapon) */);
}
}   // namespace f4m_1400116a0

// @f4 0x1400116e0
namespace f4m_1400116e0 {
class PinnedArrayAllocator;
void FUN_141b112d0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1400116e0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1400116e0()
{
    FUN_141b112d0(allocator);
}
}   // namespace f4m_1400116e0

// @f4 0x1400116f0
namespace f4m_1400116f0 {
// Hands the object pointer straight back.
void* FUN_1400116f0(void* object)
{
    return object;
}
}   // namespace f4m_1400116f0

// @f4 0x140011700
namespace f4m_140011700 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x140011700
unsigned int BSGetCurrentThreadID()
{
    return GetCurrentThreadId();
}
}   // namespace f4m_140011700

// @f4 0x140011710
namespace f4m_140011710 {
extern void (*DAT_142c18048)(void);

void FUN_140011710(void)
{
    DAT_142c18048();
    return;
}
}   // namespace f4m_140011710

// @f4 0x140011720
namespace f4m_140011720 {
// BGSProcedureBase vtable slot 33 (RTTI): always answers true.
bool FUN_140011720()
{
    return true;
}
}   // namespace f4m_140011720

// @f4 0x140011730
namespace f4m_140011730 {
// src: RTTI (BGSProcedureBase, virtual slot 15)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool FUN_140011730();
};

// Base procedures answer false; procedure types that support this override it.
bool BGSProcedureBase::FUN_140011730()
{
    return false;
}
}   // namespace f4m_140011730

// @f4 0x140011740
namespace f4m_140011740 {
// Does nothing (an empty override or callback).
void FUN_140011740()
{
}
}   // namespace f4m_140011740

// @f4 0x140011750
namespace f4m_140011750 {
struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureBase_ParameterArray_ParameterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140011750

// @f4 0x140011780
namespace f4m_140011780 {
// Always true (a trivial override).
bool FUN_140011780()
{
    return true;
}
}   // namespace f4m_140011780

// @f4 0x140011790
namespace f4m_140011790 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

void FUN_140011790(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    void* stored = *source;
    object->unknown010 = value;
    object->unknown008 = stored;
}
}   // namespace f4m_140011790

// @f4 0x1400117e0
namespace f4m_1400117e0 {
// Does nothing (an empty override or callback).
void FUN_1400117e0()
{
}
}   // namespace f4m_1400117e0

// @f4 0x1400117f0
namespace f4m_1400117f0 {
class BSFixedString;
class FactoryManager_1400117f0;

class FactoryCreator_1400117f0
{
public:
    virtual ~FactoryCreator_1400117f0();
    virtual void* Create();
};

FactoryManager_1400117f0* FUN_140012080();
FactoryCreator_1400117f0* FUN_140011bc0(FactoryManager_1400117f0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1400117f0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1400117f0* creator = FUN_140011bc0(FUN_140012080(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1400117f0

// @f4 0x140011830
namespace f4m_140011830 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void FUN_141b10fd0(HeapArrayStorage* storage) throw();
void FUN_141b10d00(uint32_t* count) throw();

struct ConditionArray
{
    HeapArrayStorage storage;
    uint32_t count;
    uint32_t flags;
    bool active;

    __forceinline ConditionArray() throw()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&count);
        active = false;
    }
};

struct ProcedureVTable;
extern ProcedureVTable DAT_142c49878;
extern ProcedureVTable DAT_142c49ac8;

struct BGSProcedureBase
{
    ProcedureVTable* vtable;
    ConditionArray conditions;

    __forceinline BGSProcedureBase() throw() : vtable(&DAT_142c49878) {}
};

struct BGSProcedureHeadtrack : BGSProcedureBase
{
    struct Target
    {
        uint32_t id;
        void* object;

        __forceinline Target() : id(0), object(0) {}
    };

    Target target;

    __forceinline BGSProcedureHeadtrack() throw() { vtable = &DAT_142c49ac8; }
};

BGSProcedureHeadtrack* FUN_140011830(void*)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSProcedureHeadtrack), 0, false);
    return storage ? new (storage) BGSProcedureHeadtrack : 0;
}
}   // namespace f4m_140011830

// @f4 0x1400118d0
namespace f4m_1400118d0 {
class PinnedArrayAllocator;
void FUN_141b114b0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1400118d0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1400118d0()
{
    FUN_141b114b0(allocator);
}
}   // namespace f4m_1400118d0

// @f4 0x1400118e0
namespace f4m_1400118e0 {
// Empty function: does nothing and returns.
void FUN_1400118e0()
{
}
}   // namespace f4m_1400118e0

// @f4 0x1400118f0
namespace f4m_1400118f0 {
struct RefObj {
    void** vtbl;
    long ref;
};

long FUN_1400118f0(RefObj* self)
{
    long old = _InterlockedExchangeAdd(&self->ref, -1);
    long r = old - 1;
    if (r == 0) {
        typedef void (*Fn)(RefObj*);
        ((Fn)self->vtbl[1])(self);
    }
    return r;
}
}   // namespace f4m_1400118f0

// @f4 0x140011910
namespace f4m_140011910 {
class BGSProcedureHeadtrack;

class IProcedure {
public:
    virtual ~IProcedure();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHeadtrack* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::Destroy(IProcedure* object)
{
    delete object;
}
}   // namespace f4m_140011910

// @f4 0x140011930
namespace f4m_140011930 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_140011930(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_141b6d030(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140011930

// @f4 0x1400119a0
namespace f4m_1400119a0 {
class BGSProcedureBase {
public:
    virtual bool FUN_1400119a0() const;
};

bool BGSProcedureBase::FUN_1400119a0() const
{
    return true;
}
}   // namespace f4m_1400119a0

// @f4 0x140011a20
namespace f4m_140011a20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140011a90(void*);

void FUN_140011a20(Object* apArg1)
{
    FUN_140011a90(&apArg1->m8);
}
}   // namespace f4m_140011a20

// @f4 0x140011a30
namespace f4m_140011a30 {
struct HashEntry {
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_0;
    uint32_t bucketCount;
    uint64_t field_8;
    HashEntry* end;
};

// Walks the bucket chain selected by the hash and returns the entry whose key matches.
HashEntry* FUN_140011a30(HashTable* table, HashEntry* buckets, uint32_t hash, uint64_t* key)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            HashEntry* node = entry;
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140011a30

// @f4 0x140011a90
namespace f4m_140011a90 {
struct EntryValue;
struct Bucket
{
    uint64_t key;
    EntryValue* value;
    Bucket* next;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct InlineHashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    Bucket inlineBuckets[256];
    Bucket* buckets;

    bool FUN_140011a90(const uint64_t& key, EntryValue*& output) const;
};

bool InlineHashTable::FUN_140011a90(const uint64_t& key, EntryValue*& output) const
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    Bucket* storage = buckets;
    Bucket* result = 0;
    if (storage)
    {
        const size_t index = static_cast<size_t>(capacity - 1) & hash;
        Bucket* entry = storage + index;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != endOfChain);
        }
    }
    const bool found = result != 0;
    if (found)
        output = result->value;
    return found;
}
}   // namespace f4m_140011a90

// @f4 0x140011b30
namespace f4m_140011b30 {
// src: RTTI (BGSProcedureBase, virtual slot 21)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool FUN_140011b30();
};

// Base procedures answer true; procedure types that differ override it.
bool BGSProcedureBase::FUN_140011b30()
{
    return true;
}
}   // namespace f4m_140011b30

// @f4 0x140011b40
namespace f4m_140011b40 {
// Always false (a trivial override).
bool FUN_140011b40()
{
    return false;
}
}   // namespace f4m_140011b40

// @f4 0x140011b50
namespace f4m_140011b50 {
// BGSProcedureBase vtable slot 23 (RTTI): always answers false.
bool FUN_140011b50()
{
    return false;
}
}   // namespace f4m_140011b50

// @f4 0x140011b60
namespace f4m_140011b60 {
// Object with a pointer member at offset 0x300.
struct Owner140011b60 {
    uint8_t unk000[0x300];
    void* unk300;

    void* FUN_140011b60();
};

// Returns the pointer stored at offset 0x300.
void* Owner140011b60::FUN_140011b60()
{
    return unk300;
}
}   // namespace f4m_140011b60

// @f4 0x140011b70
namespace f4m_140011b70 {
// Shared type-check object for bool package data.
extern uint8_t DAT_145a02fb8[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataBool,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckBool {
    virtual void* FUN_140011b70();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckBool::FUN_140011b70()
{
    return DAT_145a02fb8;
}
}   // namespace f4m_140011b70

// @f4 0x140011b80
namespace f4m_140011b80 {
// Shared type-check object for float package data.
extern uint8_t DAT_145a02fb0[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataFloat,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckFloat {
    virtual void* FUN_140011b80();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckFloat::FUN_140011b80()
{
    return DAT_145a02fb0;
}
}   // namespace f4m_140011b80

// @f4 0x140011b90
namespace f4m_140011b90 {
// Shared type-check object for AI target reference package data.
extern uint8_t DAT_145a03020[];

// src: RTTI (BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>, virtual function slot 2)
struct BGSPackageDataTypeCheckTargetRef {
    virtual void* FUN_140011b90();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetRef::FUN_140011b90()
{
    return DAT_145a03020;
}
}   // namespace f4m_140011b90

// @f4 0x140011ba0
namespace f4m_140011ba0 {
// IProcedureTreeExecState vtable slot 3 (RTTI): returns no object.
void* FUN_140011ba0()
{
    return 0;
}
}   // namespace f4m_140011ba0

// @f4 0x140011bb0
namespace f4m_140011bb0 {
// src: RTTI (BGSProcedureBase, virtual slot 14)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    uint32_t FUN_140011bb0();
};

// Base procedures report zero here; procedure types with a value override it.
uint32_t BGSProcedureBase::FUN_140011bb0()
{
    return 0;
}
}   // namespace f4m_140011bb0

// @f4 0x140011bc0
namespace f4m_140011bc0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140011bc0 { uint64_t key; void* value; Entry_140011bc0* next; };

struct Table_140011bc0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140011bc0* sentinel;
    uint8_t pad18[0x1800];
    Entry_140011bc0* entries;

    __forceinline Entry_140011bc0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140011bc0* result = 0;
        if (entries) {
            Entry_140011bc0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140011bc0 {
    uint8_t pad0[0x8];
    Table_140011bc0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140011bc0(Owner_140011bc0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140011bc0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140011bc0

// @f4 0x140011c50
namespace f4m_140011c50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_140011c50(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140011c50

// @f4 0x140011c60
namespace f4m_140011c60 {
// Returns an invalid reference handle: this procedure has no target.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
extern uint32_t DAT_1438cce04;           // the invalid handle value

// A reference handle (after CommonLibF4 BSPointerHandle.h); a default handle is the invalid one.
class ObjectRefHandle
{
public:
    ObjectRefHandle() : _handle(DAT_1438cce04) {}
    ObjectRefHandle(const ObjectRefHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// src: RTTI (BGSProcedureBase)
class BGSProcedureBase
{
public:
    ObjectRefHandle FUN_140011c60() const;
};

ObjectRefHandle BGSProcedureBase::FUN_140011c60() const
{
    return ObjectRefHandle();
}
}   // namespace f4m_140011c60

// @f4 0x140011c70
namespace f4m_140011c70 {
// IProcedureTreeExecState vtable slot 4 (RTTI): returns no object.
void* FUN_140011c70()
{
    return 0;
}
}   // namespace f4m_140011c70

// @f4 0x140011c80
namespace f4m_140011c80 {
// src: RTTI (BGSProcedureBase, virtual slot 32)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool FUN_140011c80();
};

// Base procedures answer false; procedure types that support this override it.
bool BGSProcedureBase::FUN_140011c80()
{
    return false;
}
}   // namespace f4m_140011c80

// @f4 0x140011c90
namespace f4m_140011c90 {
// Always true (a trivial override).
bool FUN_140011c90()
{
    return true;
}
}   // namespace f4m_140011c90

// @f4 0x140011ca0
namespace f4m_140011ca0 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140011ca0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140011ca0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140011ca0

// @f4 0x140011d00
namespace f4m_140011d00 {
struct Record24 {
    uint8_t first;
    char pad[23];
};

extern Record24 DAT_1436cb5e0[];

uint8_t FUN_140011d00(uint32_t unused, uint32_t index) {
    return DAT_1436cb5e0[index].first;
}
}   // namespace f4m_140011d00

// @f4 0x140011d20
namespace f4m_140011d20 {
// Always false (a trivial override).
bool FUN_140011d20()
{
    return false;
}
}   // namespace f4m_140011d20

// @f4 0x140011d30
namespace f4m_140011d30 {
struct FUN_140011d30_Object {
    uint8_t base[0x28];
    uint32_t flags;
};

// Returns the lowest flag bit of the object.
uint32_t FUN_140011d30(FUN_140011d30_Object* object)
{
    return object->flags & 1;
}
}   // namespace f4m_140011d30

// @f4 0x140011d40
namespace f4m_140011d40 {
// Shared type-check object for bool package data.
extern uint8_t DAT_145a02fb8[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataBool,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckBool {
    virtual void* FUN_140011d40();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckBool::FUN_140011d40()
{
    return DAT_145a02fb8;
}
}   // namespace f4m_140011d40

// @f4 0x140011d50
namespace f4m_140011d50 {
// Shared type-check object for float package data.
extern uint8_t DAT_145a02fb0[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataFloat,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckFloat {
    virtual void* FUN_140011d50();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckFloat::FUN_140011d50()
{
    return DAT_145a02fb0;
}
}   // namespace f4m_140011d50

// @f4 0x140011d60
namespace f4m_140011d60 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern unsigned char DAT_1458cd188[];
extern uint32_t DAT_1458cd190;
extern unsigned char DAT_142b51a20[];

void FUN_141b41d40(unsigned char* object, const char* name);
int FUN_142936bcc(void* destructor);

unsigned char* FUN_140011d60()
{
    uint32_t state = DAT_1458cd190;
    if ((state & 1) == 0)
    {
        DAT_1458cd190 = state | 1;
        FUN_141b41d40(DAT_1458cd188, "Target");
        FUN_142936bcc(DAT_142b51a20);
    }
    return DAT_1458cd188;
}
}   // namespace f4m_140011d60

// @f4 0x140011dc0
namespace f4m_140011dc0 {
class BGSProcedureBase;

bool FUN_140011dc0(const BGSProcedureBase*)
{
    return false;
}
}   // namespace f4m_140011dc0

// @f4 0x140011dd0
namespace f4m_140011dd0 {
struct Header {
    char pad[4];
    uint32_t count;
};

struct Entry {
    char data[24];
};

Entry* FUN_140011dd0(Header* header, Entry* base, uint32_t mask) {
    uint32_t index = (header->count - 1) & mask;
    return &base[index];
}
}   // namespace f4m_140011dd0

// @f4 0x140011df0
namespace f4m_140011df0 {
struct Header {
    char pad[4];
    uint32_t count;
};

struct Entry {
    char data[24];
};

Entry* FUN_140011df0(Header* header, Entry* base, uint32_t mask) {
    uint32_t index = (header->count - 1) & mask;
    return &base[index];
}
}   // namespace f4m_140011df0

// @f4 0x140011e10
namespace f4m_140011e10 {
// Hash table with a power-of-two bucket count.
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;

    uint32_t FUN_140011e10(uint32_t hash);
};

// Maps a hash value to its bucket index (capacity is a power of two).
uint32_t HashTable::FUN_140011e10(uint32_t hash)
{
    return (capacity - 1) & hash;
}
}   // namespace f4m_140011e10

// @f4 0x140011e20
namespace f4m_140011e20 {
// Does nothing (an empty override or callback).
void FUN_140011e20()
{
}
}   // namespace f4m_140011e20

// @f4 0x140011e30
namespace f4m_140011e30 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void FUN_140011e30(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_140011e30

// @f4 0x140011e40
namespace f4m_140011e40 {
// src: RTTI (BGSProcedureBase, virtual slot 9)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    void FUN_140011e40();
};

// Empty override: base procedures have nothing to do here.
void BGSProcedureBase::FUN_140011e40()
{
}
}   // namespace f4m_140011e40

// @f4 0x140011e50
namespace f4m_140011e50 {
// Does nothing (an empty override or callback).
void FUN_140011e50()
{
}
}   // namespace f4m_140011e50

// @f4 0x140011e60
namespace f4m_140011e60 {
// Does nothing (an empty override or callback).
void FUN_140011e60()
{
}
}   // namespace f4m_140011e60

// @f4 0x140011e70
namespace f4m_140011e70 {
struct Link
{
    void* ptr;
    uint64_t pad[2];
};

class C
{
public:
    void FUN_140011e70(void* items);
    uint32_t flags;
    uint32_t count;
};

void C::FUN_140011e70(void* items)
{
    if (!items)
        return;
    int n = count;
    if (!n)
        return;
    Link* p = (Link*)((uint8_t*)items + 16);
    while (n--)
    {
        p->ptr = nullptr;
        ++p;
    }
}
}   // namespace f4m_140011e70

// @f4 0x140011e90
namespace f4m_140011e90 {
// Always false (a trivial override).
bool FUN_140011e90()
{
    return false;
}
}   // namespace f4m_140011e90

// @f4 0x140011ea0
namespace f4m_140011ea0 {
// Does nothing (an empty override or callback).
void FUN_140011ea0()
{
}
}   // namespace f4m_140011ea0

// @f4 0x140011eb0
namespace f4m_140011eb0 {
// Does nothing (an empty override or callback).
void FUN_140011eb0()
{
}
}   // namespace f4m_140011eb0

// @f4 0x140011ec0
namespace f4m_140011ec0 {
// Does nothing (an empty override or callback).
void FUN_140011ec0()
{
}
}   // namespace f4m_140011ec0

// @f4 0x140011ed0
namespace f4m_140011ed0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_140011ed0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_140011ed0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_140011ed0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_140011ed0* head;         // +0x08
    LinkNode_140011ed0** tail;        // +0x10 slot the next node is linked into
};

void FUN_140011ed0(LinkQueue_140011ed0* queue, LinkNode_140011ed0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_140011ed0

// @f4 0x140011fe0
namespace f4m_140011fe0 {
// Reads the primary link of the block.
void* FUN_140011fe0(void** block)
{
    return *block;
}
}   // namespace f4m_140011fe0

// @f4 0x140011ff0
namespace f4m_140011ff0 {
// FUN_140011ff0: float getter at offset 0x10.
// src: reasoned â€” movss getter shape.
struct Self140011ff0 {
    void* f00; void* f08;
    float value;
};
float FUN_140011ff0(Self140011ff0* self) { return self->value; }
}   // namespace f4m_140011ff0
