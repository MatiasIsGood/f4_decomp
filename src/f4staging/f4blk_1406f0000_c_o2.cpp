// src/f4staging/f4blk_1406f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <cstdint>

// @f4 0x1406fc020
namespace f4m_1406fc020 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<int, BSScrapArrayAllocator>
class IntScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IntScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IntScrapBSTArray* IntScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(int32_t));
    return this;
}
}   // namespace f4m_1406fc020

// @f4 0x1406fc0f0
namespace f4m_1406fc0f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1406fc0f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1406fc0f0

// @f4 0x1406fc110
namespace f4m_1406fc110 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1406fc110(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1406fc110

// @f4 0x1406fc2c0
namespace f4m_1406fc2c0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSandbox)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureSandbox : public BGSProcedureBase
{
public:
    BGSProcedureSandbox();
};

BGSProcedureSandbox::BGSProcedureSandbox()
{
}
}   // namespace f4m_1406fc2c0

// @f4 0x1406fc370
namespace f4m_1406fc370 {
// FUN_1406fc370: copies a procedure parameter record from a_other, taking a new reference to the
// shared target. Returns this record.

class RefCountedTarget
{
public:
    virtual ~RefCountedTarget();

    volatile long refCount;
};

struct ProcedureParams
{
    ProcedureParams* FUN_1406fc370(const ProcedureParams& a_other);

    unsigned int type;
    RefCountedTarget* target;
    unsigned int value10;
    unsigned int value14;
    unsigned int value18;
    void* pointer20;
    void* pointer28;
    unsigned int value30;
    unsigned int value34;
    unsigned int value38;
    unsigned int pad3c;
    unsigned int value40;
    unsigned int value44;
    bool flag48;
};

ProcedureParams* ProcedureParams::FUN_1406fc370(const ProcedureParams& a_other)
{
    type = a_other.type;
    target = a_other.target;
    if (a_other.target) {
        _InterlockedIncrement(&a_other.target->refCount);
    }
    value10 = a_other.value10;
    value14 = a_other.value14;
    value18 = a_other.value18;
    pointer20 = a_other.pointer20;
    pointer28 = a_other.pointer28;
    value30 = a_other.value30;
    value34 = a_other.value34;
    value38 = a_other.value38;
    value40 = a_other.value40;
    value44 = a_other.value44;
    flag48 = a_other.flag48;
    return this;
}
}   // namespace f4m_1406fc370

// @f4 0x1406fc3e0
namespace f4m_1406fc3e0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_1406fc3e0(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_1406fc3e0

// @f4 0x1406fc3f0
namespace f4m_1406fc3f0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_1406fc3f0(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_1406fc3f0

// @f4 0x1406fc400
namespace f4m_1406fc400 {
void FUN_140010cf0();

void FUN_1406fc400(void)
{
    FUN_140010cf0();
    return;
}
}   // namespace f4m_1406fc400

// @f4 0x1406fc410
namespace f4m_1406fc410 {
// src: RTTI
class IProcedureTreeExecState
{
public:
    IProcedureTreeExecState() {}
    virtual ~IProcedureTreeExecState();

    void FUN_1406fc410();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IProcedureTreeExecState::FUN_1406fc410()
{
    this->IProcedureTreeExecState::IProcedureTreeExecState();
}
}   // namespace f4m_1406fc410

// @f4 0x1406fc420
namespace f4m_1406fc420 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1406fc420();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IntArrayScrap::FUN_1406fc420()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1406fc420

// @f4 0x1406fc450
namespace f4m_1406fc450 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1406fc450();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1406fc450()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1406fc450

// @f4 0x1406fc480
namespace f4m_1406fc480 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1406fc480();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintFloatArray::FUN_1406fc480()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1406fc480

// @f4 0x1406fc4c0
namespace f4m_1406fc4c0 {
struct SandBoxTarget;  // SandBoxTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1406fc4c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SandBoxTargetArray::FUN_1406fc4c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1406fc4c0

// @f4 0x1406fc500
namespace f4m_1406fc500 {
struct Object_1406fc500;
struct Object2_1406fc500;
struct Object3_1406fc500;
struct Object4_1406fc500;

struct Object_1406fc500
{
    Object2_1406fc500* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2_1406fc500
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3_1406fc500
{
    Object4_1406fc500* m0; // +0x0
};

struct Object4_1406fc500
{
    virtual void unk0(int);
    int m8; // +0x8
};


void FUN_141b10fc0(void*);
void FUN_141b111f0(Object_1406fc500*);
void FUN_141b11250(Object_1406fc500*);

void FUN_1406fc500(Object_1406fc500* apArg1)
{
    Object3_1406fc500* value7 = (Object3_1406fc500*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3_1406fc500* value6 = (Object3_1406fc500*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3_1406fc500* cur = (Object3_1406fc500*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4_1406fc500* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value5->unk0(1);
                    }
                }
                cur = (Object3_1406fc500*)((uint8_t*)cur + 0x50);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1406fc500

// @f4 0x1406fc580
namespace f4m_1406fc580 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1406fc580(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1406fc580

// @f4 0x1406fc5c0
namespace f4m_1406fc5c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1406fc5c0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1406fc5c0

// @f4 0x1406fc610
namespace f4m_1406fc610 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1406fc610(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1406fc610

// @f4 0x1406fc7b0
namespace f4m_1406fc7b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406fc7b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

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
}   // namespace f4m_1406fc7b0

// @f4 0x1406fc800
namespace f4m_1406fc800 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406fc800(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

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
}   // namespace f4m_1406fc800

// @f4 0x1406fc850
namespace f4m_1406fc850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406fc850(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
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
}   // namespace f4m_1406fc850

// @f4 0x1406fc8b0
namespace f4m_1406fc8b0 {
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
void* FUN_1406fc8b0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406fc8b0

// @f4 0x1406fc900
namespace f4m_1406fc900 {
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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureSandbox, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSandbox_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406fc900

// @f4 0x1406fc950
namespace f4m_1406fc950 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureSandbox, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSandbox
{
public:
	virtual ~BGSProcedureSandbox() { FUN_140010cf0(this); }

	void* FUN_1406fc950(unsigned int flags);
};

void* BGSProcedureSandbox::FUN_1406fc950(unsigned int flags)
{
	this->BGSProcedureSandbox::~BGSProcedureSandbox();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406fc950

// @f4 0x1406fc9b0
namespace f4m_1406fc9b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406f43e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406fc9b0(void* apArg1, int apArg2)
{
    FUN_1406f43e0(apArg1, apArg2);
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
}   // namespace f4m_1406fc9b0

// @f4 0x1406fca10
namespace f4m_1406fca10 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* block, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;
};

struct RefHolder
{
    RefHolder* FUN_1406fca10(uint32_t flags);

    void* unk00;
    NiRefObject* object;
};

// Releases the held reference and frees the holder when bit 0 of flags is set.
RefHolder* RefHolder::FUN_1406fca10(uint32_t flags)
{
    NiRefObject* current = object;
    if (current && _InterlockedDecrement(&current->refCount) == 0) {
        delete current;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406fca10

// @f4 0x1406fca80
namespace f4m_1406fca80 {
class ScrapHeap;

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(int&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t IntArrayScrap::Add(int&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(int));
    new (&static_cast<int*>(data)[index]) int(static_cast<int&&>(item));
    return index;
}
}   // namespace f4m_1406fca80

// @f4 0x1406fcae0
namespace f4m_1406fcae0 {
// BSTTuple<uint,float>
struct BSTTupleUintFloat {
    BSTTupleUintFloat(const BSTTupleUintFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintFloat& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintFloatArray::Add(const BSTTupleUintFloat& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintFloat));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintFloat*>(data)[index]) BSTTupleUintFloat(item);
    }
    return index;
}
}   // namespace f4m_1406fcae0

// @f4 0x1406fcb50
namespace f4m_1406fcb50 {
// SandBoxTarget
struct SandBoxTarget {
    SandBoxTarget(const SandBoxTarget& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const SandBoxTarget& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t SandBoxTargetArray::Add(const SandBoxTarget& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(SandBoxTarget));
    if (index != (uint32_t)-1) {
        new (&static_cast<SandBoxTarget*>(data)[index]) SandBoxTarget(item);
    }
    return index;
}
}   // namespace f4m_1406fcb50

// @f4 0x1406fcbd0
namespace f4m_1406fcbd0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void FUN_1406fc370(void* a_elem, const void* a_src);

struct Functor_1406fcbd0 {
    void* vftable;
    void* m_allocator;
};

struct Array_1406fcbd0 {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t FUN_1406fcbd0(Array_1406fcbd0* a_this, const void* a_src) {
    Functor_1406fcbd0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_allocator = a_this;
    uint32_t idx = FUN_141b10d80(a_this->m_o10, &functor, a_this->m_o08, 0x50);
    functor.vftable = &DAT_142c496c8;
    uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) * 0x50);
    if (elem) {
        FUN_1406fc370(elem, a_src);
    }
    return idx;
}
}   // namespace f4m_1406fcbd0

// @f4 0x1406fcc50
namespace f4m_1406fcc50 {
class ScrapHeap;

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IntArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(int) */);
}
}   // namespace f4m_1406fcc50

// @f4 0x1406fcc90
namespace f4m_1406fcc90 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace f4m_1406fcc90

// @f4 0x1406fccd0
namespace f4m_1406fccd0 {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SandBoxTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(SandBoxTarget) */);
}
}   // namespace f4m_1406fccd0

// @f4 0x1406fcd10
namespace f4m_1406fcd10 {
struct SandboxFurnitureInfo;  // SandboxFurnitureInfo

// BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>
struct SandboxFurnitureInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SandboxFurnitureInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(SandboxFurnitureInfo) */);
}
}   // namespace f4m_1406fcd10

// @f4 0x1406fcd50
namespace f4m_1406fcd50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1406fcd50(bool enable);
};

void NiCamera::FUN_1406fcd50(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1406fcd50

// @f4 0x1406fcd80
namespace f4m_1406fcd80 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406fcd80

// @f4 0x1406fcdb0
namespace f4m_1406fcdb0 {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SandBoxTargetArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406fcdb0

// @f4 0x1406fcde0
namespace f4m_1406fcde0 {
struct Shared_FUN_1406fcde0 {
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;
};

struct Slot_FUN_1406fcde0 {
    void* field0;
    Shared_FUN_1406fcde0* shared;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
};

struct List_FUN_1406fcde0 : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1406fcde0(uint8_t freeMemory);
};

void List_FUN_1406fcde0::FUN_1406fcde0(uint8_t freeMemory)
{
    Slot_FUN_1406fcde0* slot = (Slot_FUN_1406fcde0*)data;
    if (slot) {
        if (size) {
            size_t n = size;
            do {
                Shared_FUN_1406fcde0* held = slot->shared;
                if (held) {
                    if (_InterlockedDecrement((long*)&held->refCount) == 0)
                        held->Destroy(1);
                }
                ++slot;
                --n;
            } while (n);
        }
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1406fcde0

// @f4 0x1406fce60
namespace f4m_1406fce60 {
struct Entry
{
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

struct EntryArray
{
    Entry* entries;
};

void FUN_1406fce60(EntryArray* object, uint32_t index, uint32_t count)
{
    Entry* entry = &object->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != nullptr)
        {
            entry->value0 = 0;
            entry->value1 = 0xffffffff;
            entry->value2 = 0;
            entry->value3 = 0xffffffff;
            entry->value4 = 0;
        }
        ++entry;
    }
}
}   // namespace f4m_1406fce60

// @f4 0x1406fcea0
namespace f4m_1406fcea0 {
class FurnitureMarkerState;
extern FurnitureMarkerState* FUN_1414a5bd0(FurnitureMarkerState*) throw();

class FurnitureMarkerState {
public:
    FurnitureMarkerState() { FUN_1414a5bd0(this); }
private:
    void* marker;
    unsigned char markerData[16];
};

struct FurnitureHandle {
    FurnitureHandle() : value(0) {}
    unsigned value;
};

class SandboxFurnitureInfo {
public:
    SandboxFurnitureInfo() : furniture(nullptr), markerIndex(-1), inUse(false) {}
private:
    FurnitureHandle handle;
    void* furniture;
    unsigned char locationData[24];
    FurnitureMarkerState markerState;
    int markerIndex;
    unsigned markerFlags;
    bool inUse;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x1406fcea0
void BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    SandboxFurnitureInfo* next = static_cast<SandboxFurnitureInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SandboxFurnitureInfo;
}
}   // namespace f4m_1406fcea0

// @f4 0x1406fcfa0
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406fcfa0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406fcfa0(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406fcfa0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406fcfc0
namespace f4m_1406fcfc0 {
// Does nothing (an empty override or callback).
void FUN_1406fcfc0()
{
}
}   // namespace f4m_1406fcfc0

// @f4 0x1406fcfd0
namespace f4m_1406fcfd0 {
// Does nothing (an empty override or callback).
void FUN_1406fcfd0()
{
}
}   // namespace f4m_1406fcfd0

// @f4 0x1406fcfe0
namespace f4m_1406fcfe0 {
// Does nothing (an empty override or callback).
void FUN_1406fcfe0()
{
}
}   // namespace f4m_1406fcfe0

// @f4 0x1406fcff0
namespace f4m_1406fcff0 {
struct RefObject_1406fcff0
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ptr_1406fcff0
{
    RefObject_1406fcff0* object;
    ~Ptr_1406fcff0() throw()
    {
        RefObject_1406fcff0* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};
struct Element_1406fcff0
{
    uint64_t pad00;
    Ptr_1406fcff0 object;    // 0x08
    char pad10[0x50 - 0x10];
};

struct Array_1406fcff0
{
    Element_1406fcff0* data;        // 0x00
};

void FUN_1406fcff0(Array_1406fcff0* array, uint32_t first, uint32_t count)
{
    Element_1406fcff0* element = &array->data[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element_1406fcff0();
}
}   // namespace f4m_1406fcff0
