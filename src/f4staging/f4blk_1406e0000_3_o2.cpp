// src/f4staging/f4blk_1406e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1406e3010
namespace f4m_1406e3010 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406e3010 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406e3010 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406e3010* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1406e3010* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1406e3010(void* context, Entry1406e3010** item)
{
    EntryManager1406e3010* manager = DAT_1438ccfd0;
    Entry1406e3010* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406e3010

// @f4 0x1406e3060
namespace f4m_1406e3060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e3060(ManagedObject* const& object)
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
}   // namespace f4m_1406e3060

// @f4 0x1406e30e0
namespace f4m_1406e30e0 {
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
int FUN_1406e30e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e30e0

// @f4 0x1406e3120
namespace f4m_1406e3120 {
void FUN_1400115b0(void* apArg1);

int FUN_1406e3120(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406e3120

// @f4 0x1406e3190
namespace f4m_1406e3190 {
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
int FUN_1406e3190(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e3190

// @f4 0x1406e31c0
namespace f4m_1406e31c0 {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t FUN_1406a23e0(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t FUN_1406e31c0(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1406e31c0(Context* context)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = context->visitor->FUN_1406a23e0(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1406e31c0

// @f4 0x1406e3240
namespace f4m_1406e3240 {
enum ForEachResult_1406e93f0
{
    kStop_1406e93f0 = 0,
    kContinue_1406e93f0 = 1
};

class BSReadWriteLock_1406e93f0
{
public:
    void FUN_141b10930() throw();   // LockForRead
    void FUN_141b10bf0() throw();   // UnlockRead
};

class BSAutoReadLock_1406e93f0
{
public:
    BSAutoReadLock_1406e93f0(BSReadWriteLock_1406e93f0* apLock) : pLock(apLock) { pLock->FUN_141b10930(); }
    ~BSAutoReadLock_1406e93f0() { if (pLock) pLock->FUN_141b10bf0(); }
    BSReadWriteLock_1406e93f0* pLock;
};

class Actor_1406e93f0;
class ActorKnowledge_1406e93f0;

struct KnowledgePtr_1406e93f0
{
    ActorKnowledge_1406e93f0* m_pObject;
};

struct FindActorToWarn_1406e93f0
{
    Actor_1406e93f0* pActor;
    Actor_1406e93f0* pActorToWarn;
    bool bNeedToRepeat;
    ForEachResult_1406e93f0 FUN_1406a23e0(unsigned int aeHandle, const KnowledgePtr_1406e93f0& aspKnowledge) throw();   // operator()
};

struct KnowledgeEntry_1406e93f0
{
    unsigned int uiHandle;
    KnowledgePtr_1406e93f0 spKnowledge;
};

struct KnowledgeIter_1406e93f0
{
    KnowledgeEntry_1406e93f0* p;
    KnowledgeIter_1406e93f0(KnowledgeEntry_1406e93f0* ap) : p(ap) {}
    bool operator!=(const KnowledgeIter_1406e93f0& o) const { return p != o.p; }
    void operator++() { ++p; }
    KnowledgeEntry_1406e93f0* operator->() const { return p; }
};

struct KnowledgeArray_1406e93f0
{
    KnowledgeEntry_1406e93f0* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;

    KnowledgeIter_1406e93f0 begin() { return KnowledgeIter_1406e93f0(size == 0 ? 0 : data); }
    KnowledgeIter_1406e93f0 end() { return KnowledgeIter_1406e93f0(size == 0 ? 0 : data + size); }
};

class AIProcess_1406e93f0;

BSReadWriteLock_1406e93f0* FUN_140e4ba40() throw();
KnowledgeArray_1406e93f0* FUN_140e4ba60(AIProcess_1406e93f0* apProcess) throw();

class AIProcess_1406e93f0
{
public:
    void FUN_1406e3240(FindActorToWarn_1406e93f0& arFunctor);   // ForEachActorKnowledge<LockUtils::FindActorToWarn>

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
};

// addr: 0x1406e93f0
// src: reasoned from PC_PDB_2019 0x1406e93f0 (AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>)
void AIProcess_1406e93f0::FUN_1406e3240(FindActorToWarn_1406e93f0& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock_1406e93f0 lock(FUN_140e4ba40());
        KnowledgeArray_1406e93f0* pKnowledge = FUN_140e4ba60(this);
        KnowledgeIter_1406e93f0 it = pKnowledge->begin();
        KnowledgeIter_1406e93f0 last = pKnowledge->end();
        for (; it != last; ++it)
        {
            if (arFunctor.FUN_1406a23e0(it->uiHandle, it->spKnowledge) != kContinue_1406e93f0)
                break;
        }
    }
}
}   // namespace f4m_1406e3240

// @f4 0x1406e32e0
namespace f4m_1406e32e0 {
struct Obj
{
    uint8_t m_auGap00[0x10];
    void*   m_pField10;
};

struct A2
{
    Obj* m_pObj;
};

extern "C" void* FUN_1406c09e0(void* c, uint32_t index, void* fallback, void* a4);

void* FUN_1406e32e0(void* a1, A2* a2, uint32_t a3, void* a4)
{
    void* fb = a2->m_pObj->m_pField10;
    void* r = FUN_1406c09e0((char*)a1 + 8, a3, fb, a4);
    if (r)
        return *(void**)((char*)r + 0x10);
    return a4;
}
}   // namespace f4m_1406e32e0

// @f4 0x1406e3320
namespace f4m_1406e3320 {
class BGSProcedureGuard;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureGuard, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406e3320

// @f4 0x1406e3370
namespace f4m_1406e3370 {
class BGSProcedureGuardArea;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureGuardArea, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406e3370

// @f4 0x1406e33c0
namespace f4m_1406e33c0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf5c18;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406e33c0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf5c18;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e33c0

// @f4 0x1406e3410
namespace f4m_1406e3410 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf5c88;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406e3410(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf5c88;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e3410

// @f4 0x1406e3460
namespace f4m_1406e3460 {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes[];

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

template<class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
    BGSProcedureTyped* FUN_1406e3460();
};

template<>
BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::FUN_1406e3460()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace f4m_1406e3460

// @f4 0x1406e34b0
namespace f4m_1406e34b0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureGuardParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e34b0 {
    ParamArray_1406e34b0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406e34b0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e34b0 {
    ParamList_1406e34b0() { flag = false; }

    ParamArray_1406e34b0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e34b0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e34b0

// @f4 0x1406e3530
namespace f4m_1406e3530 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureGuard)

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
class BGSProcedureGuard : public BGSProcedureBase
{
public:
    BGSProcedureGuard();
};

BGSProcedureGuard::BGSProcedureGuard()
{
}
}   // namespace f4m_1406e3530

// @f4 0x1406e3580
namespace f4m_1406e3580 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureGuardArea)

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
class BGSProcedureGuardArea : public BGSProcedureBase
{
public:
    BGSProcedureGuardArea();
};

BGSProcedureGuardArea::BGSProcedureGuardArea()
{
}
}   // namespace f4m_1406e3580

// @f4 0x1406e3680
namespace f4m_1406e3680 {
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
//   AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureGuard_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e3680

// @f4 0x1406e36d0
namespace f4m_1406e36d0 {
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
void* FUN_1406e36d0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e36d0

// @f4 0x1406e3720
namespace f4m_1406e3720 {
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
void* FUN_1406e3720(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e3720

// @f4 0x1406e3770
namespace f4m_1406e3770 {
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
void* FUN_1406e3770(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e3770

// @f4 0x1406e37c0
namespace f4m_1406e37c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e37c0(void* apArg1, int apArg2)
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
}   // namespace f4m_1406e37c0

// @f4 0x1406e3820
namespace f4m_1406e3820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e3820(void* apArg1, int apArg2)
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
}   // namespace f4m_1406e3820

// @f4 0x1406e3880
namespace f4m_1406e3880 {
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
void* FUN_1406e3880(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e3880

// @f4 0x1406e38d0
namespace f4m_1406e38d0 {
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
//   BSTDerivedCreator<BGSProcedureGuard, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureGuard_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e38d0

// @f4 0x1406e3920
namespace f4m_1406e3920 {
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
//   BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureGuardArea_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e3920

// @f4 0x1406e3970
namespace f4m_1406e3970 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureGuard, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureGuard
{
public:
	virtual ~BGSProcedureGuard() { FUN_140010cf0(this); }

	void* FUN_1406e3970(unsigned int flags);
};

void* BGSProcedureGuard::FUN_1406e3970(unsigned int flags)
{
	this->BGSProcedureGuard::~BGSProcedureGuard();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e3970

// @f4 0x1406e39d0
namespace f4m_1406e39d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureGuardArea, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureGuardArea
{
public:
	virtual ~BGSProcedureGuardArea() { FUN_140010cf0(this); }

	void* FUN_1406e39d0(unsigned int flags);
};

void* BGSProcedureGuardArea::FUN_1406e39d0(unsigned int flags)
{
	this->BGSProcedureGuardArea::~BGSProcedureGuardArea();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e39d0

// @f4 0x1406e3a30
namespace f4m_1406e3a30 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142cf5b38[];
    extern char DAT_142c49808[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_1406e2790(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_1406e3a30 {
    void* vptr;

    FUN_1406e3a30(int flag);
};

FUN_1406e3a30::FUN_1406e3a30(int flag)
{
    vptr = DAT_142cf5b38;
    FUN_1406e2790(this);
    vptr = DAT_142c49808;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1406e3a30

// @f4 0x1406e3be0
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e3be0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e3be0(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e3be0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e3c00
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e3c00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e3c00(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e3c00
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e3c20
namespace f4m_1406e3c20 {
// src: RTTI .?AVBGSProcedureGuard@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuard {
public:
    virtual uint32_t FUN_1406e1b90();  // vtable slot 17
    virtual bool FUN_1406e3c20();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureGuard::FUN_1406e3c20()
{
    return true;
}
}   // namespace f4m_1406e3c20

// @f4 0x1406e3c30
namespace f4m_1406e3c30 {
// src: RTTI .?AVBGSProcedureGuardArea@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuardArea {
public:
    virtual uint32_t FUN_1406e2030();  // vtable slot 17
    virtual bool FUN_1406e3c30();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureGuardArea::FUN_1406e3c30()
{
    return true;
}
}   // namespace f4m_1406e3c30

// @f4 0x1406e3c40
namespace f4m_1406e3c40 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373e690[];

uint8_t FUN_1406e3c40(const void*, uint32_t index)
{
    return DAT_14373e690[index].type;
}
}   // namespace f4m_1406e3c40

// @f4 0x1406e3c60
namespace f4m_1406e3c60 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373e610[];

uint8_t FUN_1406e3c60(const void*, uint32_t index)
{
    return DAT_14373e610[index].type;
}
}   // namespace f4m_1406e3c60

// @f4 0x1406e3c80
namespace f4m_1406e3c80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1406e3c80(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406e3c80

// @f4 0x1406e3c90
namespace f4m_1406e3c90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1406e3c90(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406e3c90

// @f4 0x1406e3ca0
namespace f4m_1406e3ca0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373e690[];

const char* FUN_1406e3ca0(const void*, uint32_t index)
{
    return DAT_14373e690[index].name;
}
}   // namespace f4m_1406e3ca0

// @f4 0x1406e3cc0
namespace f4m_1406e3cc0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373e610[];

const char* FUN_1406e3cc0(const void*, uint32_t index)
{
    return DAT_14373e610[index].name;
}
}   // namespace f4m_1406e3cc0

// @f4 0x1406e3ce0
namespace f4m_1406e3ce0 {
extern "C" {
    extern void* DAT_14373e698[];
}

extern "C" void* FUN_1406e3ce0(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373e698[index];
}
}   // namespace f4m_1406e3ce0

// @f4 0x1406e3d00
namespace f4m_1406e3d00 {
extern "C" {
    extern void* DAT_14373e618[];
}

extern "C" void* FUN_1406e3d00(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373e618[index];
}
}   // namespace f4m_1406e3d00

// @f4 0x1406e3d20
namespace f4m_1406e3d20 {
// FUN_1406e3d20: calls virtual function 1 of the object in entry a_index of the table DAT_14373e698.
// src: reasoned (name unknown)
class Inner_1406e3d20 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e3d20 {
    Inner_1406e3d20* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e3d20 DAT_14373e698[];

struct Object_1406e3d20 {
    uint64_t unk00;  // 00

    void FUN_1406e3d20(uint32_t a_index);
};

void Object_1406e3d20::FUN_1406e3d20(uint32_t a_index)
{
    DAT_14373e698[a_index].object->Unk01();
}
}   // namespace f4m_1406e3d20

// @f4 0x1406e3d40
namespace f4m_1406e3d40 {
// FUN_1406e3d40: calls virtual function 1 of the object in entry a_index of the table DAT_14373e618.
// src: reasoned (name unknown)
class Inner_1406e3d40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e3d40 {
    Inner_1406e3d40* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e3d40 DAT_14373e618[];

struct Object_1406e3d40 {
    uint64_t unk00;  // 00

    void FUN_1406e3d40(uint32_t a_index);
};

void Object_1406e3d40::FUN_1406e3d40(uint32_t a_index)
{
    DAT_14373e618[a_index].object->Unk01();
}
}   // namespace f4m_1406e3d40

// @f4 0x1406e3d60
namespace f4m_1406e3d60 {
class BSFixedString;
extern BSFixedString DAT_145a03158;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes> {
public:
    virtual const BSFixedString& FUN_1406e3d60() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::FUN_1406e3d60() const
{
    return DAT_145a03158;
}
}   // namespace f4m_1406e3d60

// @f4 0x1406e3d70
namespace f4m_1406e3d70 {
class BSFixedString;
extern BSFixedString DAT_145a03150;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureGuardParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes> {
public:
    virtual const BSFixedString& FUN_1406e3d70() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::FUN_1406e3d70() const
{
    return DAT_145a03150;
}
}   // namespace f4m_1406e3d70

// @f4 0x1406e3d80
namespace f4m_1406e3d80 {
class BSFixedString;
extern BSFixedString DAT_145a03160;

class BGSProcedureGuardExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406e3d80() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>::FUN_1406e3d80() const
{
    return DAT_145a03160;
}
}   // namespace f4m_1406e3d80

// @f4 0x1406e3d90
namespace f4m_1406e3d90 {
// src: reasoned name

extern unsigned char DAT_145a03158[];

void* FUN_1406e3d90()
{
    return DAT_145a03158;
}
}   // namespace f4m_1406e3d90

// @f4 0x1406e3da0
namespace f4m_1406e3da0 {
// src: reasoned name

extern unsigned char DAT_145a03150[];

void* FUN_1406e3da0()
{
    return DAT_145a03150;
}
}   // namespace f4m_1406e3da0

// @f4 0x1406e3db0
namespace f4m_1406e3db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1406e3db0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406e3db0

// @f4 0x1406e3dc0
namespace f4m_1406e3dc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1406e3dc0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406e3dc0

// @f4 0x1406e3dd0
namespace f4m_1406e3dd0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406e3dd0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406e3dd0

// @f4 0x1406e3df0
namespace f4m_1406e3df0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406e3df0(void **item);
};

bool HolderStub::FUN_1406e3df0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406e3df0

// @f4 0x1406e3e30
namespace f4m_1406e3e30 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406e3e30(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e3e30

// @f4 0x1406e3e40
namespace f4m_1406e3e40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e3e40(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e3e40

// @f4 0x1406e3e90
namespace f4m_1406e3e90 {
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
bool FUN_1406e3e90(void* unused, Record** recordSlot)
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
}   // namespace f4m_1406e3e90

// @f4 0x1406e3ee0
namespace f4m_1406e3ee0 {
// src: RTTI .?AVBGSProcedureHoldPosition@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoldPosition {
public:
    virtual uint32_t FUN_1406e3ee0();  // vtable slot 17
    virtual bool FUN_1406e4f90();  // vtable slot 25
    virtual bool FUN_1406e4fa0();  // vtable slot 32
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureHoldPosition::FUN_1406e3ee0()
{
    return 3;
}
}   // namespace f4m_1406e3ee0

// @f4 0x1406e3ef0
namespace f4m_1406e3ef0 {
class BGSProcedureBase;
class BGSProcedureHoldPosition;
class BGSProcessContext;
class CombatController;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;
class TESPackage;
class BGSProcedureBase {
public:
    IPackageDataAIWorldLocationHandle * AllocateLocation(BGSProcessContext &, unsigned int, IAIWorldLocation const *&) const;
};
class BGSProcedureHoldPosition {
public:
    virtual void Process(BGSProcessContext & arContext) const;
};
class BGSProcessContext {
public:
    void SetNodeFailed();
};
class CombatController {
public:
    void StartHoldPosition(TESPackage *, IAIWorldLocation const *, IAIWorldLocation const *, IAIWorldLocation const *);
};

// src: PC_PDB_2019 0x1406e3ef0
void BGSProcedureHoldPosition::Process(BGSProcessContext & arContext) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arContext;
    int64_t v1;
    int64_t *v2;
    int64_t v3;
    uint64_t v4;

    v1 = *(int64_t *)(a1 + 8);
    v2 = *(int64_t **)(v1 + 8);
    v3 = **(int64_t **)a1;
    if ((((v2 == (int64_t *)0x0) || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')) && ((v2 = *(int64_t **)(v1 + 0x10), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')))) && ((v2 = *(int64_t **)(v1 + 0x18), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')))) {
        ((BGSProcedureBase *)((uint8_t *)self))->AllocateLocation(*(BGSProcessContext *)(a1), 0, *(IAIWorldLocation const * *)((uint8_t **)(v1 + 8)));
        ((BGSProcedureBase *)((uint8_t *)self))->AllocateLocation(*(BGSProcessContext *)(a1), 1, *(IAIWorldLocation const * *)((uint8_t **)(v1 + 0x10)));
        ((BGSProcedureBase *)((uint8_t *)self))->AllocateLocation(*(BGSProcessContext *)(a1), 2, *(IAIWorldLocation const * *)((uint8_t **)(v1 + 0x18)));
        v2 = *(int64_t **)(v1 + 8);
        if (((v2 == (int64_t *)0x0) || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')) && (((v2 = *(int64_t **)(v1 + 0x10), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')) && ((v2 = *(int64_t **)(v1 + 0x18), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')))))) {
            ((BGSProcessContext *)(a1))->SetNodeFailed();
        }
        else if (*(uint8_t **)(v3 + 0x328) != (uint8_t *)0x0) {
            ((CombatController *)(*(uint8_t **)(v3 + 0x328)))->StartHoldPosition((TESPackage *)(*(uint8_t **)(*(int64_t *)(*(int64_t *)a1 + 0x18) + 8)), (IAIWorldLocation const *)(*(uint8_t **)(v1 + 8)), (IAIWorldLocation const *)(*(uint8_t **)(v1 + 0x10)), (IAIWorldLocation const *)(*(uint8_t **)(v1 + 0x18)));
        }
    }
    return;
}
}   // namespace f4m_1406e3ef0
