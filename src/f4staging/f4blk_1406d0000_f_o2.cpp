// src/f4staging/f4blk_1406d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1406df080
namespace f4m_1406df080 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406df080(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406df080

// @f4 0x1406df0b0
namespace f4m_1406df0b0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406df0b0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406df0b0

// @f4 0x1406df700
namespace f4m_1406df700 {
// A string as the registry keys it (a pointer to pooled text).
struct DF700Name {
    void* data;
};

// An object made by a factory (deleted through its virtual destructor).
class DF700Object {
public:
    virtual ~DF700Object();
};

// A factory filed in the registry: slot 1 makes an object.
class DF700Factory {
public:
    virtual void Unk00();
    virtual DF700Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct DF700Entry {
    const void* key;            // 00
    DF700Factory* factory;      // 08
    DF700Entry* next;           // 10
};

// The factory registry.
struct DF700Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    DF700Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    DF700Entry* entries;         // 1820
};

extern DF700Name DAT_145a03130;   // the first registered type name
extern DF700Name DAT_145a03138;   // the second registered type name

DF700Registry* FUN_140012080();                                        // the factory registry
void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline DF700Entry* DF700Find(DF700Registry* registry, const DF700Name& key)
{
    DF700Entry* found = NULL;
    uint32_t hash;
    FUN_141b10830(&hash, key.data, 0);
    DF700Entry* entries = registry->entries;
    if (entries) {
        DF700Entry* entry = &entries[hash & (registry->capacity - 1)];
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
__forceinline DF700Object* DF700Make(DF700Registry* registry, const DF700Name& name)
{
    DF700Object* object = NULL;
    DF700Entry* entry = DF700Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (touches two registered types; the real name is not known yet).
// Makes and at once deletes one object of each of the two registered types.
void UnitTestBGSProcedureFollow()
{
    delete DF700Make(FUN_140012080(), DAT_145a03130);
    delete DF700Make(FUN_140012080(), DAT_145a03138);
}
}   // namespace f4m_1406df700

// @f4 0x1406df840
namespace f4m_1406df840 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406df840(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406df840

// @f4 0x1406df8c0
namespace f4m_1406df8c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406df8c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406df8c0

// @f4 0x1406df9b0
namespace f4m_1406df9b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406df9b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406df9b0

// @f4 0x1406df9d0
namespace f4m_1406df9d0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406df9d0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406df9d0

// @f4 0x1406dfa20
namespace f4m_1406dfa20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406dfa20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406dfa20

// @f4 0x1406dfa70
namespace f4m_1406dfa70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406dfa70(ManagedObject* const& object)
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
}   // namespace f4m_1406dfa70

// @f4 0x1406dfaf0
namespace f4m_1406dfaf0 {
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
int FUN_1406dfaf0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406dfaf0

// @f4 0x1406dfb30
namespace f4m_1406dfb30 {
void FUN_1400115b0(void* apArg1);

int FUN_1406dfb30(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406dfb30

// @f4 0x1406dfb70
namespace f4m_1406dfb70 {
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
int FUN_1406dfb70(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406dfb70

// @f4 0x1406dfc10
namespace f4m_1406dfc10 {
struct Item;

struct Container {
    uint8_t pad0[0x10];
    Item** items;
    uint8_t pad18[0x2];
    uint16_t count;
};

bool FUN_141025f90(Item* item, void* arg);
int FUN_1406e01a0(void* visitor, Item* item);

int FUN_1406dfc10(Container* self, void* visitor, void* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < self->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = self->items[i];
        if (item && FUN_141025f90(item, arg))
        {
            result = FUN_1406e01a0(visitor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_1406dfc10

// @f4 0x1406dfce0
namespace f4m_1406dfce0 {
class BGSProcedureFollow;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureFollow, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406dfce0

// @f4 0x1406dfd30
namespace f4m_1406dfd30 {
class BGSProcedureFollowTo;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureFollowTo, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406dfd30

// @f4 0x1406dfd80
namespace f4m_1406dfd80 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf5000;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406dfd80(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf5000;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406dfd80

// @f4 0x1406dfdd0
namespace f4m_1406dfdd0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf50a0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406dfdd0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf50a0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406dfdd0

// @f4 0x1406dfe30
namespace f4m_1406dfe30 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406dfe30 {
    ParamArray_1406dfe30()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406dfe30();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406dfe30 {
    ParamList_1406dfe30() { flag = false; }

    ParamArray_1406dfe30 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406dfe30  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406dfe30

// @f4 0x1406dfe80
namespace f4m_1406dfe80 {
struct ProcedureCondition;
struct ProcedureParameter;

struct ConditionList
{
    ProcedureCondition* entries;
    uint32_t count;

    ConditionList() throw();
};

struct ConditionLock
{
    uint32_t state;
    uint32_t ownerThread;

    ConditionLock() throw();
};

void FUN_141b10fd0(ConditionList* conditions) throw();
void FUN_141b10d00(ConditionLock* lock) throw();

inline ConditionList::ConditionList() throw()
{
    FUN_141b10fd0(this);
}

inline ConditionLock::ConditionLock() throw()
{
    FUN_141b10d00(this);
}

struct ProcedureConditions
{
    ConditionList list;
    ConditionLock lock;
    bool enabled;

    ProcedureConditions() throw() : enabled(false) {}
};

class BGSProcedureBase
{
public:
    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t parameterCount;
    ProcedureParameter* parameters;

    BGSProcedureBase() throw() : parameterCount(0), parameters(0) {}
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowToParamTypes[];

template <class Base, const BGSProcedureParamInfo* ParameterTypes>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() throw() {}
    BGSProcedureTyped* FUN_1406dfe80();
};

template <>
BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::FUN_1406dfe80()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace f4m_1406dfe80

// @f4 0x1406dff40
namespace f4m_1406dff40 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFollow)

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
class BGSProcedureFollow : public BGSProcedureBase
{
public:
    BGSProcedureFollow();
};

BGSProcedureFollow::BGSProcedureFollow()
{
}
}   // namespace f4m_1406dff40

// @f4 0x1406dff90
namespace f4m_1406dff90 {
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
extern "C" void FUN_141b10d00(BSTArrayBase* apBase);

struct ProcedureParamsArray
{
    BSTArrayHeapAllocator kAlloc;
    BSTArrayBase kBase;

    ProcedureParamsArray()
    {
        FUN_141b10fd0(&kAlloc);
        FUN_141b10d00(&kBase);
    }
};

struct ProcedureSub28
{
    uint32_t uiField28;
    void* pField30;
    ProcedureSub28() : uiField28(0), pField30(nullptr) {}
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : bFlag20(false) {}
    virtual ~BGSProcedureBase();

    ProcedureParamsArray kParams;
    bool bFlag20;
    uint32_t uiUnk24;
    ProcedureSub28 kSub28;
};

class BGSProcedureFollowTo : public BGSProcedureBase
{
public:
    BGSProcedureFollowTo();
    virtual ~BGSProcedureFollowTo();

    bool bProtectLeader;
};

// src: PC_PDB_2019 0x1406dff90
BGSProcedureFollowTo::BGSProcedureFollowTo()
    : bProtectLeader(false)
{
}
}   // namespace f4m_1406dff90
