// src/f4staging/f4blk_1406e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1406e9060
namespace f4m_1406e9060 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e9060(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e9060

// @f4 0x1406e9130
namespace f4m_1406e9130 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406e9130(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e9130

// @f4 0x1406e9150
namespace f4m_1406e9150 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406e9150(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e9150

// @f4 0x1406e91a0
namespace f4m_1406e91a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e91a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406e91a0

// @f4 0x1406e91f0
namespace f4m_1406e91f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e91f0(ManagedObject* const& object)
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
}   // namespace f4m_1406e91f0

// @f4 0x1406e9290
namespace f4m_1406e9290 {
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
int FUN_1406e9290(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e9290

// @f4 0x1406e92d0
namespace f4m_1406e92d0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406e92d0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406e92d0

// @f4 0x1406e9340
namespace f4m_1406e9340 {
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
int FUN_1406e9340(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e9340

// @f4 0x1406e9370
namespace f4m_1406e9370 {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t FUN_1406e9810(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t FUN_1406e9370(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1406e9370(Context* context)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = context->visitor->FUN_1406e9810(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1406e9370

// @f4 0x1406e93f0
namespace f4m_1406e93f0 {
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
    ForEachResult_1406e93f0 FUN_1406e9810(unsigned int aeHandle, const KnowledgePtr_1406e93f0& aspKnowledge) throw();   // operator()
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
    void FUN_1406e93f0(FindActorToWarn_1406e93f0& arFunctor);   // ForEachActorKnowledge<LockUtils::FindActorToWarn>

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
};

// addr: 0x1406e93f0
// src: reasoned from PC_PDB_2019 0x1406e93f0 (AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>)
void AIProcess_1406e93f0::FUN_1406e93f0(FindActorToWarn_1406e93f0& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock_1406e93f0 lock(FUN_140e4ba40());
        KnowledgeArray_1406e93f0* pKnowledge = FUN_140e4ba60(this);
        KnowledgeIter_1406e93f0 it = pKnowledge->begin();
        KnowledgeIter_1406e93f0 last = pKnowledge->end();
        for (; it != last; ++it)
        {
            if (arFunctor.FUN_1406e9810(it->uiHandle, it->spKnowledge) != kContinue_1406e93f0)
                break;
        }
    }
}
}   // namespace f4m_1406e93f0

// @f4 0x1406e9490
namespace f4m_1406e9490 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString,IProcedure,256> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterCreator<BGSProcedureLock,BSTCreateFactoryManager<BSFixedString,IProcedure,256> > // src: PDB 1.10.155
struct Creator
{
    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterCreator specializations.
extern char DAT_142cf7050[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char DAT_142cf7070[];    // src: PDB 1.10.155 — AutoRegisterCreator vftable

extern "C" FactoryManager* FUN_140012080();                                    // src: PDB 1.10.155 — QInstance
extern "C" void FUN_140012820(void* table, const BSFixedString* id, Creator** outCreator); // src: PDB 1.10.155 — SetAtImpl

// AutoRegisterCreator<BGSProcedureLock,...>::AutoRegisterCreator // src: PDB 1.10.155
Creator* FUN_1406e9490(Creator* thisObj, const BSFixedString* arIdentifier)
{
    thisObj->vftable = &DAT_142cf7050;
    Creator* registeredCreator = thisObj;

    FactoryManager* instance = FUN_140012080();
    FUN_140012820(&instance->factories, arIdentifier, &registeredCreator);

    thisObj->vftable = &DAT_142cf7070;
    return thisObj;
}
}   // namespace f4m_1406e9490

// @f4 0x1406e94e0
namespace f4m_1406e94e0 {
struct FixedString;
struct ProcedureFactoryTable;
struct UnlockProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;
    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* DAT_142cf70c0[];
extern const void* DAT_142cf70e0[];

ProcedureFactoryManager* FUN_140012080();
void FUN_140012820(ProcedureFactoryTable* table, const FixedString& name,
                   UnlockProcedureCreator* const& creator);

struct UnlockProcedureCreator
{
    const void* dispatch;
    UnlockProcedureCreator* FUN_1406e94e0(const FixedString& name);
};

UnlockProcedureCreator* UnlockProcedureCreator::FUN_1406e94e0(const FixedString& name)
{
    dispatch = DAT_142cf70c0;
    UnlockProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = FUN_140012080();
    FUN_140012820(manager->Table(), name, creator);
    dispatch = DAT_142cf70e0;
    return this;
}
}   // namespace f4m_1406e94e0

// @f4 0x1406e9530
namespace f4m_1406e9530 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf7050;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406e9530(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf7050;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e9530

// @f4 0x1406e9580
namespace f4m_1406e9580 {
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock,IProcedure>,
// BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory  // src: PDB 1.10.155
// Registers the creator for the BGSProcedureUnlock identifier in the shared factory manager.

extern const unsigned char DAT_142cf70c0[];  // vftable  // src: PDB 1.10.155

struct BSFixedString;
struct IBSTCreator;

// Singleton that owns the factory scatter table; the table begins just past the header.
struct BSTFactoryManager {
    const void* header;
    char factories[1];
};

extern BSTFactoryManager* FUN_140012080();  // BSTFactoryManager::QInstance  // src: PDB 1.10.155
extern void FUN_140012820(void* table, const BSFixedString* id, const void** creator);  // SetAtImpl  // src: PDB 1.10.155

struct AutoRegisterFactoryUnlock {
    const unsigned char* vftable;
};

AutoRegisterFactoryUnlock* FUN_1406e9580(AutoRegisterFactoryUnlock* pThis, const BSFixedString* aIdentifier)
{
    pThis->vftable = DAT_142cf70c0;
    const void* pCreator = pThis;
    BSTFactoryManager* manager = FUN_140012080();
    FUN_140012820(&manager->factories, aIdentifier, &pCreator);
    return pThis;
}
}   // namespace f4m_1406e9580

// @f4 0x1406e95d0
namespace f4m_1406e95d0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureLockParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e95d0 {
    ParamArray_1406e95d0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406e95d0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e95d0 {
    ParamList_1406e95d0() { flag = false; }

    ParamArray_1406e95d0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e95d0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e95d0

// @f4 0x1406e9620
namespace f4m_1406e9620 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUnlockParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e9620 {
    ParamArray_1406e9620()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406e9620();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e9620 {
    ParamList_1406e9620() { flag = false; }

    ParamArray_1406e9620 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e9620  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e9620

// @f4 0x1406e96a0
namespace f4m_1406e96a0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureLock)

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
class BGSProcedureLock : public BGSProcedureBase
{
public:
    BGSProcedureLock();
};

BGSProcedureLock::BGSProcedureLock()
{
}
}   // namespace f4m_1406e96a0

// @f4 0x1406e96f0
namespace f4m_1406e96f0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* array);

struct ProcedureArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    ProcedureArrayStorage() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&elements);
    }
};

struct ProcedureRuntimeState {
    ProcedureRuntimeState() : state(0), target(0) {}
    uint32_t state;
    void* target;
};

class BGSProcedureBase {
public:
    BGSProcedureBase() : enabled(false) {}
    virtual ~BGSProcedureBase();

    ProcedureArrayStorage storage;
    bool enabled;
    ProcedureRuntimeState runtime;
};

class BGSProcedureUnlock : public BGSProcedureBase {
public:
    BGSProcedureUnlock();
};

// src: RTTI BGSProcedureBase and BGSProcedureUnlock; constructor initialization.
BGSProcedureUnlock::BGSProcedureUnlock() {}
}   // namespace f4m_1406e96f0

// @f4 0x1406e99c0
namespace f4m_1406e99c0 {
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
void* FUN_1406e99c0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e99c0

// @f4 0x1406e9a10
namespace f4m_1406e9a10 {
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
//   AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureUnlock_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e9a10

// @f4 0x1406e9a60
namespace f4m_1406e9a60 {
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
void* FUN_1406e9a60(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e9a60

// @f4 0x1406e9ab0
namespace f4m_1406e9ab0 {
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
void* FUN_1406e9ab0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e9ab0

// @f4 0x1406e9b00
namespace f4m_1406e9b00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e9b00(void* apArg1, int apArg2)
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
}   // namespace f4m_1406e9b00

// @f4 0x1406e9b60
namespace f4m_1406e9b60 {
extern void FUN_140010cf0(void*, int);
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

void* FUN_1406e9b60(void* p1, int flags)
{
    FUN_140010cf0(p1, flags);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p1, 0);
    }
    return p1;
}
}   // namespace f4m_1406e9b60

// @f4 0x1406e9bc0
namespace f4m_1406e9bc0 {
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
void* FUN_1406e9bc0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e9bc0

// @f4 0x1406e9c10
namespace f4m_1406e9c10 {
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
//   BSTDerivedCreator<BGSProcedureLock, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureLock_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e9c10

// @f4 0x1406e9c60
namespace f4m_1406e9c60 {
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
//   BSTDerivedCreator<BGSProcedureUnlock, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureUnlock_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e9c60

// @f4 0x1406e9cb0
namespace f4m_1406e9cb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureLock, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureLock
{
public:
	virtual ~BGSProcedureLock() { FUN_140010cf0(this); }

	void* FUN_1406e9cb0(unsigned int flags);
};

void* BGSProcedureLock::FUN_1406e9cb0(unsigned int flags)
{
	this->BGSProcedureLock::~BGSProcedureLock();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e9cb0

// @f4 0x1406e9d10
namespace f4m_1406e9d10 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142cf6fb8[];
    extern char DAT_142c49808[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_1406e89c0(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_1406e9d10 {
    void* vptr;

    FUN_1406e9d10(int flag);
};

FUN_1406e9d10::FUN_1406e9d10(int flag)
{
    vptr = DAT_142cf6fb8;
    FUN_1406e89c0(this);
    vptr = DAT_142c49808;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1406e9d10

// @f4 0x1406e9d80
namespace f4m_1406e9d80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureUnlock, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureUnlock
{
public:
	virtual ~BGSProcedureUnlock() { FUN_140010cf0(this); }

	void* FUN_1406e9d80(unsigned int flags);
};

void* BGSProcedureUnlock::FUN_1406e9d80(unsigned int flags)
{
	this->BGSProcedureUnlock::~BGSProcedureUnlock();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e9d80

// @f4 0x1406e9f20
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e9f20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e9f20(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e9f20
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e9f40
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e9f40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e9f40(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e9f40
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e9f60
namespace f4m_1406e9f60 {
class BGSProcedureLock;

bool FUN_1406e9f60(const BGSProcedureLock*)
{
    return true;
}
}   // namespace f4m_1406e9f60

// @f4 0x1406e9f70
namespace f4m_1406e9f70 {
class BGSProcedureUnlock;

bool FUN_1406e9f70(const BGSProcedureUnlock*)
{
    return true;
}
}   // namespace f4m_1406e9f70

// @f4 0x1406e9f80
namespace f4m_1406e9f80 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373f540[];

uint8_t FUN_1406e9f80(const void*, uint32_t index)
{
    return DAT_14373f540[index].type;
}
}   // namespace f4m_1406e9f80

// @f4 0x1406e9fa0
namespace f4m_1406e9fa0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373f570[];

uint8_t FUN_1406e9fa0(const void*, uint32_t index)
{
    return DAT_14373f570[index].type;
}
}   // namespace f4m_1406e9fa0

// @f4 0x1406e9fc0
namespace f4m_1406e9fc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1406e9fc0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406e9fc0

// @f4 0x1406e9fd0
namespace f4m_1406e9fd0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373f540[];

const char* FUN_1406e9fd0(const void*, uint32_t index)
{
    return DAT_14373f540[index].name;
}
}   // namespace f4m_1406e9fd0

// @f4 0x1406e9ff0
namespace f4m_1406e9ff0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373f570[];

const char* FUN_1406e9ff0(const void*, uint32_t index)
{
    return DAT_14373f570[index].name;
}
}   // namespace f4m_1406e9ff0
