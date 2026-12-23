// src/f4staging/f4blk_140700000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140705010
namespace f4m_140705010 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* FUN_140e7ace0(void* container);
EntryArray* FUN_140e7ad00(void* container);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140011500(void* target, ListEntry* entry);

int FUN_140705010(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = FUN_140e7ace0(container);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    EntryArray* entries = FUN_140e7ad00(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                FUN_140011500(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace f4m_140705010

// @f4 0x1407050f0
namespace f4m_1407050f0 {
class BGSProcedureTravel;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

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
    bool FUN_140012820(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140012080();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureTravel, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        FUN_140012080()->creators.FUN_140012820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1407050f0

// @f4 0x140705140
namespace f4m_140705140 {
struct FixedString;
struct ProcedureFactoryTable;
struct TravelProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* DAT_142cf9588[];

ProcedureFactoryManager* FUN_140012080();
void FUN_140012820(ProcedureFactoryTable* table, const FixedString& name,
                   TravelProcedureCreator* const& creator);

struct TravelProcedureCreator
{
    const void* dispatch;
    TravelProcedureCreator* FUN_140705140(const FixedString& name);
};

TravelProcedureCreator* TravelProcedureCreator::FUN_140705140(const FixedString& name)
{
    dispatch = DAT_142cf9588;
    TravelProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = FUN_140012080();
    FUN_140012820(manager->Table(), name, creator);
    return this;
}
}   // namespace f4m_140705140

// @f4 0x140705190
namespace f4m_140705190 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureTravelParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_140705190 {
    ParamArray_140705190()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_140705190();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_140705190 {
    ParamList_140705190() { flag = false; }

    ParamArray_140705190 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_140705190  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::BGSProcedureTyped();
}   // namespace f4m_140705190

// @f4 0x140705200
namespace f4m_140705200 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureTravel)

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
class BGSProcedureTravel : public BGSProcedureBase
{
public:
    BGSProcedureTravel();
};

BGSProcedureTravel::BGSProcedureTravel()
{
}
}   // namespace f4m_140705200

// @f4 0x1407052b0
namespace f4m_1407052b0 {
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
void* FUN_1407052b0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407052b0

// @f4 0x140705300
namespace f4m_140705300 {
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
void* FUN_140705300(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140705300

// @f4 0x140705350
namespace f4m_140705350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140705350(void* apArg1, int apArg2)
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
}   // namespace f4m_140705350

// @f4 0x1407053b0
namespace f4m_1407053b0 {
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
void* FUN_1407053b0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407053b0

// @f4 0x140705400
namespace f4m_140705400 {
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
//   BSTDerivedCreator<BGSProcedureTravel, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureTravel_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140705400

// @f4 0x140705450
namespace f4m_140705450 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureTravel, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureTravel
{
public:
	virtual ~BGSProcedureTravel() { FUN_140010cf0(this); }

	void* FUN_140705450(unsigned int flags);
};

void* BGSProcedureTravel::FUN_140705450(unsigned int flags)
{
	this->BGSProcedureTravel::~BGSProcedureTravel();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140705450

// @f4 0x1407054b0
namespace f4m_1407054b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cf94b8[];
extern unsigned char DAT_1438cc980[];
void* FUN_1407026c0(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1407054b0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf94b8;
    FUN_1407026c0(apArg1, apArg2);
    if (apArg1->m18 != 0)
    {
        Object2* value2 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value2->vf0(1);
        }
    }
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
}   // namespace f4m_1407054b0

// @f4 0x1407055e0
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1407055e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1407055e0(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1407055e0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140705600
namespace f4m_140705600 {
// Stand-in for the object whose flags word sits at +0x20.
struct Unk705600 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    unsigned int unk20;
};

// src: reasoned name - returns bit 1 of the flags word at +0x20.
bool FUN_140705600(Unk705600* obj)
{
    return ((obj->unk20 >> 1) & 1) ? true : false;
}
}   // namespace f4m_140705600

// @f4 0x140705610
namespace f4m_140705610 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_1437412c0[];

unsigned char FUN_140705610(void* apThis, unsigned int auiIndex)
{
	return DAT_1437412c0[auiIndex].ucValue;
}
}   // namespace f4m_140705610

// @f4 0x140705630
namespace f4m_140705630 {
extern "C" {
    extern void* DAT_1437412b0[];
}

extern "C" void* FUN_140705630(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_1437412b0[index];
}
}   // namespace f4m_140705630

// @f4 0x140705650
namespace f4m_140705650 {
extern "C" {
    extern void* DAT_1437412b8[];
}

extern "C" void* FUN_140705650(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_1437412b8[index];
}
}   // namespace f4m_140705650

// @f4 0x140705670
namespace f4m_140705670 {
// FUN_140705670: calls virtual function 1 of the object in entry a_index of the table DAT_1437412b8.
// src: reasoned (name unknown)
class Inner_140705670 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140705670 {
    Inner_140705670* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140705670 DAT_1437412b8[];

struct Object_140705670 {
    uint64_t unk00;  // 00

    void FUN_140705670(uint32_t a_index);
};

void Object_140705670::FUN_140705670(uint32_t a_index)
{
    DAT_1437412b8[a_index].object->Unk01();
}
}   // namespace f4m_140705670

// @f4 0x140705690
namespace f4m_140705690 {
class BSFixedString;
extern BSFixedString DAT_1458ceba0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureTravelParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes> {
public:
    virtual const BSFixedString& FUN_140705690() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::FUN_140705690() const
{
    return DAT_1458ceba0;
}
}   // namespace f4m_140705690

// @f4 0x1407056a0
namespace f4m_1407056a0 {
class BSFixedString;
extern BSFixedString DAT_1458ceba8;

class BGSProcedureTravelExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1407056a0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>::FUN_1407056a0() const
{
    return DAT_1458ceba8;
}
}   // namespace f4m_1407056a0

// @f4 0x1407056b0
namespace f4m_1407056b0 {
// src: reasoned name

extern unsigned char DAT_1458ceba0[];

void* FUN_1407056b0()
{
    return DAT_1458ceba0;
}
}   // namespace f4m_1407056b0

// @f4 0x1407056c0
namespace f4m_1407056c0 {
void FUN_1407056c0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x158) = value;
}
}   // namespace f4m_1407056c0

// @f4 0x1407056d0
namespace f4m_1407056d0 {
void FUN_1407056d0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x154) = value;
}
}   // namespace f4m_1407056d0

// @f4 0x1407056e0
namespace f4m_1407056e0 {
// Stand-in for the object whose byte field at 0x1d is written.
struct UnkObject_1407056e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1c;
    uint8_t unk1d;
};

void FUN_1407056e0(UnkObject_1407056e0* self, char value) {
    self->unk1d = value;
}
}   // namespace f4m_1407056e0

// @f4 0x1407056f0
namespace f4m_1407056f0 {
struct Obj {
    char m_pad[0x15c];
    unsigned char m_value;
};

void FUN_1407056f0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1407056f0

// @f4 0x140705700
namespace f4m_140705700 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140705700(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140705700

// @f4 0x140705720
namespace f4m_140705720 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140705720(void **item);
};

bool HolderStub::FUN_140705720(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140705720

// @f4 0x140705760
namespace f4m_140705760 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140705760(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140705760

// @f4 0x140705770
namespace f4m_140705770 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140705770(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140705770

// @f4 0x1407057c0
namespace f4m_1407057c0 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1407057c0(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1407057c0

// @f4 0x140705810
namespace f4m_140705810 {
class L5810Loader;

// A string as the loader reads it (a pointer to pooled text).
struct L5810Name {
    void* data;
};

// An object made by a factory: slot 3 (vtable offset 0x18) loads it.
class L5810Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Load(L5810Loader* loader);  // 3
};

// A factory filed in the registry: slot 1 makes an object.
class L5810Factory {
public:
    virtual void Unk00();
    virtual L5810Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct L5810Entry {
    const void* key;            // 00
    L5810Factory* factory;      // 08
    L5810Entry* next;           // 10
};

// The factory registry: a hash map of type names to factories.
struct L5810Registry {
    char unk00[0x0C];           // 00
    uint32_t capacity;          // 0C
    char unk10[0x08];           // 10
    L5810Entry* sentinel;       // 18
    char unk20[0x300];          // 20
    L5810Entry* entries;        // 320
};

int32_t FUN_1401316e0(L5810Loader* loader);                  // the current chunk's type
void FUN_140131a50(L5810Loader* loader, char* buffer);       // reads the chunk's text
void FUN_140131730(L5810Loader* loader);                     // moves to the next chunk
void FUN_141b41d40(L5810Name* name, const char* text);       // makes a pooled string
void FUN_141b41e60(L5810Name* name);                         // destroys the string
L5810Registry* FUN_1406bf210();                              // the factory registry
void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline L5810Entry* L5810Find(L5810Registry* registry, const L5810Name& key)
{
    L5810Entry* found = NULL;
    uint32_t hash;
    FUN_141b10830(&hash, key.data, 0);
    L5810Entry* entries = registry->entries;
    if (entries) {
        L5810Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline L5810Object* L5810Make(L5810Registry* registry, const L5810Name& name)
{
    L5810Object* object = NULL;
    L5810Entry* entry = L5810Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (makes an object from its type name chunk; the real name is not known yet).
// When the current chunk is ANAM, reads the type name, makes the object through the registered factory and lets it
// load itself; returns it (or NULL).
L5810Object* FUN_140705810(L5810Loader* loader)
{
    L5810Object* object = NULL;
    if (FUN_1401316e0(loader) == 0x4D414E41) {
        char text[260];
        FUN_140131a50(loader, text);
        FUN_140131730(loader);
        L5810Name name;
        FUN_141b41d40(&name, text);
        object = L5810Make(FUN_1406bf210(), name);
        if (object) {
            object->Load(loader);
        }
        FUN_141b41e60(&name);
    }
    return object;
}
}   // namespace f4m_140705810

// @f4 0x140705930
namespace f4m_140705930 {
// The condition list a conditional procedure item carries.
struct ProcedureItemConditions {
    void* head;  // 00

    void FUN_14072ac20(ProcedureItemConditions* other);  // copies the other item's conditions
};

// src: RTTI .?AVBGSProcedureTreeConditionalItem@@; slot 1 of its vtable (inherited unchanged by derived items) copies
// another item's conditions. Its real name is not known yet.
class BGSProcedureTreeConditionalItem {
public:
    virtual void FUN_140705930(BGSProcedureTreeConditionalItem* other);  // vtable slot 1

    ProcedureItemConditions conditions;  // 08
};

// Takes over the other item's conditions.
void BGSProcedureTreeConditionalItem::FUN_140705930(BGSProcedureTreeConditionalItem* other)
{
    conditions.FUN_14072ac20(&other->conditions);
}
}   // namespace f4m_140705930

// @f4 0x140705950
namespace f4m_140705950 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14072aae0(void*);

void FUN_140705950(Object* apArg1)
{
    FUN_14072aae0(&apArg1->m8);
}
}   // namespace f4m_140705950

// @f4 0x140705960
namespace f4m_140705960 {
// Loads a conditional item of a procedure tree from a plugin file: its conditions, then the file moves on to its
// next chunk.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
class TESFile
{
public:
    void FUN_140131730();   // moves to the next chunk (Skyrim SE counterpart: TESFile::NextChunk, skyrim_decomp)
};

// src: CommonLibF4 TESCondition.h
class TESCondition
{
public:
    void FUN_14072ab20(TESFile* file);   // reads the conditions from the file

    void* head;
};

// src: RTTI (BGSProcedureTreeConditionalItem)
class BGSProcedureTreeConditionalItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();
    void FUN_140705960(TESFile* file);

    TESCondition conditions;
};

void BGSProcedureTreeConditionalItem::FUN_140705960(TESFile* file)
{
    conditions.FUN_14072ab20(file);
    file->FUN_140131730();
}
}   // namespace f4m_140705960

// @f4 0x140705990
namespace f4m_140705990 {
extern "C" void* FUN_1406bf130();
extern "C" void* FUN_1406beae0(void* self, void* arg);

extern "C" void FUN_140705990(void* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *Fn30)(void*);
    void* r = reinterpret_cast<Fn30>(vtable[6])(self);
    void* a = FUN_1406bf130();
    void* obj = FUN_1406beae0(a, r);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn8)(void*);
        reinterpret_cast<Fn8>(vt[1])(obj);
    }
}
}   // namespace f4m_140705990

// @f4 0x1407059d0
namespace f4m_1407059d0 {
struct Value
{
    uint64_t unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Value* unknown028();
    virtual Value* unknown030();
};

bool FUN_1407059d0(Object* object, Object* other)
{
    Value* otherValue = other->unknown028();
    Value* objectValue = object->unknown030();
    return objectValue->unknown000 == otherValue->unknown000;
}
}   // namespace f4m_1407059d0

// @f4 0x140705a10
namespace f4m_140705a10 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned __int64 u10;
};
extern void* DAT_142cef788[];
void FUN_14072aa00(void* apThis);
extern void* DAT_142cf9788[];

Object* FUN_140705a10(Object* apThis)
{
	apThis->pVtable = DAT_142cef788;
	FUN_14072aa00(&apThis->k8);
	apThis->pVtable = DAT_142cf9788;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_140705a10

// @f4 0x140705a50
namespace f4m_140705a50 {
extern "C" void* DAT_142cf9788;
extern "C" void* DAT_142cef788;
extern "C" void* DAT_142cef648;
extern "C" void FUN_14072aa20(void* self);

struct BGSProcedureTreeProcedure_140705a50 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void FUN_140705a50(BGSProcedureTreeProcedure_140705a50* self)
{
    self->vtable = &DAT_142cf9788;
    void* p = self->unk10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
    }
    self->vtable = &DAT_142cef788;
    FUN_14072aa20(&self->unk08);
    self->vtable = &DAT_142cef648;
}
}   // namespace f4m_140705a50

// @f4 0x140705aa0
namespace f4m_140705aa0 {
class BSFixedString;

class ProcedureItem
{
public:
    virtual ~ProcedureItem();
    virtual void CopyFrom(const ProcedureItem* other);
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual const BSFixedString& GetTypeName() const;
};

class ProcedureItemCreator
{
public:
    virtual ~ProcedureItemCreator();
    virtual ProcedureItem* Create();
};

class ProcedureItemFactoryManager
{
public:
    ProcedureItemCreator* FUN_140011bc0(const BSFixedString& name);
};

ProcedureItemFactoryManager* FUN_140012080();

struct ProcedureChildList
{
    void* head;
};

inline ProcedureItem* CreateProcedureItem(const BSFixedString& name)
{
    ProcedureItem* result = 0;
    ProcedureItemCreator* creator = FUN_140012080()->FUN_140011bc0(name);
    if (creator)
        result = creator->Create();
    return result;
}

void FUN_14072ac20(ProcedureChildList* list, const ProcedureChildList* source, void* context);

class BGSProcedureTreeProcedure
{
public:
    const void* const* vtable;
    ProcedureChildList children;
    ProcedureItem* item;

    void FUN_140705aa0(const BGSProcedureTreeProcedure* other, void* context);
};

void BGSProcedureTreeProcedure::FUN_140705aa0(const BGSProcedureTreeProcedure* other, void* context)
{
    FUN_14072ac20(&children, &other->children, context);
    if (other) {
        item = other->item ? CreateProcedureItem(other->item->GetTypeName()) : 0;
        if (item)
            item->CopyFrom(other->item);
    }
}
}   // namespace f4m_140705aa0

// @f4 0x140705b40
namespace f4m_140705b40 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* FUN_141b41d40(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void FUN_141b41e60();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019
enum CHUNK_ID
{
    CHUNK_PNAM = 0x4D414E50,
};

// src: PC_PDB_2019
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(char* apBuffer);
    bool NextChunk();
};

// src: PC_PDB_2019
class TESCondition
{
public:
    void LoadCompact(TESFile* apFile);

    void* pHead;
};

// src: symbol map (IProcedure; vtable slots from the code)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void Load(TESFile* apFile);     // slot 4
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: PC_PDB_2019 (vtable slots from the code)
class BGSProcedureTreeConditionalItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();
    virtual void vt01();
    virtual void vt02();
    virtual void Load(TESFile* apFile);     // slot 3

    TESCondition Conditions;                // 08
};

// src: PC_PDB_2019
class BGSProcedureTreeProcedure : public BGSProcedureTreeConditionalItem
{
public:
    virtual void Load(TESFile* apFile);

    IProcedure* pProcedure;                 // 10
};

// src: PC_PDB_2019 0x140705b40
void BGSProcedureTreeProcedure::Load(TESFile* apFile)
{
    Conditions.LoadCompact(apFile);
    apFile->NextChunk();
    IProcedure* pNewProcedure = 0;
    if (apFile->GetTESChunk() == CHUNK_PNAM) {
        char ctypeNameID[260];
        apFile->GetChunkData(ctypeNameID);
        apFile->NextChunk();
        BSFixedString ctypeName;
        ctypeName.FUN_141b41d40(ctypeNameID);
        pNewProcedure = CreateProcedure(ctypeName);
        if (pNewProcedure)
            pNewProcedure->Load(apFile);
        ctypeName.FUN_141b41e60();
    }
    pProcedure = pNewProcedure;
}
}   // namespace f4m_140705b40

// @f4 0x140705c70
namespace f4m_140705c70 {
extern "C" void FUN_14072aae0(void* self);

struct Obj_140705c70 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void FUN_140705c70(Obj_140705c70* self, void* arg)
{
    FUN_14072aae0(reinterpret_cast<uint8_t*>(self) + 8);
    void* p = self->unk10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vt[5]);
        fn(p, arg);
    }
}
}   // namespace f4m_140705c70

// @f4 0x140705cb0
namespace f4m_140705cb0 {
class FUN_140705cb0_Handler
{
public:
    virtual void Unk00();
    virtual void Handle(void* value, void* item); // 0x08
};

struct FUN_140705cb0_Item
{
    uint8_t                 unk00[0x20];
    FUN_140705cb0_Handler* handler; // 0x20
};

// Reasoned: a visitor: passes its value (0x10) and the item to the item's handler.
struct FUN_140705cb0_Visitor
{
    void FUN_140705cb0(FUN_140705cb0_Item* const* item);

    uint8_t unk00[0x10];
    void*   value; // 0x10
};

void FUN_140705cb0_Visitor::FUN_140705cb0(FUN_140705cb0_Item* const* item)
{
    (*item)->handler->Handle(value, (void*)item);
}
}   // namespace f4m_140705cb0

// @f4 0x140705cd0
namespace f4m_140705cd0 {
// FUN_140705cd0: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705cd0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_140705cd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705cd0* inner;  // 10

    void FUN_140705cd0();
};

void Object_140705cd0::FUN_140705cd0()
{
    inner->Unk06();
}
}   // namespace f4m_140705cd0

// @f4 0x140705cf0
namespace f4m_140705cf0 {
// FUN_140705cf0: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705cf0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_140705cf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705cf0* inner;  // 10

    void FUN_140705cf0();
};

void Object_140705cf0::FUN_140705cf0()
{
    inner->Unk07();
}
}   // namespace f4m_140705cf0

// @f4 0x140705d10
namespace f4m_140705d10 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xf0
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140705d10(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_140705d10(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140705d10

// @f4 0x140705d30
namespace f4m_140705d30 {
// FUN_140705d30: calls virtual function 8 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705d30 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_140705d30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705d30* inner;  // 10

    void FUN_140705d30();
};

void Object_140705d30::FUN_140705d30()
{
    inner->Unk08();
}
}   // namespace f4m_140705d30

// @f4 0x140705d50
namespace f4m_140705d50 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual bool Check() = 0;  // vtable +0xa8
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140705d50() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_140705d50() const
{
    return part && part->Check();
}
}   // namespace f4m_140705d50

// @f4 0x140705d80
namespace f4m_140705d80 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual bool Check() = 0;  // vtable +0xd8
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140705d80() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_140705d80() const
{
    return part && part->Check();
}
}   // namespace f4m_140705d80

// @f4 0x140705db0
namespace f4m_140705db0 {
struct VTable_140705db0 {
    void (*fn00)(void*, void*);
    void (*fn08)(void*, void*);
    void (*fn10)(void*, void*);
};

struct Obj_140705db0 {
    VTable_140705db0* vtable;
};

extern "C" void FUN_140705db0(Obj_140705db0* self, Obj_140705db0* other)
{
    VTable_140705db0* vt = other->vtable;
    vt->fn00(other, self);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (p != nullptr) {
        VTable_140705db0* vt2 = other->vtable;
        vt2->fn10(other, p);
    }
    VTable_140705db0* vt3 = other->vtable;
    vt3->fn08(other, self);
}
}   // namespace f4m_140705db0

// @f4 0x140705e00
namespace f4m_140705e00 {
// FUN_140705e00: calls virtual function 28 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705e00 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();  // E0
};

struct Object_140705e00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705e00* inner;  // 10

    void FUN_140705e00();
};

void Object_140705e00::FUN_140705e00()
{
    inner->Unk1C();
}
}   // namespace f4m_140705e00

// @f4 0x140705e20
namespace f4m_140705e20 {
// FUN_140705e20: calls virtual function 29 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140705e20 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();  // E8
};

struct Object_140705e20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140705e20* inner;  // 10

    void FUN_140705e20();
};

void Object_140705e20::FUN_140705e20()
{
    inner->Unk1D();
}
}   // namespace f4m_140705e20

// @f4 0x140705e40
namespace f4m_140705e40 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual bool Check() = 0;  // vtable +0xb0
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140705e40() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_140705e40() const
{
    return part && part->Check();
}
}   // namespace f4m_140705e40

// @f4 0x140705e70
namespace f4m_140705e70 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual bool Check() = 0;  // vtable +0xc8
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140705e70() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_140705e70() const
{
    return part && part->Check();
}
}   // namespace f4m_140705e70

// @f4 0x140705ea0
namespace f4m_140705ea0 {
class Owned_140705ea0
{
public:
    virtual ~Owned_140705ea0();
};

class Holder_140705ea0
{
public:
    void FUN_140705ea0(Owned_140705ea0* object);

    char pad00[0x10];
    Owned_140705ea0* object;    // 0x10
};

// Replaces the owned object, deleting the old one.
void Holder_140705ea0::FUN_140705ea0(Owned_140705ea0* newObject)
{
    delete object;
    object = newObject;
}
}   // namespace f4m_140705ea0

// @f4 0x140705fd0
namespace f4m_140705fd0 {
class TESForm;
class TESCondition;

namespace BSCRC32 {
void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

class BSFixedString {
public:
    const char* data;
};


extern __declspec(thread) unsigned DAT_146a8c9c0;

extern void FUN_14072ac20(TESCondition* self, const TESCondition* apCopy, TESForm* apOwner);
extern bool FUN_141b10f40(BSTArrayBase* self, void* arFunctor, unsigned auiAllocSize, unsigned auiNewAllocSize, unsigned auiElemSize);

extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

struct BranchFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class IProcedureTreeItem;

struct ItemCreator {
    virtual void v0();
    virtual IProcedureTreeItem* Create();
};

struct ItemEntry {
    const char* key;
    ItemCreator* value;
    ItemEntry* next;
};

struct ItemFactory {
    char pad0[0xc];
    unsigned capacity;
    char pad10[8];
    ItemEntry* sentinel;
    ItemEntry local[32];
    ItemEntry* entries;

    __forceinline ItemEntry* Find(const BSFixedString& name)
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)name.data, 0);
        ItemEntry* found = 0;
        if (entries) {
            ItemEntry* e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == name.data) {
                        found = e;
                        break;
                    }
                    e = e->next;
                    if (!e)
                        break;
                } while (e != sentinel);
            }
        }
        return found;
    }
};
extern ItemFactory& FUN_1406bf210();

struct MemoryContext {
    unsigned prev;
    explicit MemoryContext(unsigned n) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
    void restore() const { DAT_146a8c9c0 = prev; }
};

struct BranchData {
    BranchData() : a(0), b(0), c(0) {}
    void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    unsigned __int64 a;
    unsigned b;
    unsigned char c;
};

class IProcedureTreeItem {
public:
    virtual void v0();
    virtual void Copy(const IProcedureTreeItem* apCopy, TESForm* apOwner);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const BSFixedString& GetName() const;
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual const BranchData* GetData() const;
    virtual void SetData(BranchData* apData);
    virtual bool HasData() const;
};

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    char conditions[8];
};

class ItemArray {
public:
    IProcedureTreeItem** Data() const { return static_cast<IProcedureTreeItem**>(allocator.data); }

    __forceinline void Reserve(unsigned auiCount)
    {
        unsigned uiNeeded = base.size + auiCount;
        if (uiNeeded > allocator.capacity) {
            BranchFunctor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &allocator;
            FUN_141b10f40(&base, &functor, allocator.capacity, uiNeeded, 8);
        }
    }

    __forceinline void Push(IProcedureTreeItem* apItem)
    {
        unsigned capacity = allocator.capacity;
        BranchFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        unsigned index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
        functor.vtable = DAT_142c496c8;
        new (&Data()[index]) IProcedureTreeItem*(apItem);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    virtual void Copy(const IProcedureTreeItem* apCopy, TESForm* apOwner);

    ItemArray ChildrenA;
    unsigned uiFlags;
};

// src: PC_PDB_2019 0x140705fd0
void BGSProcedureTreeBranch::Copy(const IProcedureTreeItem* apCopy, TESForm* apOwner)
{
    const BGSProcedureTreeBranch* pCopy = static_cast<const BGSProcedureTreeBranch*>(apCopy);
    FUN_14072ac20(reinterpret_cast<TESCondition*>(conditions), reinterpret_cast<const TESCondition*>(pCopy->conditions), apOwner);
    uiFlags = pCopy->uiFlags;
    unsigned uiCount = pCopy->ChildrenA.base.size;
    ItemArray* pChildren = &ChildrenA;
    pChildren->Reserve(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
        const BSFixedString& name = pCopy->ChildrenA.Data()[i]->GetName();
        IProcedureTreeItem* pNew = 0;
        ItemEntry* it = FUN_1406bf210().Find(name);
        if (it && it->value)
            pNew = it->value->Create();
        pChildren->Push(pNew);
        IProcedureTreeItem* pItem = pChildren->Data()[i];
        pItem->Copy(pCopy->ChildrenA.Data()[i], apOwner);
    }
    if (HasData()) {
        BranchData* pData = 0;
        if (pCopy->GetData()) {
            MemoryContext context(0x70);
            pData = new BranchData;
            *pData = *pCopy->GetData();
            context.restore();
        }
        SetData(pData);
    }
}
}   // namespace f4m_140705fd0
