// src/f4staging/f4blk_140700000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140701000
namespace f4m_140701000 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140701000(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140701000

// @f4 0x140701030
namespace f4m_140701030 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140701030(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140701030

// @f4 0x140701050
namespace f4m_140701050 {
// An object made by a factory (deleted through its virtual destructor).
class D1050Object {
public:
    virtual ~D1050Object();
};

// A factory filed in the registry: slot 1 makes an object.
class D1050Factory {
public:
    virtual void Unk00();
    virtual D1050Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct D1050Entry {
    const void* key;            // 00
    D1050Factory* factory;      // 08
    D1050Entry* next;           // 10
};

// The factory registry.
struct D1050Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    D1050Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    D1050Entry* entries;         // 1820
};

extern void* DAT_145a031e8;   // the first registered type name (pooled text)
extern void* DAT_145a031f0;   // the second registered type name (pooled text)

D1050Registry* FUN_140012080();                                        // the factory registry
void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline D1050Entry* D1050Find(D1050Registry* registry, void* const& key)
{
    D1050Entry* found = NULL;
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    D1050Entry* entries = registry->entries;
    if (entries) {
        D1050Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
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
__forceinline D1050Object* D1050Make(D1050Registry* registry, void* const& name)
{
    D1050Object* object = NULL;
    D1050Entry* entry = D1050Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (touches two registered types; the real name is not known yet).
// Makes and at once deletes one object of each of the two registered types.
void UnitTestBGSProcedureSitSleep()
{
    delete D1050Make(FUN_140012080(), DAT_145a031e8);
    delete D1050Make(FUN_140012080(), DAT_145a031f0);
}
}   // namespace f4m_140701050

// @f4 0x140701190
namespace f4m_140701190 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140701190(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140701190

// @f4 0x140701210
namespace f4m_140701210 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140701210(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140701210

// @f4 0x1407012c0
namespace f4m_1407012c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407012c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407012c0

// @f4 0x1407012e0
namespace f4m_1407012e0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407012e0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407012e0

// @f4 0x140701330
namespace f4m_140701330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140701330(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140701330

// @f4 0x140701380
namespace f4m_140701380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140701380(ManagedObject* const& object)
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
}   // namespace f4m_140701380

// @f4 0x140701440
namespace f4m_140701440 {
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
int FUN_140701440(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140701440

// @f4 0x140701480
namespace f4m_140701480 {
void FUN_1400115b0(void* apArg1);

int FUN_140701480(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140701480

// @f4 0x1407014c0
namespace f4m_1407014c0 {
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
int FUN_1407014c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1407014c0

// @f4 0x1407014f0
namespace f4m_1407014f0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_1407014f0(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_1407014f0

// @f4 0x140701530
namespace f4m_140701530 {
class BGSProcedureSit;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSit, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_140701530

// @f4 0x140701580
namespace f4m_140701580 {
class BGSProcedureSleep;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSleep, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_140701580

// @f4 0x1407015d0
namespace f4m_1407015d0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf9048;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1407015d0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf9048;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1407015d0

// @f4 0x140701620
namespace f4m_140701620 {
struct FixedString;
struct ProcedureFactoryTable;
struct SleepProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* DAT_142cf90a8[];

ProcedureFactoryManager* FUN_140012080();
void FUN_140012820(ProcedureFactoryTable* table, const FixedString& name,
                   SleepProcedureCreator* const& creator);

struct SleepProcedureCreator
{
    const void* dispatch;
    SleepProcedureCreator* FUN_140701620(const FixedString& name);
};

SleepProcedureCreator* SleepProcedureCreator::FUN_140701620(const FixedString& name)
{
    dispatch = DAT_142cf90a8;
    SleepProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = FUN_140012080();
    FUN_140012820(manager->Table(), name, creator);
    return this;
}
}   // namespace f4m_140701620

// @f4 0x140701670
namespace f4m_140701670 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureSitParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_140701670 {
    ParamArray_140701670()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_140701670();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_140701670 {
    ParamList_140701670() { flag = false; }

    ParamArray_140701670 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_140701670  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::BGSProcedureTyped();
}   // namespace f4m_140701670

// @f4 0x1407016c0
namespace f4m_1407016c0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureSleepParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1407016c0 {
    ParamArray_1407016c0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1407016c0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1407016c0 {
    ParamList_1407016c0() { flag = false; }

    ParamArray_1407016c0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1407016c0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1407016c0

// @f4 0x140701760
namespace f4m_140701760 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSit)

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
class BGSProcedureSit : public BGSProcedureBase
{
public:
    BGSProcedureSit();
};

BGSProcedureSit::BGSProcedureSit()
{
}
}   // namespace f4m_140701760

// @f4 0x1407017b0
namespace f4m_1407017b0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSleep)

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
class BGSProcedureSleep : public BGSProcedureBase
{
public:
    BGSProcedureSleep();
};

BGSProcedureSleep::BGSProcedureSleep()
{
}
}   // namespace f4m_1407017b0

// @f4 0x1407018e0
namespace f4m_1407018e0 {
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
//   AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureSit_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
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
}   // namespace f4m_1407018e0

// @f4 0x140701930
namespace f4m_140701930 {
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
void* FUN_140701930(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140701930

// @f4 0x140701980
namespace f4m_140701980 {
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
void* FUN_140701980(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140701980

// @f4 0x1407019d0
namespace f4m_1407019d0 {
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
void* FUN_1407019d0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407019d0

// @f4 0x140701a20
namespace f4m_140701a20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140701a20(void* apArg1, int apArg2)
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
}   // namespace f4m_140701a20

// @f4 0x140701a80
namespace f4m_140701a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140701a80(void* apArg1, int apArg2)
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
}   // namespace f4m_140701a80

// @f4 0x140701ae0
namespace f4m_140701ae0 {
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
void* FUN_140701ae0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140701ae0

// @f4 0x140701b30
namespace f4m_140701b30 {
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
//   BSTDerivedCreator<BGSProcedureSit, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSit_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140701b30

// @f4 0x140701b80
namespace f4m_140701b80 {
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
//   BSTDerivedCreator<BGSProcedureSleep, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSleep_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140701b80

// @f4 0x140701bd0
namespace f4m_140701bd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureSit, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSit
{
public:
	virtual ~BGSProcedureSit() { FUN_140010cf0(this); }

	void* FUN_140701bd0(unsigned int flags);
};

void* BGSProcedureSit::FUN_140701bd0(unsigned int flags)
{
	this->BGSProcedureSit::~BGSProcedureSit();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140701bd0

// @f4 0x140701c30
namespace f4m_140701c30 {
extern "C" void FUN_140700050(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142cf8fd8;
extern "C" void* DAT_142c49808;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct RefCounted_140701c30 {
    void (__fastcall **vtable)(RefCounted_140701c30*, uint32_t);
    volatile long refCount;
};

struct BGSProcedureSitSleepExecState_140701c30 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_140701c30* ref18;
};

extern "C" BGSProcedureSitSleepExecState_140701c30* FUN_140701c30(BGSProcedureSitSleepExecState_140701c30* self, uint32_t flags)
{
    self->vtable = &DAT_142cf8fd8;
    FUN_140700050(self);
    RefCounted_140701c30* ref = self->ref18;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0](ref, 1);
        }
    }
    self->vtable = &DAT_142c49808;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140701c30

// @f4 0x140701cc0
namespace f4m_140701cc0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureSleep, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSleep
{
public:
	virtual ~BGSProcedureSleep() { FUN_140010cf0(this); }

	void* FUN_140701cc0(unsigned int flags);
};

void* BGSProcedureSleep::FUN_140701cc0(unsigned int flags)
{
	this->BGSProcedureSleep::~BGSProcedureSleep();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140701cc0

// @f4 0x140701e70
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_140701e70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_140701e70(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_140701e70
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140701e90
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_140701e90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_140701e90(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_140701e90
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140701eb0
namespace f4m_140701eb0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x17];
};

extern Entry DAT_143740d58[];

uint8_t FUN_140701eb0(void* object, uint32_t index)
{
    return DAT_143740d58[index].unknown000;
}
}   // namespace f4m_140701eb0

// @f4 0x140701ed0
namespace f4m_140701ed0 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143740d70[];

unsigned char FUN_140701ed0(void* apThis, unsigned int auiIndex)
{
	return DAT_143740d70[auiIndex].ucValue;
}
}   // namespace f4m_140701ed0

// @f4 0x140701ef0
namespace f4m_140701ef0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_143740d48[];

const char* FUN_140701ef0(const void*, uint32_t index)
{
    return DAT_143740d48[index].name;
}
}   // namespace f4m_140701ef0

// @f4 0x140701f10
namespace f4m_140701f10 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo DAT_143740d60[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* FUN_140701f10(const void* object, uint32_t index)
{
    return DAT_143740d60[index].name;
}
}   // namespace f4m_140701f10

// @f4 0x140701f30
namespace f4m_140701f30 {
extern "C" {
    extern void* DAT_143740d50[];
}

extern "C" void* FUN_140701f30(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143740d50[index];
}
}   // namespace f4m_140701f30

// @f4 0x140701f50
namespace f4m_140701f50 {
extern "C" {
    extern void* DAT_143740d68[];
}

extern "C" void* FUN_140701f50(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143740d68[index];
}
}   // namespace f4m_140701f50

// @f4 0x140701f70
namespace f4m_140701f70 {
// FUN_140701f70: calls virtual function 1 of the object in entry a_index of the table DAT_143740d50.
// src: reasoned (name unknown)
class Inner_140701f70 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140701f70 {
    Inner_140701f70* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140701f70 DAT_143740d50[];

struct Object_140701f70 {
    uint64_t unk00;  // 00

    void FUN_140701f70(uint32_t a_index);
};

void Object_140701f70::FUN_140701f70(uint32_t a_index)
{
    DAT_143740d50[a_index].object->Unk01();
}
}   // namespace f4m_140701f70

// @f4 0x140701f90
namespace f4m_140701f90 {
// FUN_140701f90: calls virtual function 1 of the object in entry a_index of the table DAT_143740d68.
// src: reasoned (name unknown)
class Inner_140701f90 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140701f90 {
    Inner_140701f90* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140701f90 DAT_143740d68[];

struct Object_140701f90 {
    uint64_t unk00;  // 00

    void FUN_140701f90(uint32_t a_index);
};

void Object_140701f90::FUN_140701f90(uint32_t a_index)
{
    DAT_143740d68[a_index].object->Unk01();
}
}   // namespace f4m_140701f90

// @f4 0x140701fb0
namespace f4m_140701fb0 {
class BSFixedString;
extern BSFixedString DAT_145a031e8;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSitParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes> {
public:
    virtual const BSFixedString& FUN_140701fb0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::FUN_140701fb0() const
{
    return DAT_145a031e8;
}
}   // namespace f4m_140701fb0

// @f4 0x140701fc0
namespace f4m_140701fc0 {
class BSFixedString;
extern BSFixedString DAT_145a031f0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSleepParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes> {
public:
    virtual const BSFixedString& FUN_140701fc0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::FUN_140701fc0() const
{
    return DAT_145a031f0;
}
}   // namespace f4m_140701fc0

// @f4 0x140701fd0
namespace f4m_140701fd0 {
class BSFixedString;
extern BSFixedString DAT_145a031f8;

class BGSProcedureSitSleepExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_140701fd0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::FUN_140701fd0() const
{
    return DAT_145a031f8;
}
}   // namespace f4m_140701fd0

// @f4 0x140701fe0
namespace f4m_140701fe0 {
// src: reasoned name

extern unsigned char DAT_145a031e8[];

void* FUN_140701fe0()
{
    return DAT_145a031e8;
}
}   // namespace f4m_140701fe0

// @f4 0x140701ff0
namespace f4m_140701ff0 {
// src: reasoned name

extern unsigned char DAT_145a031f0[];

void* FUN_140701ff0()
{
    return DAT_145a031f0;
}
}   // namespace f4m_140701ff0
