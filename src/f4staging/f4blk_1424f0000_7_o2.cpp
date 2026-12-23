// src/f4staging/f4blk_1424f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1424f7330
namespace f4m_1424f7330 {
extern void* DAT_14302f6d8[];
extern void* DAT_14302f750[];
void FUN_1424e6cc0(void* apThis);

void** FUN_1424f7330(void** apThis)
{
	FUN_1424e6cc0(apThis);
	apThis[0] = DAT_14302f6d8;
	apThis[3] = DAT_14302f750;
	return apThis;
}
}   // namespace f4m_1424f7330

// @f4 0x1424f7370
namespace f4m_1424f7370 {
// IMovementTweenerAgent subobject of MovementTweenerAgent: only its vtable is touched here
struct MovementTweenerAgent_IMovementTweenerAgent {
    const void* const* vtable;
};

// MovementTweenerAgent: a MovementAgent (vtable at +0) implementing IMovementTweenerAgent (vtable at +0x18).  src: RTTI
struct MovementTweenerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementTweenerAgent_IMovementTweenerAgent iface;
};

// vtables of MovementTweenerAgent and of its IMovementTweenerAgent subobject (src: RTTI)
extern const void* const DAT_14302f6d8[];
extern const void* const DAT_14302f750[];
// IMovementTweenerAgent subobject destructor
void FUN_1424ef0f0(MovementTweenerAgent_IMovementTweenerAgent* iface);
// MovementAgent base destructor
void FUN_1424e6d00(MovementTweenerAgent* agent);

// src: RTTI: destructor of MovementTweenerAgent
void DestroyMovementTweenerAgent(MovementTweenerAgent* agent)
{
    agent->vtable = DAT_14302f6d8;
    agent->iface.vtable = DAT_14302f750;
    FUN_1424ef0f0(&agent->iface);
    FUN_1424e6d00(agent);
}
}   // namespace f4m_1424f7370

// @f4 0x1424f73b0
namespace f4m_1424f73b0 {
extern "C" {
    extern const void* DAT_146594748;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* FUN_1424f73b0(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == DAT_146594748)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace f4m_1424f73b0

// @f4 0x1424f73d0
namespace f4m_1424f73d0 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void FUN_1424f73d0(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_1424f73d0

// @f4 0x1424f73e0
namespace f4m_1424f73e0 {
// Fills `count` pointer slots starting at slot `start` of the array's storage with the value given (placement copies).
void FUN_1424f73e0(void*** storage, uint32_t start, uint32_t count, void* const* value)
{
    void** slot = *storage + start;
    if (count) {
        size_t left = count;
        do {
            if (slot) {
                *slot = *value;
            }
            ++slot;
        } while (--left);
    }
}
}   // namespace f4m_1424f73e0

// @f4 0x1424f7410
namespace f4m_1424f7410 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1424f7410(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424f7410

// @f4 0x1424f7460
namespace f4m_1424f7460 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(IMovementTweenerAgentPtrArray& array, IMovementTweenerAgent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<IMovementTweenerAgent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424f7460

// @f4 0x1424f74b0
namespace f4m_1424f74b0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementTweenerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace f4m_1424f74b0

// @f4 0x1424f7500
namespace f4m_1424f7500 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementTweenerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
}
}   // namespace f4m_1424f7500

// @f4 0x1424f7550
namespace f4m_1424f7550 {
// Vtables stored into the object during construction.
extern void* DAT_14302f7e0;
extern void* DAT_14302f820;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140f2f950(CreatorObject* object);
void FUN_1424e9820(void* subobject, void* manager, CreatorObject** owner);
void FUN_14253a3d0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_1424f7550(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_14302f7e0;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140f2f950(object);
    FUN_1424e9820(&base->field_08, manager, &self);
    object->vtable = &DAT_14302f820;
    FUN_14253a3d0(flag, manager);
    return object;
}
}   // namespace f4m_1424f7550

// @f4 0x1424f75c0
namespace f4m_1424f75c0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1424f75c0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1424f75c0

// @f4 0x1424f7760
namespace f4m_1424f7760 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424f7760();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementTweenerAgentPtrArray::FUN_1424f7760()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424f7760

// @f4 0x1424f7860
namespace f4m_1424f7860 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424f7860(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_1424f7860(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f7860

// @f4 0x1424f78b0
namespace f4m_1424f78b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424f78b0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_1424f78b0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f78b0

// @f4 0x1424f7900
namespace f4m_1424f7900 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424f7900(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_1424f7900(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f7900

// @f4 0x1424f7950
namespace f4m_1424f7950 {
class MovementArbiter;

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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementTweenerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424f7950

// @f4 0x1424f79a0
namespace f4m_1424f79a0 {
struct IMovementTweenerAgent;
struct MovementTweenerAgentOutputData;

// src: RTTI (??_7?$IMovementAgentDataTracker@UIMovementTweenerAgent@@UMovementTweenerAgentOutputData@@@@6B@)
template <class A, class B>
struct IMovementAgentDataTracker {
    virtual void tick();
};

extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980;
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

typedef IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> Tracker;

// src: RTTI, virtual function slot 0
Tracker* FUN_1424f79a0(Tracker* self, bool flag) {
    Tracker tmp;
    *(void**)self = *(void**)&tmp;
    if (flag & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1424f79a0

// @f4 0x1424f79f0
namespace f4m_1424f79f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302f840[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424f79f0(void** self, uint32_t flags) {
    *self = DAT_14302f840;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424f79f0

// @f4 0x1424f7a40
namespace f4m_1424f7a40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementQueryTweener, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryTweener
{
public:
	virtual ~IMovementQueryTweener() { FUN_1424ef0d0(this); }

	void* FUN_1424f7a40(unsigned int flags);
};

void* IMovementQueryTweener::FUN_1424f7a40(unsigned int flags)
{
	this->IMovementQueryTweener::~IMovementQueryTweener();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f7a40

// @f4 0x1424f7aa0
namespace f4m_1424f7aa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementSetTweener, vtable slot 0 is its scalar deleting destructor)
class IMovementSetTweener
{
public:
	virtual ~IMovementSetTweener() { FUN_1424ef0d0(this); }

	void* FUN_1424f7aa0(unsigned int flags);
};

void* IMovementSetTweener::FUN_1424f7aa0(unsigned int flags)
{
	this->IMovementSetTweener::~IMovementSetTweener();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f7aa0

// @f4 0x1424f7b00
namespace f4m_1424f7b00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// MovementTweenerAgent (src: RTTI)
struct MovementTweenerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementTweenerAgent;
};

// src: RTTI vtable ??_7MovementTweenerAgent@@6B@
extern const void* const DAT_14302f6d8[];
// src: RTTI vtable ??_7MovementTweenerAgent@@6BIMovementTweenerAgent@@@
extern const void* const DAT_14302f750[];
void FUN_1424ef0f0(void* object);
void FUN_1424e6d00(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementTweenerAgent vtable)
MovementTweenerAgent* MovementTweenerAgent_ScalarDeletingDestructor(MovementTweenerAgent* object, uint32_t flags)
{
    object->vtable = DAT_14302f6d8;
    object->vtableIMovementTweenerAgent = DAT_14302f750;
    FUN_1424ef0f0(&object->vtableIMovementTweenerAgent);
    FUN_1424e6d00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1424f7b00

// @f4 0x1424f7b80
namespace f4m_1424f7b80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424f6580(void*, int);

void* FUN_1424f7b80(void* apArg1, int apArg2)
{
    FUN_1424f6580(apArg1, apArg2);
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
}   // namespace f4m_1424f7b80

// @f4 0x1424f7be0
namespace f4m_1424f7be0 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(IMovementTweenerAgent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t IMovementTweenerAgentPtrArray::Add(IMovementTweenerAgent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(IMovementTweenerAgent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<IMovementTweenerAgent**>(data)[index]) IMovementTweenerAgent*(item);
    }
    return index;
}
}   // namespace f4m_1424f7be0

// @f4 0x1424f7c40
namespace f4m_1424f7c40 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementTweenerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementTweenerAgent*));
}
}   // namespace f4m_1424f7c40

// @f4 0x1424f7c80
namespace f4m_1424f7c80 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementTweenerAgentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424f7c80

// @f4 0x1424f7cb0
namespace f4m_1424f7cb0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementTweenerArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* FUN_1424f6470(void* memory);  // MovementTweenerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x110, 0, false);
    if (memory) {
        return FUN_1424f6470(memory);
    }
    return 0;
}
}   // namespace f4m_1424f7cb0

// @f4 0x1424f7d00
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace f4m_1424f7d00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
class MovementArbiter {
public:
    virtual ~MovementArbiter();
};
#endif

void FUN_1424f7d00(void*, MovementArbiter* product)
{
    delete product;
}
}   // namespace f4m_1424f7d00
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x1424f7d20
namespace f4m_1424f7d20 {
// Does nothing (an empty override or callback).
void FUN_1424f7d20()
{
}
}   // namespace f4m_1424f7d20

// @f4 0x1424f7d30
namespace f4m_1424f7d30 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IMovementTweenerAgentPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(IMovementTweenerAgent*));
}
}   // namespace f4m_1424f7d30

// @f4 0x1424f7da0
namespace f4m_1424f7da0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_146594764;
extern uint32_t DAT_146594770;
extern StaticObject DAT_146594768;
extern char DAT_14302f858;
extern void DAT_142c02620();

void FUN_142936bcc(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* FUN_1424f7da0()
{
    int state = BeginInit(&DAT_146594764);
    if ((DAT_146594770 & 1) == 0) {
        DAT_146594770 |= 1;
        DAT_146594768.vtable = &DAT_14302f858;
        FUN_142936bcc(DAT_142c02620);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_146594764 = 2;
    }
    return &DAT_146594768;
}










}   // namespace f4m_1424f7da0

// @f4 0x1424f7e50
namespace f4m_1424f7e50 {
struct ArrayItem8 {
    uint8_t data[8];
};

class ArrayItem8Array1424f7e50 {
public:
    void RemoveRangeUnordered(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

// src: reasoned name (BSTArray range erase that fills the hole with elements from the end)
void ArrayItem8Array1424f7e50::RemoveRangeUnordered(uint32_t index, uint32_t count)
{
    uint32_t tail = base.size - index - count;
    uint32_t moved = tail < count ? tail : count;
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(ArrayItem8));
    base.size -= count;
}
}   // namespace f4m_1424f7e50

// @f4 0x1424f7eb0
namespace f4m_1424f7eb0 {
struct IMovementTweenerAgent;
struct MovementTweenerAgentOutputData;
template <class Agent, class Data>
class MovementAgentNullTracker;

void FUN_1424f7eb0(MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>*)
{
}
}   // namespace f4m_1424f7eb0

// @f4 0x1424f7ec0
namespace f4m_1424f7ec0 {
struct DispatchObject1424f7ec0 { const void* dispatch; };
extern const char DAT_14302f890[];
void FUN_1424ef0d0(DispatchObject1424f7ec0* self);

void FUN_1424f7ec0(DispatchObject1424f7ec0* self)
{
    self->dispatch = DAT_14302f890;
    FUN_1424ef0d0(self);
}
}   // namespace f4m_1424f7ec0

// @f4 0x1424f7ee0
namespace f4m_1424f7ee0 {
struct DispatchObject1424f7ee0 { const void* dispatch; };
extern const char DAT_14302f8a8[];
void FUN_1424ef0d0(DispatchObject1424f7ee0* self);

void FUN_1424f7ee0(DispatchObject1424f7ee0* self)
{
    self->dispatch = DAT_14302f8a8;
    FUN_1424ef0d0(self);
}
}   // namespace f4m_1424f7ee0

// @f4 0x1424f7f00
namespace f4m_1424f7f00 {
extern uint8_t DAT_14302f8c8[];
extern uint8_t DAT_14302f940[];
extern uint8_t DAT_14302f960[];
extern uint8_t DAT_14302f978[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void FUN_1424f7330(void);

uint64_t * FUN_1424f7f00(uint64_t *argument1)
{
  FUN_1424f7330();
  *argument1 = reinterpret_cast<uint64_t>(DAT_14302f8c8);
  argument1[3] = reinterpret_cast<uint64_t>(DAT_14302f940);
  argument1[4] = reinterpret_cast<uint64_t>(DAT_14302f960);
  argument1[5] = reinterpret_cast<uint64_t>(DAT_14302f978);
  argument1[6] = 0;
  *(float *)(argument1 + 7) = DAT_145c08da0;
  *(float *)((int64_t)argument1 + 0x3c) = DAT_145c08da4;
  *(float *)(argument1 + 8) = DAT_145c08da8;
  *(float *)((int64_t)argument1 + 0x44) = DAT_145c08da0;
  *(float *)(argument1 + 9) = DAT_145c08da4;
  *(float *)((int64_t)argument1 + 0x4c) = DAT_145c08da8;
  *(float *)(argument1 + 10) = DAT_145c08da0;
  *(float *)((int64_t)argument1 + 0x54) = DAT_145c08da4;
  *(float *)(argument1 + 0xb) = DAT_145c08da8;
  *(float *)((int64_t)argument1 + 0x5c) = DAT_145c08da0;
  *(float *)(argument1 + 0xc) = DAT_145c08da4;
  *(float *)((int64_t)argument1 + 100) = DAT_145c08da8;
  *(float *)(argument1 + 0xd) = DAT_145c08da0;
  *(float *)((int64_t)argument1 + 0x6c) = DAT_145c08da4;
  *(float *)(argument1 + 0xe) = DAT_145c08da8;
  *(float *)((int64_t)argument1 + 0x74) = DAT_145c08da0;
  *(float *)(argument1 + 0xf) = DAT_145c08da4;
  *(float *)((int64_t)argument1 + 0x7c) = DAT_145c08da8;
  argument1[0x10] = 0;
  argument1[0x11] = 0;
  *(uint32_t *)(argument1 + 0x12) = 0;
  argument1[0x13] = 0;
  return argument1;
}
}   // namespace f4m_1424f7f00
