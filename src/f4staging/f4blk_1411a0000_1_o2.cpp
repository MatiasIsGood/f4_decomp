// src/f4staging/f4blk_1411a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1411a1000
namespace f4m_1411a1000 {
struct WanderRequestFactory;
struct PathingFactoryTable;

struct PathingFactoryManager
{
    void* dispatch;
    PathingFactoryTable& GetTable();
};

extern const char DAT_142d754d0;
PathingFactoryManager* FUN_14028a410();
void FUN_14028ab10(PathingFactoryTable* table, const uint32_t* requestType,
                   WanderRequestFactory* const* factory);

struct WanderRequestFactory
{
    const void* dispatch;
};

WanderRequestFactory* FUN_1411a1000(WanderRequestFactory* factory,
                                   const uint32_t* requestType)
{
    factory->dispatch = &DAT_142d754d0;
    WanderRequestFactory* registeredFactory = factory;
    FUN_14028ab10(&FUN_14028a410()->GetTable(), requestType, &registeredFactory);
    return factory;
}

inline PathingFactoryTable& PathingFactoryManager::GetTable()
{
    return *reinterpret_cast<PathingFactoryTable*>(this + 1);
}
}   // namespace f4m_1411a1000

// @f4 0x1411a1050
namespace f4m_1411a1050 {
class BSPathingLockData;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatSearchLockData;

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
    bool FUN_14077b310(uint32_t& key, IBSTCreator<BSPathingLockData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14077afb0();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatSearchLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingLockData>* creator = this;
    FUN_14077afb0()->creators.FUN_14077b310(key, creator);
}
}   // namespace f4m_1411a1050

// @f4 0x1411a10a0
namespace f4m_1411a10a0 {
// Template arguments of the factory (names from the RTTI of its vtable).
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathingRequestBuilder;
template <class G, class S> class CombatPathingRequestGeneric;

// The key -> builder map of the path builder factory manager (a scatter table with inline storage).  src: reasoned name
struct PathBuilderFactoryMap
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t grow;        // 0C
    void*    sentinel;    // 10

    void* GetEntries() { return *(void**)((char*)this + 0x618); }
};

// The path builder factory manager: the map sits at +8.  src: reasoned name
struct PathBuilderFactoryManager
{
    uint64_t              lock;  // 00
    PathBuilderFactoryMap map;   // 08
};

// An empty functor passed along to the insert.
struct PathBuilderFactoryMapInsertTag
{
};

PathBuilderFactoryManager* FUN_14028a4f0();                              // the manager singleton
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);        // BSCRC32 of a 32-bit key

inline uint32_t CalculatePathBuilderKeyHash(uint32_t key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}
bool FUN_140289100(PathBuilderFactoryMap* map, void* entries, uint32_t hash, const uint32_t* key,
                   const void* const* factory, PathBuilderFactoryMapInsertTag* tag);  // tries to insert, false when full
void FUN_14028a780(PathBuilderFactoryMap* map);                          // grows the table



// A path builder factory that adds itself to the factory manager when it is built.  src: RTTI
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(uint32_t key);
    virtual ~AutoRegisterPathBuilderFactory();
};

template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(uint32_t key)
{
    const void* factory = this;
    uint32_t id = key;
    PathBuilderFactoryMap* map = &FUN_14028a4f0()->map;
    uint32_t hash = CalculatePathBuilderKeyHash(id);
    PathBuilderFactoryMapInsertTag tag;
    while (!FUN_140289100(map, map->GetEntries(), hash, &key, &factory, &tag))
        FUN_14028a780(map);
}

// src: RTTI (vtable of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<InvestigateLocation, Standard>, CombatPathingRequestBuilder>)
template AutoRegisterPathBuilderFactory<
    CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>,
    CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(uint32_t key);
}   // namespace f4m_1411a10a0

// @f4 0x1411a1160
namespace f4m_1411a1160 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1411a1160

// @f4 0x1411a1220
namespace f4m_1411a1220 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1411a1220

// @f4 0x1411a12e0
namespace f4m_1411a12e0 {
extern const uint8_t DAT_142d758d0;
extern const uint8_t DAT_142d75910;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1411a12e0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d758d0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d75910;
    return factory;
}
}   // namespace f4m_1411a12e0

// @f4 0x1411a13a0
namespace f4m_1411a13a0 {
extern const uint8_t DAT_142d75010;
extern const uint8_t DAT_142d75050;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1411a13a0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d75010;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d75050;
    return factory;
}
}   // namespace f4m_1411a13a0

// @f4 0x1411a1460
namespace f4m_1411a1460 {
extern const uint8_t DAT_142d754d0;
extern const uint8_t DAT_142d75510;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1411a1460(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d754d0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d75510;
    return factory;
}
}   // namespace f4m_1411a1460

// @f4 0x1411a16c0
namespace f4m_1411a16c0 {
void FUN_1411a3650(void* apThis);

void* FUN_1411a16c0(void* apThis)
{
	FUN_1411a3650(apThis);
	return apThis;
}
}   // namespace f4m_1411a16c0

// @f4 0x1411a17d0
namespace f4m_1411a17d0 {
void FUN_1411a3650(void* apThis);

void* FUN_1411a17d0(void* apThis)
{
	FUN_1411a3650(apThis);
	return apThis;
}
}   // namespace f4m_1411a17d0

// @f4 0x1411a17f0
namespace f4m_1411a17f0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* DAT_142d77208[];
void FUN_1410cb900();

Object* FUN_1411a17f0(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d77208;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1411a17f0

// @f4 0x1411a1840
namespace f4m_1411a1840 {
// Vtable of the conditional behaviour node.  src: reasoned name
extern "C" char DAT_142d771a8[];

// Base constructor of the behaviour node.  src: reasoned name
void FUN_1410cb900(void* self);

// Conditional node in a combat behaviour tree.  src: reasoned name
struct CombatBehaviorTreeConditionalNode {
    void** vtable;      // +0
    char pad008[0x20];
    void* expression;   // +0x28
    uint8_t negate;     // +0x30
};

// Builds a conditional node from the given expression.  src: reasoned name
CombatBehaviorTreeConditionalNode* FUN_1411a1840(CombatBehaviorTreeConditionalNode* self,
                                                 void** expression, bool negate)
{
    FUN_1410cb900(self);
    self->vtable = (void**)DAT_142d771a8;
    self->expression = *expression;
    self->negate = negate;
    return self;
}
}   // namespace f4m_1411a1840

// @f4 0x1411a1890
namespace f4m_1411a1890 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* DAT_142d77148[];
void FUN_1410cb900();

Object* FUN_1411a1890(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d77148;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1411a1890

// @f4 0x1411a18e0
namespace f4m_1411a18e0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1410cb900(ConstructedObject* object);

extern const char DAT_142d76a68;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1411a18e0(ConstructedObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d76a68;
    return object;
}
}   // namespace f4m_1411a18e0

// @f4 0x1411a1910
namespace f4m_1411a1910 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_1410cb900(Object* apThis, Source* apOther);
extern void* DAT_142d77068[];

Object* FUN_1411a1910(Object* apThis, Source* apOther)
{
	FUN_1410cb900(apThis, apOther);
	apThis->pVtable = DAT_142d77068;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411a1910

// @f4 0x1411a1950
namespace f4m_1411a1950 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_1410cb900(Object* apThis, Source* apOther);
extern void* DAT_142d76ac8[];

Object* FUN_1411a1950(Object* apThis, Source* apOther)
{
	FUN_1410cb900(apThis, apOther);
	apThis->pVtable = DAT_142d76ac8;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411a1950

// @f4 0x1411a1990
namespace f4m_1411a1990 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorSearch_CombatSearchLocationPRIORITY {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d76d08[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorSearch_CombatSearchLocationPRIORITY* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorSearch_CombatSearchLocationPRIORITY(CombatBehaviorTreeNodeObject1_CombatBehaviorSearch_CombatSearchLocationPRIORITY* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d76d08;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1411a1990

// @f4 0x1411a19d0
namespace f4m_1411a19d0 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorSearchCenter_CombatSearchLocationPRIORITY {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d76e88[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorSearchCenter_CombatSearchLocationPRIORITY* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorSearchCenter_CombatSearchLocationPRIORITY(CombatBehaviorTreeNodeObject1_CombatBehaviorSearchCenter_CombatSearchLocationPRIORITY* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d76e88;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1411a19d0

// @f4 0x1411a1a10
namespace f4m_1411a1a10 {
class GameSettingCollection;
class CombatBehaviorSearchInvestigateFromCover;

// src: RTTI
template <class Collection>
class SettingT;

// src: RTTI
template <class Function, class Argument>
class CombatBehaviorFunc1
{
public:
    Function function; // 0x00
    Argument argument; // 0x08
};

// src: RTTI
template <class Func>
class CombatBehaviorExpression
{
public:
    Func func;
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*> >
    Expression_1411a1a10;

// src: RTTI
template <class Behavior, class Expression>
class CombatBehaviorTreeNodeObject1
{
public:
    CombatBehaviorTreeNodeObject1() {}
    virtual ~CombatBehaviorTreeNodeObject1() {}

    CombatBehaviorTreeNodeObject1* FUN_1411a1a10(const Expression& expression);

    uint8_t    unk08[0x20];
    Expression expression; // 0x28
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, Expression_1411a1a10> Node_1411a1a10;

void FUN_1410cb900(Node_1411a1a10* node); // base class constructor

// Constructor: builds the base, then copies the expression.
template <>
Node_1411a1a10* Node_1411a1a10::FUN_1411a1a10(const Expression_1411a1a10& expression)
{
    FUN_1410cb900(this);
    this->Node_1411a1a10::CombatBehaviorTreeNodeObject1();
    this->expression = expression;
    return this;
}
}   // namespace f4m_1411a1a10

// @f4 0x1411a1a50
namespace f4m_1411a1a50 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorSearchLocation_CombatSearchLocationPRIORITY {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d76c48[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorSearchLocation_CombatSearchLocationPRIORITY* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorSearchLocation_CombatSearchLocationPRIORITY(CombatBehaviorTreeNodeObject1_CombatBehaviorSearchLocation_CombatSearchLocationPRIORITY* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d76c48;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1411a1a50

// @f4 0x1411a1a90
namespace f4m_1411a1a90 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorSearchWander_CombatSearchLocationPRIORITY {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d76dc8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorSearchWander_CombatSearchLocationPRIORITY* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorSearchWander_CombatSearchLocationPRIORITY(CombatBehaviorTreeNodeObject1_CombatBehaviorSearchWander_CombatSearchLocationPRIORITY* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d76dc8;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1411a1a90

// @f4 0x1411a1ad0
namespace f4m_1411a1ad0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d77008[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a1ad0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a1ad0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d77008;
    return this;
}
}   // namespace f4m_1411a1ad0

// @f4 0x1411a1b00
namespace f4m_1411a1b00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d76b88[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a1b00();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a1b00()
{
    FUN_1410cb900(this);
    vftable = DAT_142d76b88;
    return this;
}
}   // namespace f4m_1411a1b00

// @f4 0x1411a1b30
namespace f4m_1411a1b30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d76ca8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a1b30();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a1b30()
{
    FUN_1410cb900(this);
    vftable = DAT_142d76ca8;
    return this;
}
}   // namespace f4m_1411a1b30

// @f4 0x1411a1b60
namespace f4m_1411a1b60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d76e28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a1b60();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a1b60()
{
    FUN_1410cb900(this);
    vftable = DAT_142d76e28;
    return this;
}
}   // namespace f4m_1411a1b60

// @f4 0x1411a1b90
namespace f4m_1411a1b90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d76fa8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a1b90();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a1b90()
{
    FUN_1410cb900(this);
    vftable = DAT_142d76fa8;
    return this;
}
}   // namespace f4m_1411a1b90

// @f4 0x1411a1bc0
namespace f4m_1411a1bc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d76ee8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a1bc0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a1bc0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d76ee8;
    return this;
}
}   // namespace f4m_1411a1bc0

// @f4 0x1411a1bf0
namespace f4m_1411a1bf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d76be8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a1bf0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a1bf0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d76be8;
    return this;
}
}   // namespace f4m_1411a1bf0

// @f4 0x1411a1c20
namespace f4m_1411a1c20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d76b28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a1c20();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a1c20()
{
    FUN_1410cb900(this);
    vftable = DAT_142d76b28;
    return this;
}
}   // namespace f4m_1411a1c20

// @f4 0x1411a1c50
namespace f4m_1411a1c50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d76d68[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a1c50();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a1c50()
{
    FUN_1410cb900(this);
    vftable = DAT_142d76d68;
    return this;
}
}   // namespace f4m_1411a1c50

// @f4 0x1411a1c80
namespace f4m_1411a1c80 {
extern void* DAT_142d770c8[];
void FUN_1410cb900(void* apThis);

void** FUN_1411a1c80(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d770c8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1411a1c80

// @f4 0x1411a1cf0
namespace f4m_1411a1cf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x168];
    Object3* m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4u];
    Object4* m1d0;
    void* m1d8;
    void* m1e0;
    uint8_t pad1e8[0x28];
    unsigned char m210;
};

struct Object2
{
    Object5* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    float m18;
    unsigned char m1c;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

struct Object4
{
    char pad0[0x170];
    void* m170;
};

struct Object5
{
    uint8_t pad0[0x170];
    void* m170;
};

extern "C" unsigned char DAT_142d775c8[];
float FUN_1409b9eb0(void*);
void* FUN_14100b1d0(void*, void*);
void* FUN_1411e6950(void*);
void* FUN_1411ec750(void*, void*);
void* FUN_1411ecd60(Object2*, void*);

void* FUN_1411a1cf0(Object* apArg1)
{
    FUN_1411e6950(apArg1);
    apArg1->m1d0 = 0;
    apArg1->m1d8 = 0;
    apArg1->m1e0 = 0;
    Object2* sub = (Object2*)&apArg1->m210;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m18 = 0.0f;
    sub->m1c = 0;
    sub->m10 = 0x10000;
    Object3* value3 = apArg1->m170;
    apArg1->m0 = DAT_142d775c8;
    unsigned char result2 = value3->vf8(apArg1);
    if (!result2)
    {
        apArg1->m1c8 = 2;
    }
    void* value5 = apArg1->m1d8;
    (&apArg1->m1d0)[0] = (Object4 *)(apArg1);
    FUN_14100b1d0(value5, apArg1->m170);
    Object4* value7 = apArg1->m1d0;
    (&apArg1->m1e0)[0] = apArg1;
    FUN_1411ec750(&apArg1->m1e0, value7->m170);
    FUN_1411ecd60(sub, apArg1);
    float result6;
    auto t1 = sub->m0->m170;
    result6 = FUN_1409b9eb0(t1);
    (&sub->m1c)[0] = 0;
    (&sub->m18)[0] = result6;
    return apArg1;
}
}   // namespace f4m_1411a1cf0

// @f4 0x1411a1f90
namespace f4m_1411a1f90 {
class CombatPathBuilder;
class CombatPathingRequest;
class CombatNavmeshSearch;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class CombatNavmeshSearchGoalPolicyBase
{
public:
    virtual void V00() {}
    virtual void V01() {}
    virtual void V02() {}
    virtual void V03() {}
    virtual void V04() {}
    virtual void V05() {}
    virtual void V06() {}
    virtual void V07() {}
    virtual bool V08(CombatNavmeshSearch* search) { return false; }
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void V00() {}

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    CombatNavmeshSearchGoalPolicyBase* unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint32_t unk1c8;
    uint32_t unk1cc;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* arrayBase);

struct CombatGoalNodeArray
{
    CombatGoalNodeArray()
    {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

class CombatPathingGoalPolicySearch
{
public:
    CombatPathingGoalPolicySearch()
        : unk00(0)
        , unk08(0)
        , unk10(0)
        , arr()
        , unk48(0)
    {
    }

    void Setup(CombatNavmeshSearch* search);

    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    CombatGoalNodeArray arr;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard()
        : unk00(0)
        , unk08(0)
        , unk10(0)
        , unk12(1)
        , unk14(false)
    {
    }

    void Setup(CombatNavmeshSearch* search);

    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    bool unk14;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT
    : public CombatNavmeshSearch
    , public GoalPolicy
    , public SearchPolicy
{
public:
    CombatNavmeshSearchT(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

// src: PC_PDB_2019 0x1411a1f90
template <class GoalPolicy, class SearchPolicy>
CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CombatNavmeshSearchT(
    CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!this->unk170->V08(this))
    {
        this->unk1c8 = 2;
    }
    GoalPolicy::Setup(this);
    SearchPolicy::Setup(this);
}

template class CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>;
}   // namespace f4m_1411a1f90
