// src/f4staging/f4blk_141100000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14110c160
namespace f4m_14110c160 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14110bf80(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1411158a0(Object* object);

// Retries an operation until it succeeds.
void FUN_14110c160(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14110bf80(object, object->field_20, value, id, arg, extra))
        FUN_1411158a0(object);
}
}   // namespace f4m_14110c160

// @f4 0x14110c1f0
namespace f4m_14110c1f0 {
extern char DAT_142d6abe8;
extern char DAT_142d6ac28;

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

uint32_t FUN_1411127e0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14110c1f0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411127e0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d6abe8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d6ac28;
    return object;
}
}   // namespace f4m_14110c1f0

// @f4 0x14110c2b0
namespace f4m_14110c2b0 {
extern char DAT_142d6ab68;
extern char DAT_142d6aba8;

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

uint32_t FUN_141112870();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14110c2b0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141112870();
    owner = object;
    key = id;
    object->vtable = &DAT_142d6ab68;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d6aba8;
    return object;
}
}   // namespace f4m_14110c2b0

// @f4 0x14110c370
namespace f4m_14110c370 {
extern char DAT_142d6aae8;
extern char DAT_142d6ab28;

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

uint32_t FUN_141112900();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14110c370(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141112900();
    owner = object;
    key = id;
    object->vtable = &DAT_142d6aae8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d6ab28;
    return object;
}
}   // namespace f4m_14110c370

// @f4 0x14110c430
namespace f4m_14110c430 {
extern char DAT_142d6aa68;
extern char DAT_142d6aaa8;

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

uint32_t FUN_1411129b0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14110c430(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411129b0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d6aa68;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d6aaa8;
    return object;
}
}   // namespace f4m_14110c430

// @f4 0x14110c4f0
namespace f4m_14110c4f0 {
// Constructor of AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,
// CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>. // src: PDB 1.10.155
// Constructs the base subobjects with the request class type, then installs the adapter's
// vftables for the base interfaces. // src: PDB 1.10.155

extern unsigned int FUN_141112a60(); // CombatPathingRequestGeneric<FindAttackLocation, Standard>::GetClassType // src: PDB 1.10.155
extern void FUN_14110c9e0(void* apSmartPtrBase, unsigned int auiClassType);
extern void FUN_14110c920(void* apFactoryBase, unsigned int auiClassType);
extern void FUN_14110c580(void* apRequestPath);

extern const void* DAT_142d6acc8[]; // vftable{for AutoRegisterSmartPtrDerivedPathingType}
extern const void* DAT_142d6ace8[]; // vftable{for AutoRegisterPathBuilderFactory}
extern const void* DAT_142d6ad00[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatPath, ...>>
extern const void* DAT_142d6ad20[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, ...>>
extern const void* DAT_142d6ad40[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, ...>>
extern const void* DAT_142d6ad60[]; // vftable for AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, ...>>

// Layout of the registration object: one vftable slot per base interface, // src: PDB 1.10.155
// then the path subobject holding one creator vftable per combat path type.
struct AutoRegisterCombatPathingRequest {
    void* pvftableSmartPtr;          // +0x00  IBSTCreator<BSPathingRequest>
    void* pvftableFactory;           // +0x08  IPathBuilderFactoryBase
    void* pvftablePath;              // +0x10  creator for CombatPathT<CombatPath, ...>
    void* pvftableCoveredPath;       // +0x18  creator for CombatPathT<CombatCoveredPath, ...>
    void* pvftableSharedPath;        // +0x20  creator for CombatPathT<CombatSharedPathT<CombatPath>, ...>
    void* pvftableSharedCoveredPath; // +0x28  creator for CombatPathT<CombatSharedPathT<CombatCoveredPath>, ...>
};

AutoRegisterCombatPathingRequest* FUN_14110c4f0(AutoRegisterCombatPathingRequest* apThis) {
    unsigned int uiClassType = FUN_141112a60();
    FUN_14110c9e0(apThis, uiClassType);
    FUN_14110c920(&apThis->pvftableFactory, FUN_141112a60());
    FUN_14110c580(&apThis->pvftablePath);

    apThis->pvftableSmartPtr = (void*)DAT_142d6acc8;
    apThis->pvftableFactory = (void*)DAT_142d6ace8;
    apThis->pvftablePath = (void*)DAT_142d6ad00;
    apThis->pvftableCoveredPath = (void*)DAT_142d6ad20;
    apThis->pvftableSharedPath = (void*)DAT_142d6ad40;
    apThis->pvftableSharedCoveredPath = (void*)DAT_142d6ad60;
    return apThis;
}
}   // namespace f4m_14110c4f0

// @f4 0x14110c580
namespace f4m_14110c580 {
extern void FUN_14110c430(void* p);
extern void FUN_14110c370(void* p);
extern void FUN_14110c2b0(void* p);
extern void FUN_14110c1f0(void* p);
extern const void* const DAT_142d6ac48[];
extern const void* const DAT_142d6ac68[];
extern const void* const DAT_142d6ac88[];
extern const void* const DAT_142d6aca8[];

struct AutoRegisterFindAttackLocationGenericPath {
    const void* const* vtable0;
    const void* const* vtable1;
    const void* const* vtable2;
    const void* const* vtable3;
};

// src: RTTI (vtable of AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>; constructor)
AutoRegisterFindAttackLocationGenericPath* AutoRegisterFindAttackLocationGenericPath_Construct(AutoRegisterFindAttackLocationGenericPath* obj)
{
    FUN_14110c430(obj);
    FUN_14110c370(&obj->vtable1);
    FUN_14110c2b0(&obj->vtable2);
    FUN_14110c1f0(&obj->vtable3);
    obj->vtable0 = DAT_142d6ac48;
    obj->vtable1 = DAT_142d6ac68;
    obj->vtable2 = DAT_142d6ac88;
    obj->vtable3 = DAT_142d6aca8;
    return obj;
}
}   // namespace f4m_14110c580

// @f4 0x14110c600
namespace f4m_14110c600 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14110c600

// @f4 0x14110c650
namespace f4m_14110c650 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14110c650

// @f4 0x14110c6a0
namespace f4m_14110c6a0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14110c6a0

// @f4 0x14110c6f0
namespace f4m_14110c6f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14110c6f0

// @f4 0x14110c740
namespace f4m_14110c740 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindAttackLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_14110c740

// @f4 0x14110c790
namespace f4m_14110c790 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_14110c790

// @f4 0x14110c7e0
namespace f4m_14110c7e0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d6ab68[];

struct Key14110c7e0 {
    const void* data;
};

struct FactoryManager14110c7e0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14110c7e0* FUN_140879650();
// Register a creator under a key.
void FUN_14087d810(void* factories, const Key14110c7e0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14110c7e0 {
    const void* const* vftable;

    AutoRegisterFactory14110c7e0* FUN_14110c7e0(const Key14110c7e0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14110c7e0* AutoRegisterFactory14110c7e0::FUN_14110c7e0(const Key14110c7e0& key)
{
    vftable = DAT_142d6ab68;
    void* self = this;
    FUN_14087d810(FUN_140879650()->factories, key, self);
    return this;
}
}   // namespace f4m_14110c7e0

// @f4 0x14110c830
namespace f4m_14110c830 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindAttackLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_14110c830

// @f4 0x14110c880
namespace f4m_14110c880 {
struct CombatPathCreator
{
    const void* dispatch;
};

struct FactoryMap;
struct FactoryManager
{
    const void* dispatch;

    FactoryMap* GetFactories()
    {
        return reinterpret_cast<FactoryMap*>(this + 1);
    }
};

extern const void* const DAT_142d6aa68[];
FactoryManager* FUN_140879650();
void FUN_14087d810(FactoryMap* factories, const uint32_t& key, CombatPathCreator* const& creator);

CombatPathCreator* FUN_14110c880(CombatPathCreator* creator, const uint32_t& key)
{
    creator->dispatch = DAT_142d6aa68;
    CombatPathCreator* registered = creator;
    FUN_14087d810(FUN_140879650()->GetFactories(), key, registered);
    return creator;
}
}   // namespace f4m_14110c880

// @f4 0x14110c8d0
namespace f4m_14110c8d0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindAttackLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_14110c8d0

// @f4 0x14110c920
namespace f4m_14110c920 {
class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_14110c920

// @f4 0x14110c9e0
namespace f4m_14110c9e0 {
extern const uint8_t DAT_142d6a9d0;
extern const uint8_t DAT_142d6aa10;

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
Factory* FUN_14110c9e0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d6a9d0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d6aa10;
    return factory;
}
}   // namespace f4m_14110c9e0

// @f4 0x14110caa0
namespace f4m_14110caa0 {
struct InitializedOwner14110caa0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner14110caa0* FUN_14110caa0(InitializedOwner14110caa0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_14110caa0

// @f4 0x14110cad0
namespace f4m_14110cad0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_14110cad0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14110cad0

// @f4 0x14110cb00
namespace f4m_14110cb00 {
void FUN_14110cc90(void* apThis);

void* FUN_14110cb00(void* apThis)
{
	FUN_14110cc90(apThis);
	return apThis;
}
}   // namespace f4m_14110cb00

// @f4 0x14110cb90
namespace f4m_14110cb90 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void FUN_14110cc90(void* detail, int32_t amount);
void FUN_14110b9f0(void* detail, Context* context);

Object* FUN_14110cb90(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    FUN_14110cc90(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    FUN_14110b9f0(detail, &context);
    return object;
}
}   // namespace f4m_14110cb90

// @f4 0x14110cbf0
namespace f4m_14110cbf0 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void FUN_14110cc90(void* detail, int32_t amount);
void FUN_14110b9f0(void* detail, Context* context);

Object* FUN_14110cbf0(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    FUN_14110cc90(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    FUN_14110b9f0(detail, &context);
    return object;
}
}   // namespace f4m_14110cbf0

// @f4 0x14110cc50
namespace f4m_14110cc50 {
void FUN_14110cc90(void* apThis);

void* FUN_14110cc50(void* apThis)
{
	FUN_14110cc90(apThis);
	return apThis;
}
}   // namespace f4m_14110cc50

// @f4 0x14110cc90
namespace f4m_14110cc90 {
class BGSObjectInstance
{
public:
    void* pForm;
    void* pInstanceData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    uint32_t uiPad14;
    BSTScatterTableEntry* pNext;
};

extern uint32_t DAT_1437d2868;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(char* apBuffer, uint32_t* apInitFence);
extern void* FUN_141b0efd0(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateMemory(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint8_t ucPad;

    Entry* Allocate(uint32_t auiSize)
    {
        return static_cast<Entry*>(AllocateMemory(static_cast<size_t>(auiSize) * sizeof(Entry)));
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t uiPower = 1;
            uint32_t uiShift = 31;
            while (uiPower < auiSize && uiShift--)
            {
                uiPower <<= 1;
            }
            return uiPower;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t uiCap = NextPowerOfTwo(auiSize);
        uiSize = uiCap;
        uiFreeCount = uiCap;
        uiFreeOffset = uiCap;
        pSentinel = reinterpret_cast<entry_type*>(&DAT_1437d2868);
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase(uint32_t auiSize);

    entry_type* pTable;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* p;
};

struct CombatNavmeshSearchNode
{
    uint8_t data[0x28];
};

typedef BSTScatterTableTraits<
    unsigned int,
    CombatNavmeshSearchNode,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, BSTScatterTableDefaultKVStorage> >,
    8>
    CombatNavmeshTableTraits;

// src: PC_PDB_2019 0x14110cc90
template <>
BSTScatterTableBase<CombatNavmeshTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<CombatNavmeshTableTraits>(auiSize),
      pTable(auiSize ? Allocate(uiSize) : 0)
{
    if (auiSize && pTable)
    {
        uint32_t uiCount = uiSize;
        entry_type* pEntry = pTable;
        while (uiCount--)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
}
}   // namespace f4m_14110cc90

// @f4 0x14110cf20
namespace f4m_14110cf20 {
void FUN_14110dc70(void* apThis);

void* FUN_14110cf20(void* apThis)
{
	FUN_14110dc70(apThis);
	return apThis;
}
}   // namespace f4m_14110cf20

// @f4 0x14110cf40
namespace f4m_14110cf40 {
void FUN_14110dc70(void* apThis);

void* FUN_14110cf40(void* apThis)
{
	FUN_14110dc70(apThis);
	return apThis;
}
}   // namespace f4m_14110cf40

// @f4 0x14110cf60
namespace f4m_14110cf60 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1410cb900(ConstructedObject* object);

extern const char DAT_142d6b228;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_14110cf60(ConstructedObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d6b228;
    return object;
}
}   // namespace f4m_14110cf60

// @f4 0x14110cf90
namespace f4m_14110cf90 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d6b5e8;

struct FUN_14110cf90_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" FUN_14110cf90_Struct* FUN_14110cf90(FUN_14110cf90_Struct* self, uint64_t* a2, uint64_t* a3)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d6b5e8;
    self->unk28 = *a2;
    self->unk30 = *a3;
    return self;
}
}   // namespace f4m_14110cf90

// @f4 0x14110cfe0
namespace f4m_14110cfe0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6b528[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14110cfe0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14110cfe0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6b528;
    return this;
}
}   // namespace f4m_14110cfe0
