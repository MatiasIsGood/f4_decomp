// src/f4staging/f4blk_1406c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1406c1060
namespace f4m_1406c1060 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c1060(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c1060

// @f4 0x1406c1110
namespace f4m_1406c1110 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406c1110(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406c1110

// @f4 0x1406c1130
namespace f4m_1406c1130 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406c1130(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406c1130

// @f4 0x1406c1180
namespace f4m_1406c1180 {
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

bool FUN_1406c1180(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c1180

// @f4 0x1406c11d0
namespace f4m_1406c11d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406c11d0(ManagedObject* const& object)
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
}   // namespace f4m_1406c11d0

// @f4 0x1406c1250
namespace f4m_1406c1250 {
class TESForm;
class FormEntryArray;

struct FormEntry1406c1250 {
    TESForm* form;
};

struct FormTypeCollector1406c1250 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1406c1250* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406c1250(FormTypeCollector1406c1250* collector, const FormEntry1406c1250& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406c1250

// @f4 0x1406c1290
namespace f4m_1406c1290 {
void FUN_1400115b0(void* apArg1);

int FUN_1406c1290(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406c1290

// @f4 0x1406c12d0
namespace f4m_1406c12d0 {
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
int FUN_1406c12d0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406c12d0

// @f4 0x1406c1340
namespace f4m_1406c1340 {
// The constructor of the creator that registers BGSProcedureDone with the procedure factory manager under its
// name (class names from RTTI).

class BSFixedString;
class IProcedure;
class BGSProcedureDone;

template <class Derived, class Base>
struct BSTDerivedCreator  // src: RTTI
{
    virtual Base* Create() const;
};

class CreatorTable
{
public:
    void FUN_140012820(const BSFixedString& name, const void* const& creator);  // inserts name -> creator
};

template <class Key, class Base, int Size>
class BSTCreateFactoryManager  // src: RTTI
{
public:
    void* unknown000;
    CreatorTable creators;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;

ProcedureFactoryManager* FUN_140012080();  // the manager singleton

template <class Creator, class Manager>
class AutoRegisterFactory : public Creator  // src: RTTI
{
public:
    AutoRegisterFactory(const BSFixedString& name)
    {
        FUN_140012080()->creators.FUN_140012820(name, this);
    }
};

template <class Derived, class Manager>
struct AutoRegisterCreator  // src: RTTI (a struct)
    : public AutoRegisterFactory<BSTDerivedCreator<Derived, IProcedure>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& name);
};

template <>
AutoRegisterCreator<BGSProcedureDone, ProcedureFactoryManager>::AutoRegisterCreator(const BSFixedString& name)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDone, IProcedure>, ProcedureFactoryManager>(name)
{
}
}   // namespace f4m_1406c1340

// @f4 0x1406c1390
namespace f4m_1406c1390 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1b50;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406c1390(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1b50;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406c1390

// @f4 0x1406c13e0
namespace f4m_1406c13e0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureDoneParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406c13e0 {
    ParamArray_1406c13e0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406c13e0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406c13e0 {
    ParamList_1406c13e0() { flag = false; }

    ParamArray_1406c13e0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406c13e0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406c13e0

// @f4 0x1406c1470
namespace f4m_1406c1470 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureDone)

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
class BGSProcedureDone : public BGSProcedureBase
{
public:
    BGSProcedureDone();
};

BGSProcedureDone::BGSProcedureDone()
{
}
}   // namespace f4m_1406c1470

// @f4 0x1406c1580
namespace f4m_1406c1580 {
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
//   AutoRegisterCreator<BGSProcedureDone, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureDone_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406c1580

// @f4 0x1406c15d0
namespace f4m_1406c15d0 {
struct ProcedureCreator
{
    const void* dispatch;

    ProcedureCreator* FUN_1406c15d0(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c49d38[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

ProcedureCreator* ProcedureCreator::FUN_1406c15d0(uint32_t flags)
{
    dispatch = DAT_142c49d38;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406c15d0

// @f4 0x1406c1620
namespace f4m_1406c1620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406c1620(void* apArg1, int apArg2)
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
}   // namespace f4m_1406c1620

// @f4 0x1406c1680
namespace f4m_1406c1680 {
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
//   BSTDerivedCreator<BGSProcedureDone, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureDone_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406c1680

// @f4 0x1406c16d0
namespace f4m_1406c16d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureDone, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureDone
{
public:
	virtual ~BGSProcedureDone() { FUN_140010cf0(this); }

	void* FUN_1406c16d0(unsigned int flags);
};

void* BGSProcedureDone::FUN_1406c16d0(unsigned int flags)
{
	this->BGSProcedureDone::~BGSProcedureDone();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406c16d0

// @f4 0x1406c1740
namespace f4m_1406c1740 {
class BSFixedString;
class FactoryManager_1406c1740;

class FactoryCreator_1406c1740
{
public:
    virtual ~FactoryCreator_1406c1740();
    virtual void* Create();
};

FactoryManager_1406c1740* FUN_1406bf130();
FactoryCreator_1406c1740* FUN_1406beae0(FactoryManager_1406c1740* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1406c1740(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1406c1740* creator = FUN_1406beae0(FUN_1406bf130(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1406c1740

// @f4 0x1406c1820
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406c1820 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406c1820(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406c1820
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c1840
namespace f4m_1406c1840 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_142cf1790[];

uint8_t FUN_1406c1840(const void*, uint32_t index)
{
    return DAT_142cf1790[index].type;
}
}   // namespace f4m_1406c1840

// @f4 0x1406c1860
namespace f4m_1406c1860 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo DAT_142cf1790[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* FUN_1406c1860(const void* object, uint32_t index)
{
    return DAT_142cf1790[index].name;
}
}   // namespace f4m_1406c1860

// @f4 0x1406c1880
namespace f4m_1406c1880 {
// One 24-byte table row; only its first field is read here.  src: reasoned name
struct TableEntry {
    const void* value;
    char unknown008[0x10];
};

extern const TableEntry DAT_142cf1798[];
struct Context;

// Looks the row up by index.
const void* FUN_1406c1880(Context* context, uint32_t index)
{
    return DAT_142cf1798[index].value;
}
}   // namespace f4m_1406c1880

// @f4 0x1406c18a0
namespace f4m_1406c18a0 {
// FUN_1406c18a0: calls virtual function 1 of the object in entry a_index of the table DAT_142cf1798.
// src: reasoned (name unknown)
class Inner_1406c18a0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406c18a0 {
    Inner_1406c18a0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406c18a0 DAT_142cf1798[];

struct Object_1406c18a0 {
    uint64_t unk00;  // 00

    void FUN_1406c18a0(uint32_t a_index);
};

void Object_1406c18a0::FUN_1406c18a0(uint32_t a_index)
{
    DAT_142cf1798[a_index].object->Unk01();
}
}   // namespace f4m_1406c18a0

// @f4 0x1406c18c0
namespace f4m_1406c18c0 {
class BSFixedString;
extern BSFixedString DAT_1458cd128;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureDoneParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes> {
public:
    virtual const BSFixedString& FUN_1406c18c0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::FUN_1406c18c0() const
{
    return DAT_1458cd128;
}
}   // namespace f4m_1406c18c0

// @f4 0x1406c18d0
namespace f4m_1406c18d0 {
// src: reasoned name

extern unsigned char DAT_1458cd128[];

void* FUN_1406c18d0()
{
    return DAT_1458cd128;
}
}   // namespace f4m_1406c18d0

// @f4 0x1406c18e0
namespace f4m_1406c18e0 {
struct Node_1406c18e0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char value;
};
struct Record_1406c18e0
{
    Node_1406c18e0* target;
};
void FUN_1406c18e0(Record_1406c18e0* record, unsigned char value)
{
    record->target->value = value;
}
}   // namespace f4m_1406c18e0

// @f4 0x1406c18f0
namespace f4m_1406c18f0 {
// An object with a byte flag at 0x30.  src: reasoned from the field write
struct Target
{
    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
    uint64_t unk28;   // 28
    uint8_t flag30;   // 30
};

void FUN_1406c18f0(Target* target, uint8_t value)
{
    target->flag30 = value;
}
}   // namespace f4m_1406c18f0

// @f4 0x1406c1900
namespace f4m_1406c1900 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1406c1900 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1406c1900(PointerArray_1406c1900* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1406c1900

// @f4 0x1406c1a50
namespace f4m_1406c1a50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c1a50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c1a50

// @f4 0x1406c1aa0
namespace f4m_1406c1aa0 {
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

bool FUN_1406c1aa0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c1aa0

// @f4 0x1406c1b00
namespace f4m_1406c1b00 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406c1b00(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406c1b00

// @f4 0x1406c1b30
namespace f4m_1406c1b30 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406c1b30(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406c1b30

// @f4 0x1406c1b50
namespace f4m_1406c1b50 {
// src: RTTI .?AVBGSProcedureAcquire@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureAcquire {
public:
    virtual uint32_t FUN_1406c1b50();  // vtable slot 17
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureAcquire::FUN_1406c1b50()
{
    return 5;
}
}   // namespace f4m_1406c1b50

// @f4 0x1406c1d80
namespace f4m_1406c1d80 {
class DispatchInterface1406c1d80_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140717100(uint64_t);
uint64_t FUN_1406c1f20(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1406c1d80(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    reinterpret_cast<DispatchInterface1406c1d80_1c*>(arg1)->Invoke();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    if (!(value4 == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + 0x300);
        if (!(value7 == 0)) {
            return FUN_1406c1f20(arg1, arg2, value6);
        }
        return value5;
    }
    const uint64_t callResult2 = FUN_140717100(arg2);
    return callResult2;
}
}   // namespace f4m_1406c1d80

// @f4 0x1406c1df0
namespace f4m_1406c1df0 {
class BGSProcedureAcquire;
class IProcedure;

class BSFixedString {
public:
    uint64_t data;

    void Assign(const char* text);
};

template <class Derived, class Base>
struct BSTDerivedCreator {};

struct ProcedureFactoryTable;

extern "C" BSFixedString* FUN_141b41d40(BSFixedString* outStr, const char* text);
extern "C" void FUN_141b41fc0(BSFixedString* dst, const BSFixedString* src);
extern "C" void FUN_141b41e60(BSFixedString* str);
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" bool FUN_140010200(
    ProcedureFactoryTable* table,
    void* entries,
    uint32_t hash,
    const BSFixedString* key,
    void* const* value,
    bool* existingOut);
extern "C" void FUN_140012400(ProcedureFactoryTable* table);
extern "C" int FUN_142936bcc(void (*func)());

inline void BSFixedString::Assign(const char* text) {
    BSFixedString temp;
    FUN_141b41fc0(this, FUN_141b41d40(&temp, text));
    FUN_141b41e60(&temp);
}

struct ProcedureFactoryTable {
    uint8_t headerBytes[0x1818];
    void* entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager {
public:
    uint64_t headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureAcquire, IProcedure> ProcedureAcquireCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a030a0;
extern "C" uint64_t DAT_145a04fe0;
extern "C" uint32_t DAT_145a04fe8;
extern "C" void DAT_142bb9380();

// AutoRegisterFactory / AutoRegisterCreator  // src: RTTI
template <class Creator, class FactoryManager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager> {
public:
    AutoRegisterCreator() {}
};

// RegisterProcedureAcquireFactory  // src: RTTI
void RegisterProcedureAcquireFactory() {
    DAT_145a030a0.Assign("Acquire");

    if ((DAT_145a04fe8 & 1) == 0) {
        DAT_145a04fe8 |= 1;
        void* self = new (&DAT_145a04fe0) AutoRegisterFactory<ProcedureAcquireCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t crc;
        FUN_141b10830(&crc, DAT_145a030a0.data, 0);
        uint32_t hash = crc;
        bool existing;
        while (!FUN_140010200(table, table->entries, hash, &DAT_145a030a0, &self, &existing)) {
            FUN_140012400(table);
        }
        new (&DAT_145a04fe0) AutoRegisterCreator<BGSProcedureAcquire, ProcedureFactoryManager>();
        FUN_142936bcc(&DAT_142bb9380);
    }
}
}   // namespace f4m_1406c1df0
