// src/f4staging/f4blk_1410e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410e7170
namespace f4m_1410e7170 {
struct Data
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

Data* FUN_1410effb0();

uint32_t FUN_1410e7170()
{
    return ((FUN_1410effb0()->unknown018 + 3) & 0xfffffffc) + 8;
}
}   // namespace f4m_1410e7170

// @f4 0x1410e7190
namespace f4m_1410e7190 {
struct UnknownStruct {
    uint8_t pad0[0x18];
    uint32_t field18;
};

UnknownStruct* FUN_1410effb0();

int FUN_1410e7190()
{
    UnknownStruct* ptr = FUN_1410effb0();
    int value = ptr->field18;
    value += 3;
    value &= 0xfffffffc;
    value += 8;
    return value;
}
}   // namespace f4m_1410e7190

// @f4 0x1410e7230
namespace f4m_1410e7230 {
extern char DAT_142d68378;
extern char DAT_142d683b8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1410ed4a0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1410e7230(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1410ed4a0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d68378;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d683b8;
    return object;
}
}   // namespace f4m_1410e7230

// @f4 0x1410e72f0
namespace f4m_1410e72f0 {
extern char DAT_142d682f8;
extern char DAT_142d68338;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1410ed530();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1410e72f0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1410ed530();
    owner = object;
    key = id;
    object->vtable = &DAT_142d682f8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d68338;
    return object;
}
}   // namespace f4m_1410e72f0

// @f4 0x1410e73b0
namespace f4m_1410e73b0 {
extern char DAT_142d68278;
extern char DAT_142d682b8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1410ed5c0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1410e73b0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1410ed5c0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d68278;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d682b8;
    return object;
}
}   // namespace f4m_1410e73b0

// @f4 0x1410e7470
namespace f4m_1410e7470 {
extern char DAT_142d681f8;
extern char DAT_142d68238;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1410ed670();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1410e7470(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1410ed670();
    owner = object;
    key = id;
    object->vtable = &DAT_142d681f8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d68238;
    return object;
}
}   // namespace f4m_1410e7470

// @f4 0x1410e7530
namespace f4m_1410e7530 {
extern int FUN_1410ed720();
extern void FUN_1410e7a20(void* subobject, int value);
extern void FUN_1410e7960(void* subobject, int value);
extern void FUN_1410e75c0(void* subobject);

extern char DAT_142d68458;
extern char DAT_142d68478;
extern char DAT_142d68490;
extern char DAT_142d684b0;
extern char DAT_142d684d0;
extern char DAT_142d684f0;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* FUN_1410e7530(MultiBaseObject* object)
{
    FUN_1410e7a20(&object->vtable0, FUN_1410ed720());
    FUN_1410e7960(&object->vtable1, FUN_1410ed720());
    FUN_1410e75c0(&object->vtable2);
    object->vtable0 = &DAT_142d68458;
    object->vtable1 = &DAT_142d68478;
    object->vtable2 = &DAT_142d68490;
    object->vtable3 = &DAT_142d684b0;
    object->vtable4 = &DAT_142d684d0;
    object->vtable5 = &DAT_142d684f0;
    return object;
}
}   // namespace f4m_1410e7530

// @f4 0x1410e75c0
namespace f4m_1410e75c0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d683d8;
extern char DAT_142d683f8;
extern char DAT_142d68418;
extern char DAT_142d68438;

void FUN_1410e7470(Part* part);
void FUN_1410e73b0(Part* part);
void FUN_1410e72f0(Part* part);
void FUN_1410e7230(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_1410e75c0(Request* object)
{
    FUN_1410e7470(&object->part_00);
    FUN_1410e73b0(&object->part_08);
    FUN_1410e72f0(&object->part_10);
    FUN_1410e7230(&object->part_18);
    object->part_00.vtable = &DAT_142d683d8;
    object->part_08.vtable = &DAT_142d683f8;
    object->part_10.vtable = &DAT_142d68418;
    object->part_18.vtable = &DAT_142d68438;
    return object;
}
}   // namespace f4m_1410e75c0

// @f4 0x1410e7640
namespace f4m_1410e7640 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410e7640

// @f4 0x1410e7690
namespace f4m_1410e7690 {
// RTTI vtables installed by this constructor (src: RTTI symbols in the executable):
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@...@@6B@ at 0x142d682f8
// ??_7?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@...@@6B@ at 0x142d68318
extern "C" char DAT_142d682f8[];
extern "C" char DAT_142d68318[];

extern "C" void* FUN_140879650(void* self);
extern "C" void FUN_14087d810(void* creator, void* arg, void** storage);

// Constructor of the AutoRegisterCreator for the AvoidThreat shared combat path.  src: RTTI.
// The inlined AutoRegisterFactory base constructor stamps the factory vtable, builds the
// creator in a local slot and registers it; the derived constructor then stamps its own vtable.
void* RegisterAvoidThreatSharedPathCreator(void* self, void* arg)
{
    *(void**)self = &DAT_142d682f8;
    void* local = self;
    void* creator = FUN_140879650(self);
    FUN_14087d810((void*)((uintptr_t)creator + 8), arg, &local);
    *(void**)self = &DAT_142d68318;
    return self;
}
}   // namespace f4m_1410e7690

// @f4 0x1410e76e0
namespace f4m_1410e76e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410e76e0

// @f4 0x1410e7730
namespace f4m_1410e7730 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410e7730

// @f4 0x1410e7780
namespace f4m_1410e7780 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyAvoidThreat;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        FUN_14028a410()->creators.FUN_14028ab10(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1410e7780

// @f4 0x1410e77d0
namespace f4m_1410e77d0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410e77d0

// @f4 0x1410e7820
namespace f4m_1410e7820 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410e7820

// @f4 0x1410e7870
namespace f4m_1410e7870 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d68278[];

struct Key1410e7870 {
    const void* data;
};

struct FactoryManager1410e7870 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1410e7870* FUN_140879650();
// Register a creator under a key.
void FUN_14087d810(void* factories, const Key1410e7870& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1410e7870 {
    const void* const* vftable;

    AutoRegisterFactory1410e7870* FUN_1410e7870(const Key1410e7870& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1410e7870* AutoRegisterFactory1410e7870::FUN_1410e7870(const Key1410e7870& key)
{
    vftable = DAT_142d68278;
    void* self = this;
    FUN_14087d810(FUN_140879650()->factories, key, self);
    return this;
}
}   // namespace f4m_1410e7870

// @f4 0x1410e78c0
namespace f4m_1410e78c0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410e78c0

// @f4 0x1410e7910
namespace f4m_1410e7910 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyAvoidThreat;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1410e7910

// @f4 0x1410e7960
namespace f4m_1410e7960 {
class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1410e7960

// @f4 0x1410e7a20
namespace f4m_1410e7a20 {
extern const uint8_t DAT_142d68160;
extern const uint8_t DAT_142d681a0;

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
Factory* FUN_1410e7a20(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d68160;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d681a0;
    return factory;
}
}   // namespace f4m_1410e7a20

// @f4 0x1410e7b60
namespace f4m_1410e7b60 {
void FUN_1410e8750(void* apThis);

void* FUN_1410e7b60(void* apThis)
{
	FUN_1410e8750(apThis);
	return apThis;
}
}   // namespace f4m_1410e7b60

// @f4 0x1410e7b80
namespace f4m_1410e7b80 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* DAT_146a8c8f0;
extern int DAT_145ad85a0;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_1410ecbc0();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_1410e7b80(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_1410ecbc0;
    FUN_14087a350(context->manager->target, DAT_145ad85a0, &request);
    return object;
}
}   // namespace f4m_1410e7b80

// @f4 0x1410e7c70
namespace f4m_1410e7c70 {
struct ComponentBlock
{
    void FUN_1410e8750();
    ComponentBlock* FUN_1410e7c70();
};

// Runs the block's initialiser and returns the block.
ComponentBlock* ComponentBlock::FUN_1410e7c70()
{
    FUN_1410e8750();
    return this;
}
}   // namespace f4m_1410e7c70

// @f4 0x1410e7c90
namespace f4m_1410e7c90 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* DAT_142d68fb8[];
void FUN_1410cb900();

Object* FUN_1410e7c90(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d68fb8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1410e7c90

// @f4 0x1410e7ce0
namespace f4m_1410e7ce0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1410cb900(ConstructedObject* object);

extern const char DAT_142d68a78;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1410e7ce0(ConstructedObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d68a78;
    return object;
}
}   // namespace f4m_1410e7ce0

// @f4 0x1410e7d10
namespace f4m_1410e7d10 {
extern void* DAT_142d68b98[];
void FUN_1410cb900(void* apThis);

void** FUN_1410e7d10(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d68b98;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410e7d10

// @f4 0x1410e7d50
namespace f4m_1410e7d50 {
struct FUN_1410e7d50_Object {
    void** vtable;
    uint8_t base[0x20];
    void* name;
};

void FUN_1410cb900(FUN_1410e7d50_Object* object);
void FUN_141b41d70(void* destination, void* source);

extern void* DAT_142d68f58[];

// Constructor: runs the base constructor, installs the vtable and copies the fixed string argument.
FUN_1410e7d50_Object* FUN_1410e7d50(FUN_1410e7d50_Object* object, void* name)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d68f58;
    FUN_141b41d70(&object->name, name);
    return object;
}
}   // namespace f4m_1410e7d50

// @f4 0x1410e7d90
namespace f4m_1410e7d90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68b38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7d90();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7d90()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68b38;
    return this;
}
}   // namespace f4m_1410e7d90

// @f4 0x1410e7dc0
namespace f4m_1410e7dc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68a18[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7dc0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7dc0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68a18;
    return this;
}
}   // namespace f4m_1410e7dc0

// @f4 0x1410e7df0
namespace f4m_1410e7df0 {
// vftable of CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat>.  src: RTTI
extern const void* const DAT_142d68e98[];

struct BehaviorNode1410e7df0 {
    const void* const* vftable;

    BehaviorNode1410e7df0* FUN_1410e7df0();
};
// CombatBehaviorTreeNode base constructor.
void FUN_1410cb900(BehaviorNode1410e7df0* node);

// src: RTTI - CombatBehaviorTreeNodeObject<CombatBehaviorAvoidThreat> constructor.
BehaviorNode1410e7df0* BehaviorNode1410e7df0::FUN_1410e7df0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68e98;
    return this;
}
}   // namespace f4m_1410e7df0

// @f4 0x1410e7e20
namespace f4m_1410e7e20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68dd8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7e20();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7e20()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68dd8;
    return this;
}
}   // namespace f4m_1410e7e20

// @f4 0x1410e7e50
namespace f4m_1410e7e50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68d18[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7e50();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7e50()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68d18;
    return this;
}
}   // namespace f4m_1410e7e50

// @f4 0x1410e7e80
namespace f4m_1410e7e80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68c58[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7e80();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7e80()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68c58;
    return this;
}
}   // namespace f4m_1410e7e80

// @f4 0x1410e7eb0
namespace f4m_1410e7eb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68ad8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7eb0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7eb0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68ad8;
    return this;
}
}   // namespace f4m_1410e7eb0

// @f4 0x1410e7ee0
namespace f4m_1410e7ee0 {
struct CombatNodeDispatch;
struct CombatWaitForNewThreatNode;

extern const CombatNodeDispatch DAT_142d689b8;
extern void FUN_1410cb900(CombatWaitForNewThreatNode* node);

struct CombatWaitForNewThreatNode {
    const CombatNodeDispatch* dispatch;

    CombatWaitForNewThreatNode* FUN_1410e7ee0();
};

CombatWaitForNewThreatNode* CombatWaitForNewThreatNode::FUN_1410e7ee0() {
    FUN_1410cb900(this);
    dispatch = &DAT_142d689b8;
    return this;
}
}   // namespace f4m_1410e7ee0

// @f4 0x1410e7f10
namespace f4m_1410e7f10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68e38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7f10();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7f10()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68e38;
    return this;
}
}   // namespace f4m_1410e7f10

// @f4 0x1410e7f40
namespace f4m_1410e7f40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68d78[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7f40();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7f40()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68d78;
    return this;
}
}   // namespace f4m_1410e7f40

// @f4 0x1410e7f70
namespace f4m_1410e7f70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68cb8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7f70();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7f70()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68cb8;
    return this;
}
}   // namespace f4m_1410e7f70

// @f4 0x1410e7fa0
namespace f4m_1410e7fa0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68bf8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7fa0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7fa0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68bf8;
    return this;
}
}   // namespace f4m_1410e7fa0

// @f4 0x1410e7fd0
namespace f4m_1410e7fd0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d68ef8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410e7fd0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410e7fd0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d68ef8;
    return this;
}
}   // namespace f4m_1410e7fd0
