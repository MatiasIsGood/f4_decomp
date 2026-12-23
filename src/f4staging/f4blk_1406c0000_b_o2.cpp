// src/f4staging/f4blk_1406c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1406cb020
namespace f4m_1406cb020 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406cb020(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cb020

// @f4 0x1406cb0a0
namespace f4m_1406cb0a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406cb0a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cb0a0

// @f4 0x1406cb150
namespace f4m_1406cb150 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406cb150(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406cb150

// @f4 0x1406cb1a0
namespace f4m_1406cb1a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406cb1a0(ManagedObject* const& object)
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
}   // namespace f4m_1406cb1a0

// @f4 0x1406cb220
namespace f4m_1406cb220 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406cb220(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406cb220

// @f4 0x1406cb240
namespace f4m_1406cb240 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406cb240(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406cb240

// @f4 0x1406cb290
namespace f4m_1406cb290 {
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
int FUN_1406cb290(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406cb290

// @f4 0x1406cb2d0
namespace f4m_1406cb2d0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406cb2d0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406cb2d0

// @f4 0x1406cb310
namespace f4m_1406cb310 {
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
int FUN_1406cb310(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406cb310

// @f4 0x1406cb360
namespace f4m_1406cb360 {
class BGSProcedureDialogueActivate;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406cb360

// @f4 0x1406cb3b0
namespace f4m_1406cb3b0 {
extern const unsigned char DAT_142cf2e28[];

struct AutoRegisterFactory // src: PDB 1.10.155
{
    const void* vftable; // src: PDB 1.10.155
};

struct BSTFactoryManager // src: PDB 1.10.155
{
    char padding[8];
    void* factories; // src: PDB 1.10.155 (scatter table)
};

extern BSTFactoryManager* FUN_140012080(); // src: PDB 1.10.155 (QInstance)
extern void FUN_140012820(void* aTable, const void* aIdentifier, const void** aCreator); // src: PDB 1.10.155 (SetAtImpl)

// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate,IProcedure>,...>::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* FUN_1406cb3b0(AutoRegisterFactory* aThis, const void* aIdentifier)
{
    aThis->vftable = DAT_142cf2e28;
    const void* registered = aThis;
    BSTFactoryManager* manager = FUN_140012080();
    FUN_140012820(&manager->factories, aIdentifier, &registered);
    return aThis;
}
}   // namespace f4m_1406cb3b0

// @f4 0x1406cb410
namespace f4m_1406cb410 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406cb410 {
    ParamArray_1406cb410()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406cb410();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406cb410 {
    ParamList_1406cb410() { flag = false; }

    ParamArray_1406cb410 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406cb410  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406cb410

// @f4 0x1406cb4a0
namespace f4m_1406cb4a0 {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

ConditionArrayStorage* FUN_141b10fd0(ConditionArrayStorage* storage);
uint32_t* FUN_141b10d00(uint32_t* count);

struct ConditionArray
{
    ConditionArrayStorage storage;
    uint32_t count;
};

struct ProcedureConditions
{
    ConditionArray array;
    bool active;

    ProcedureConditions()
    {
        FUN_141b10fd0(&array.storage);
        FUN_141b10d00(&array.count);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : procedureFlags(0), parent(0) {}

    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t procedureFlags;
    BGSProcedureBase* parent;
};

class BGSProcedureDialogueActivate : public BGSProcedureBase
{
public:
    BGSProcedureDialogueActivate() {}
    BGSProcedureDialogueActivate* FUN_1406cb4a0();
};

BGSProcedureDialogueActivate* BGSProcedureDialogueActivate::FUN_1406cb4a0()
{
    this->BGSProcedureDialogueActivate::BGSProcedureDialogueActivate();
    return this;
}
}   // namespace f4m_1406cb4a0

// @f4 0x1406cb560
namespace f4m_1406cb560 {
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
//   AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureDialogueActivate_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406cb560

// @f4 0x1406cb5b0
namespace f4m_1406cb5b0 {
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
void* FUN_1406cb5b0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406cb5b0

// @f4 0x1406cb600
namespace f4m_1406cb600 {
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
void* FUN_1406cb600(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406cb600

// @f4 0x1406cb650
namespace f4m_1406cb650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406cb650(void* apArg1, int apArg2)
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
}   // namespace f4m_1406cb650

// @f4 0x1406cb6b0
namespace f4m_1406cb6b0 {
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
void* FUN_1406cb6b0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406cb6b0

// @f4 0x1406cb700
namespace f4m_1406cb700 {
class IProcedure;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_1406cb700(uint32_t deletionFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deletionFlags & 1)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, this, false);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace f4m_1406cb700

// @f4 0x1406cb750
namespace f4m_1406cb750 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureDialogueActivate, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureDialogueActivate
{
public:
	virtual ~BGSProcedureDialogueActivate() { FUN_140010cf0(this); }

	void* FUN_1406cb750(unsigned int flags);
};

void* BGSProcedureDialogueActivate::FUN_1406cb750(unsigned int flags)
{
	this->BGSProcedureDialogueActivate::~BGSProcedureDialogueActivate();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406cb750

// @f4 0x1406cb7b0
namespace f4m_1406cb7b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cf2d98[];
extern unsigned char DAT_1438cc980[];
void* FUN_1405a0e60(void*);
void* FUN_1406c9cb0(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1406cb7b0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf2d98;
    FUN_1406c9cb0(apArg1, apArg2);
    FUN_1405a0e60(&apArg1->m28);
    if (apArg1->m18 != 0)
    {
        Object2* value3 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value3->vf0(1);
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
}   // namespace f4m_1406cb7b0

// @f4 0x1406cb8e0
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406cb8e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406cb8e0(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406cb8e0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406cb900
namespace f4m_1406cb900 {
// src: reasoned name

extern unsigned char DAT_145a02fc8[];

void* FUN_1406cb900()
{
    return DAT_145a02fc8;
}
}   // namespace f4m_1406cb900

// @f4 0x1406cb910
namespace f4m_1406cb910 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_1406cb910(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1406cb910

// @f4 0x1406cb920
namespace f4m_1406cb920 {
struct Record_1406cb920
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char FUN_1406cb920(const Record_1406cb920* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1406cb920

// @f4 0x1406cb930
namespace f4m_1406cb930 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373c4b0[];

uint8_t FUN_1406cb930(const void*, uint32_t index)
{
    return DAT_14373c4b0[index].type;
}
}   // namespace f4m_1406cb930

// @f4 0x1406cb950
namespace f4m_1406cb950 {
extern int DAT_145a05118;
extern unsigned char DAT_145a05110[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb9880();

void* FUN_1406cb950()
{
    if ((DAT_145a05118 & 1) == 0)
    {
        DAT_145a05118 = DAT_145a05118 | 1;
        FUN_141b41d40(DAT_145a05110, "Location");
        FUN_142936bcc(FUN_142bb9880);
    }
    return DAT_145a05110;
}
}   // namespace f4m_1406cb950

// @f4 0x1406cb9b0
namespace f4m_1406cb9b0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373c4b0[];

const char* FUN_1406cb9b0(const void*, uint32_t index)
{
    return DAT_14373c4b0[index].name;
}
}   // namespace f4m_1406cb9b0

// @f4 0x1406cb9d0
namespace f4m_1406cb9d0 {
extern "C" {
    extern void* DAT_14373c4b8[];
}

extern "C" void* FUN_1406cb9d0(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373c4b8[index];
}
}   // namespace f4m_1406cb9d0

// @f4 0x1406cb9f0
namespace f4m_1406cb9f0 {
// FUN_1406cb9f0: calls virtual function 1 of the object in entry a_index of the table DAT_14373c4b8.
// src: reasoned (name unknown)
class Inner_1406cb9f0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406cb9f0 {
    Inner_1406cb9f0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406cb9f0 DAT_14373c4b8[];

struct Object_1406cb9f0 {
    uint64_t unk00;  // 00

    void FUN_1406cb9f0(uint32_t a_index);
};

void Object_1406cb9f0::FUN_1406cb9f0(uint32_t a_index)
{
    DAT_14373c4b8[a_index].object->Unk01();
}
}   // namespace f4m_1406cb9f0

// @f4 0x1406cba10
namespace f4m_1406cba10 {
extern void* DAT_145a01710;

void* FUN_1406cba10()
{
    return DAT_145a01710;
}
}   // namespace f4m_1406cba10

// @f4 0x1406cba20
namespace f4m_1406cba20 {
extern void* DAT_145a01710;

void* FUN_1406cba20()
{
    return DAT_145a01710;
}
}   // namespace f4m_1406cba20

// @f4 0x1406cba30
namespace f4m_1406cba30 {
extern "C" void* DAT_142cf2de8;
extern "C" void* DAT_142bb9860;
extern "C" uint32_t DAT_145a05138;
extern "C" void* DAT_145a05130;
extern "C" void FUN_142936bcc(void* self);

extern "C" void* FUN_1406cba30()
{
    uint32_t flags = DAT_145a05138;
    if ((flags & 1) == 0) {
        DAT_145a05138 = flags | 1;
        DAT_145a05130 = &DAT_142cf2de8;
        FUN_142936bcc(&DAT_142bb9860);
    }
    return &DAT_145a05130;
}
}   // namespace f4m_1406cba30

// @f4 0x1406cba70
namespace f4m_1406cba70 {
class BSFixedString;
extern BSFixedString DAT_145a030d0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes> {
public:
    virtual const BSFixedString& FUN_1406cba70() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::FUN_1406cba70() const
{
    return DAT_145a030d0;
}
}   // namespace f4m_1406cba70

// @f4 0x1406cba80
namespace f4m_1406cba80 {
class BSFixedString;
extern BSFixedString DAT_145a030d8;

class BGSProcedureDialogueActivateExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406cba80() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::FUN_1406cba80() const
{
    return DAT_145a030d8;
}
}   // namespace f4m_1406cba80

// @f4 0x1406cba90
namespace f4m_1406cba90 {
// src: reasoned name

extern unsigned char DAT_145a030d0[];

void* FUN_1406cba90()
{
    return DAT_145a030d0;
}
}   // namespace f4m_1406cba90

// @f4 0x1406cbaa0
namespace f4m_1406cbaa0 {
extern int DAT_145a05118;
extern unsigned char DAT_145a05110[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb9880();

void* FUN_1406cbaa0()
{
    if ((DAT_145a05118 & 1) == 0)
    {
        DAT_145a05118 = DAT_145a05118 | 1;
        FUN_141b41d40(DAT_145a05110, "Location");
        FUN_142936bcc(FUN_142bb9880);
    }
    return DAT_145a05110;
}
}   // namespace f4m_1406cbaa0

// @f4 0x1406cbb70
namespace f4m_1406cbb70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406cbb70(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cbb70

// @f4 0x1406cbbc0
namespace f4m_1406cbbc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406cbbc0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406cbbc0

// @f4 0x1406cbc10
namespace f4m_1406cbc10 {
// src: RTTI .?AVBGSProcedureEat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEat {
public:
    virtual uint32_t FUN_1406cbc10();  // vtable slot 17
    virtual bool FUN_1406cd230();  // vtable slot 21
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureEat::FUN_1406cbc10()
{
    return 2;
}
}   // namespace f4m_1406cbc10

// @f4 0x1406cbdf0
namespace f4m_1406cbdf0 {
class BGSProcedureEat; // src: RTTI
class IProcedure;      // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureEat, IProcedure>          ProcedureEatCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" const char    DAT_142cf0d10[];
extern "C" BSFixedString DAT_145a030e0;
extern "C" uint64_t      DAT_145a05190;
extern "C" uint32_t      DAT_145a05198;
extern "C" void          DAT_142bb9a30();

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

void RegisterProcedureEatFactory() // src: RTTI
{
    DAT_145a030e0.Assign( DAT_142cf0d10 );

    if ( ( DAT_145a05198 & 1 ) == 0 )
    {
        DAT_145a05198 |= 1;
        void* self = new ( &DAT_145a05190 )
            AutoRegisterFactory<ProcedureEatCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a030e0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a030e0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05190 ) AutoRegisterCreator<BGSProcedureEat, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bb9a30 );
    }
}
}   // namespace f4m_1406cbdf0

// @f4 0x1406cbf20
namespace f4m_1406cbf20 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};
extern void* DAT_142c49808[];

void FUN_1406cbf20(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406cbf20

// @f4 0x1406cbf40
namespace f4m_1406cbf40 {
struct Container
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

void FUN_140e358c0(void* item, Container* container, int index, bool flag);
void FUN_140e73b90(void* item, int index);

void FUN_1406cbf40(void* object, Container* const& containerRef)
{
    Container* container = containerRef;
    void* item = container->unknown300;
    if (item != NULL)
    {
        FUN_140e358c0(item, container, 0, true);
        FUN_140e73b90(item, 0);
    }
}
}   // namespace f4m_1406cbf40

// @f4 0x1406cbf80
namespace f4m_1406cbf80 {
void FUN_1406cbf80(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_1406cbf80

// @f4 0x1406cbf90
namespace f4m_1406cbf90 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
};



void FUN_1406cbf90(Object* apThis, unsigned char auiArg1)
{
	apThis->u14 = 0;
	apThis->u15 = (unsigned char)auiArg1;
	apThis->u8 = 0;
	apThis->u10 = 0xf;
}
}   // namespace f4m_1406cbf90

// @f4 0x1406cbfb0
namespace f4m_1406cbfb0 {
int32_t FUN_140db8920(void *object);
void FUN_1406cc180(void *object, void *input);
void FUN_1407170e0(void *input);

void FUN_1406cbfb0(void *object, void *input) {
  void *root = *static_cast<void **>(input);
  void *nested = *static_cast<void **>(root);
  int32_t status = FUN_140db8920(nested);
  switch (status) {
  case 0:
  case 1:
    FUN_1406cc180(object, input);
    break;
  case 2:
  case 3:
    FUN_1407170e0(input);
    break;
  default:
    break;
  }
}
}   // namespace f4m_1406cbfb0
