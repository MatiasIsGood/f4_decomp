// src/f4staging/f4blk_140700000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <math.h>
#include <new>

// @f4 0x14070b030
namespace f4m_14070b030 {
void FUN_14070b050(void* apThis);

void* FUN_14070b030(void* apThis)
{
	FUN_14070b050(apThis);
	return apThis;
}
}   // namespace f4m_14070b030

// @f4 0x14070b050
namespace f4m_14070b050 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is FUN_141b10d00 (listed in BSTArray.h).
class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

bool FUN_141b10d50(ArrayBase_FUN_141b10d00* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

class ScrapArray_14070b050 : public BSScrapArrayAllocator
{
public:
    ScrapArray_14070b050(uint32_t a, uint32_t count);

    ArrayBase_FUN_141b10d00 base;   // 0x18
};

ScrapArray_14070b050::ScrapArray_14070b050(uint32_t a, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    if (FUN_141b10d50(&base, functor, a > count ? a : count, 8) && count)
        base.size = count;
}
}   // namespace f4m_14070b050

// @f4 0x14070b0f0
namespace f4m_14070b0f0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureUseIdleMarker)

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
class BGSProcedureUseIdleMarker : public BGSProcedureBase
{
public:
    BGSProcedureUseIdleMarker();
};

BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker()
{
}
}   // namespace f4m_14070b0f0

// @f4 0x14070b180
namespace f4m_14070b180 {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14070b180();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESIdleFormPtrArrayScrap::FUN_14070b180()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14070b180

// @f4 0x14070b1b0
namespace f4m_14070b1b0 {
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

    void FUN_14070b1b0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14070b1b0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14070b1b0

// @f4 0x14070b220
namespace f4m_14070b220 {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureUseIdleMarker_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14070b220

// @f4 0x14070b270
namespace f4m_14070b270 {
class IProcedure;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Creator base for IProcedure factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_14070b270(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace f4m_14070b270

// @f4 0x14070b2c0
namespace f4m_14070b2c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14070b2c0(void* apArg1, int apArg2)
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
}   // namespace f4m_14070b2c0

// @f4 0x14070b320
namespace f4m_14070b320 {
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
void* FUN_14070b320(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_14070b320

// @f4 0x14070b370
namespace f4m_14070b370 {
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
void* FUN_14070b370(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_14070b370

// @f4 0x14070b3c0
namespace f4m_14070b3c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureUseIdleMarker, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureUseIdleMarker
{
public:
	virtual ~BGSProcedureUseIdleMarker() { FUN_140010cf0(this); }

	void* FUN_14070b3c0(unsigned int flags);
};

void* BGSProcedureUseIdleMarker::FUN_14070b3c0(unsigned int flags)
{
	this->BGSProcedureUseIdleMarker::~BGSProcedureUseIdleMarker();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14070b3c0

// @f4 0x14070b420
namespace f4m_14070b420 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x20];
    Object3* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142c4a1e8[];
extern unsigned char DAT_142cf9bf8[];
extern unsigned char DAT_142cf9c48[];
extern unsigned char DAT_1438cc980[];
void* FUN_140438370(Object2*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14070b420(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf9bf8;
    Object2* sub = (Object2*)&apArg1->m8;
    sub->m0 = DAT_142cf9c48;
    FUN_140438370(sub, apArg2);
    if (apArg1->m30 != 0)
    {
        Object3* value3 = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    apArg1->m8 = DAT_142c4a1e8;
    apArg1->m0 = DAT_142c49808;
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
}   // namespace f4m_14070b420

// @f4 0x14070b4d0
namespace f4m_14070b4d0 {
// src: PC_PDB_2019 0x14070b4d0
float BSAngleWrap(float angle)
{
    if (angle > 3.1415927f) {
        return fmodf(angle - -3.1415927f, 6.2831855f) - 3.1415927f;
    } else if (!(angle >= -3.1415927f)) {
        return fmodf(angle - -3.1415927f, 6.2831855f) + 3.1415927f;
    }
    return angle;
}
}   // namespace f4m_14070b4d0

// @f4 0x14070b5a0
namespace f4m_14070b5a0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14070b5a0(bool enable);
};

void NiCamera::FUN_14070b5a0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14070b5a0

// @f4 0x14070b680
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_14070b680 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_14070b680(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_14070b680
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x14070b6a0
namespace f4m_14070b6a0 {
// Does nothing (an empty override or callback).
void FUN_14070b6a0()
{
}
}   // namespace f4m_14070b6a0

// @f4 0x14070b6b0
namespace f4m_14070b6b0 {
struct Object_14070b6b0
{
    uint32_t FUN_14070b6b0() const;

    uint8_t unk00[0x8];
    uint8_t unkBits : 2; // 0x08
    uint8_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t Object_14070b6b0::FUN_14070b6b0() const
{
    return flag;
}
}   // namespace f4m_14070b6b0

// @f4 0x14070b6c0
namespace f4m_14070b6c0 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143741770[];

unsigned char FUN_14070b6c0(void* apThis, unsigned int auiIndex)
{
	return DAT_143741770[auiIndex].ucValue;
}
}   // namespace f4m_14070b6c0

// @f4 0x14070b6e0
namespace f4m_14070b6e0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14070b6e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14070b6e0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14070b6e0::FUN_14070b6e0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14070b6e0

// @f4 0x14070b720
namespace f4m_14070b720 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_14070b720

// @f4 0x14070b790
namespace f4m_14070b790 {
extern "C" {
    extern void* DAT_143741760[];
}

extern "C" void* FUN_14070b790(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143741760[index];
}
}   // namespace f4m_14070b790

// @f4 0x14070b7b0
namespace f4m_14070b7b0 {
extern "C" {
    extern void* DAT_143741768[];
}

extern "C" void* FUN_14070b7b0(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143741768[index];
}
}   // namespace f4m_14070b7b0

// @f4 0x14070b7d0
namespace f4m_14070b7d0 {
// FUN_14070b7d0: calls virtual function 1 of the object in entry a_index of the table DAT_143741768.
// src: reasoned (name unknown)
class Inner_14070b7d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_14070b7d0 {
    Inner_14070b7d0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_14070b7d0 DAT_143741768[];

struct Object_14070b7d0 {
    uint64_t unk00;  // 00

    void FUN_14070b7d0(uint32_t a_index);
};

void Object_14070b7d0::FUN_14070b7d0(uint32_t a_index)
{
    DAT_143741768[a_index].object->Unk01();
}
}   // namespace f4m_14070b7d0

// @f4 0x14070b7f0
namespace f4m_14070b7f0 {
struct Self14070b7f0 {
    void* f000; void* f008; void* f010;
    float value;
};

// src: reasoned - field accessor at offset 0x18
float FUN_14070b7f0(Self14070b7f0* self)
{
    return self->value;
}
}   // namespace f4m_14070b7f0

// @f4 0x14070b800
namespace f4m_14070b800 {
class BSFixedString;
extern BSFixedString DAT_145a03200;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUseIdleMarkerParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes> {
public:
    virtual const BSFixedString& FUN_14070b800() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::FUN_14070b800() const
{
    return DAT_145a03200;
}
}   // namespace f4m_14070b800

// @f4 0x14070b810
namespace f4m_14070b810 {
class BSFixedString;
extern BSFixedString DAT_145a03208;

class BGSProcedureUseIdleMarkerExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_14070b810() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>::FUN_14070b810() const
{
    return DAT_145a03208;
}
}   // namespace f4m_14070b810

// @f4 0x14070b820
namespace f4m_14070b820 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14070b820(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14070b820

// @f4 0x14070b840
namespace f4m_14070b840 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14070b840(void **item);
};

bool HolderStub::FUN_14070b840(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14070b840

// @f4 0x14070b880
namespace f4m_14070b880 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14070b880(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14070b880

// @f4 0x14070b890
namespace f4m_14070b890 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14070b890(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14070b890

// @f4 0x14070b8e0
namespace f4m_14070b8e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14070b8e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14070b8e0

// @f4 0x14070b930
namespace f4m_14070b930 {
// src: RTTI .?AVBGSProcedureUseMagic@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseMagic {
public:
    virtual uint32_t FUN_14070b930();  // vtable slot 17
};

// Returns the constant 11 for this class.
uint32_t BGSProcedureUseMagic::FUN_14070b930()
{
    return 11;
}
}   // namespace f4m_14070b930

// @f4 0x14070b940
namespace f4m_14070b940 {
class Actor;
class BGSProcedureUseMagic;

// The procedure's target as checked here: virtual slot 19 (vtable offset 0x98) says whether it is still usable.
class UseMagicTargetVirtuals19 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual bool IsUsable();  // 19
};

// What runs a procedure: the actor at +0x00 and the package data at +0x10.
struct UseMagicProcedureOwner {
    Actor* actor;   // 00
    void* unk08;    // 08
    void* package;  // 10
};

// The use-magic procedure's running state.
struct UseMagicExecState {
    char unk00[0x10];                   // 00
    uint32_t unk10;                     // 10
    uint32_t unk14;                     // 14
    char unk18[0x08];                   // 18
    UseMagicTargetVirtuals19* target;   // 20
    char unk28[0x10];                   // 28
    void* unk38;                        // 38
    char unk40[0x10];                   // 40
    uint16_t castCount;                 // 50
    char unk52[0x06];                   // 52
    uint32_t unk58;                     // 58
};

// The procedure's execution context.
struct UseMagicProcedureContext {
    UseMagicProcedureOwner* owner;  // 00
    UseMagicExecState* state;       // 08
};

// An integer package data entry (its value at +0x10).
struct UseMagicPackageInt {
    char unk00[0x10];  // 00
    int32_t value;     // 10
};

UseMagicPackageInt* FUN_1406c09e0(void* data, uint32_t index, void* package);  // a package data entry
// Finds a target for the procedure.
void FUN_1406c0780(BGSProcedureUseMagic* procedure, UseMagicProcedureContext* context, uint32_t kind,
                   UseMagicTargetVirtuals19** target);
int32_t FUN_141b12de0(int32_t low, int32_t high);   // a random integer in [low, high]
void FUN_140717100(UseMagicProcedureContext* context);  // ends the procedure

// src: RTTI .?AVBGSProcedureUseMagic@@, virtual function slot 9; the real name is not known yet.
// Starts a use-magic run when there is no usable target: resets the state, picks how many times to cast from the
// package's minimum/maximum entries (8 and 9, at least 1), finds a target and ends the procedure when there is none.
void FUN_14070b940(BGSProcedureUseMagic* procedure, UseMagicProcedureContext* context)
{
    if (!*reinterpret_cast<void**>(reinterpret_cast<char*>(context->owner->actor) + 0x300)) {
        return;
    }
    UseMagicExecState* state = context->state;
    if (state->target && state->target->IsUsable()) {
        return;
    }
    state->unk10 = 3;
    state->unk14 = 2;
    state->unk38 = NULL;
    state->unk58 = 0;
    void* package = context->owner->package;
    UseMagicPackageInt* minimum = FUN_1406c09e0(reinterpret_cast<char*>(procedure) + 8, 8, package);
    UseMagicPackageInt* maximum = FUN_1406c09e0(reinterpret_cast<char*>(procedure) + 8, 9, package);
    int32_t high = maximum->value;
    int32_t low = minimum->value;
    if (low > high) {
        const int32_t swap = high;
        high = low;
        low = swap;
    }
    if (high < 1) {
        high = 1;
    }
    if (low < 1) {
        low = 1;
    }
    const int32_t count = FUN_141b12de0(low, high);
    state->castCount = static_cast<uint16_t>(count < 1 ? 1 : count);
    FUN_1406c0780(procedure, context, 0, &state->target);
    if (!state->target || !state->target->IsUsable()) {
        FUN_140717100(context);
    }
}
}   // namespace f4m_14070b940

// @f4 0x14070ba70
namespace f4m_14070ba70 {
class CheckTarget_14070ba70
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual bool unk98();
};

struct Holder_14070ba70
{
    uint64_t unk00;                        
    uint64_t unk08;                        
    uint64_t unk10;                        
    uint64_t unk18;                        
    CheckTarget_14070ba70* target;         
};

struct Arg2_14070ba70
{
    uint64_t unk00;                        
    Holder_14070ba70* holder;              
};

class Source_14070ba70
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(void* arg);
};

void FUN_140716ee0(void* context, CheckTarget_14070ba70* target);

void FUN_14070ba70(Source_14070ba70* source, Arg2_14070ba70* arg2, void* context)
{
    Holder_14070ba70* holder = arg2->holder;
    if (holder->target == 0 || !holder->target->unk98())
    {
        source->unk48(arg2);
        if (holder->target == 0 || !holder->target->unk98())
            return;
    }
    FUN_140716ee0(context, holder->target);
}
}   // namespace f4m_14070ba70

// @f4 0x14070baf0
namespace f4m_14070baf0 {
extern "C" int FUN_140db8920(void* self);
extern "C" void FUN_14070cc60(void* self, void* arg);
extern "C" void FUN_14070bc90(void* self, void* arg);

extern "C" void FUN_14070baf0(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300) == nullptr) {
        return;
    }
    int result = FUN_140db8920(obj);
    if (result != 0) {
        uint32_t v = static_cast<uint32_t>(result) - 1;
        if (v <= 2) {
            FUN_14070cc60(self, arg);
        }
        return;
    }
    FUN_14070bc90(self, arg);
}
}   // namespace f4m_14070baf0

// @f4 0x14070bb60
namespace f4m_14070bb60 {
class BGSProcedureUseMagic; // src: RTTI
class IProcedure;           // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>     ProcedureUseMagicCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03210;
extern "C" uint64_t      DAT_145a05a20;
extern "C" uint32_t      DAT_145a05a28;
extern "C" void          DAT_142bbc200();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureUseMagicFactory() // src: RTTI
{
    DAT_145a03210.Assign( "UseMagic" );

    if ( ( DAT_145a05a28 & 1 ) == 0 )
    {
        DAT_145a05a28 |= 1;
        void* self = new ( &DAT_145a05a20 )
            AutoRegisterFactory<ProcedureUseMagicCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03210.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03210, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05a20 ) AutoRegisterCreator<BGSProcedureUseMagic, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbc200 );
    }
}
}   // namespace f4m_14070bb60
