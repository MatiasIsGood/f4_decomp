// src/f4staging/f4blk_1411c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1411c9090
namespace f4m_1411c9090 {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const char DAT_142d77b90;
extern const char DAT_142d77bd0;
extern uint32_t DAT_145ada2d0;
extern uint32_t DAT_145ada2d4;

uint32_t FUN_14108a550(const char* name);
FactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14085b100(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void FUN_14087a680(FactoryTable* table);

CombatFactoryRegistration* FUN_1411c9090(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(DAT_145ada2d4 & 1))
    {
        DAT_145ada2d4 |= 1;
        key = FUN_14108a550("CombatFindCoverPathSpeedController");
        DAT_145ada2d0 = key;
    }
    else
    {
        key = DAT_145ada2d0;
    }

    uint32_t keyEntry = key;
    uint32_t hash;
    CombatFactoryRegistration* creator = registration;
    registration->vtable = &DAT_142d77b90;
    FactoryTable* table = &FUN_140879650()->table;
    FUN_141b107a0(&hash, key, 0);
    const uint32_t creatorHash = hash;
    FactoryKeyPolicy policy;
    if (!FUN_14085b100(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
    {
        do
        {
            FUN_14087a680(table);
        } while (!FUN_14085b100(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
    }
    registration->vtable = &DAT_142d77bd0;
    return registration;
}
}   // namespace f4m_1411c9090

// @f4 0x1411c9180
namespace f4m_1411c9180 {
extern int FUN_1411d1f00();
extern void FUN_1411c97b0(void* subobject, int value);
extern void FUN_1411c96f0(void* subobject, int value);
extern void FUN_1411c9210(void* subobject);

extern char DAT_142d77f30;
extern char DAT_142d77f50;
extern char DAT_142d77f68;
extern char DAT_142d77f88;
extern char DAT_142d77fa8;
extern char DAT_142d77fc8;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* FUN_1411c9180(MultiBaseObject* object)
{
    FUN_1411c97b0(&object->vtable0, FUN_1411d1f00());
    FUN_1411c96f0(&object->vtable1, FUN_1411d1f00());
    FUN_1411c9210(&object->vtable2);
    object->vtable0 = &DAT_142d77f30;
    object->vtable1 = &DAT_142d77f50;
    object->vtable2 = &DAT_142d77f68;
    object->vtable3 = &DAT_142d77f88;
    object->vtable4 = &DAT_142d77fa8;
    object->vtable5 = &DAT_142d77fc8;
    return object;
}
}   // namespace f4m_1411c9180

// @f4 0x1411c9210
namespace f4m_1411c9210 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d77eb0;
extern char DAT_142d77ed0;
extern char DAT_142d77ef0;
extern char DAT_142d77f10;

void FUN_1411c8ee0(Part* part);
void FUN_1411c8e20(Part* part);
void FUN_1411c8d60(Part* part);
void FUN_1411c8ca0(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_1411c9210(Request* object)
{
    FUN_1411c8ee0(&object->part_00);
    FUN_1411c8e20(&object->part_08);
    FUN_1411c8d60(&object->part_10);
    FUN_1411c8ca0(&object->part_18);
    object->part_00.vtable = &DAT_142d77eb0;
    object->part_08.vtable = &DAT_142d77ed0;
    object->part_10.vtable = &DAT_142d77ef0;
    object->part_18.vtable = &DAT_142d77f10;
    return object;
}
}   // namespace f4m_1411c9210

// @f4 0x1411c9290
namespace f4m_1411c9290 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9290

// @f4 0x1411c92e0
namespace f4m_1411c92e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c92e0

// @f4 0x1411c9330
namespace f4m_1411c9330 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9330

// @f4 0x1411c9380
namespace f4m_1411c9380 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9380

// @f4 0x1411c93d0
namespace f4m_1411c93d0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindFlankCover;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1411c93d0

// @f4 0x1411c9420
namespace f4m_1411c9420 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatChangePositionPathController;
class CombatObjectBase;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase > {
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
class AutoRegisterCreator<CombatChangePositionPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatChangePositionPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9420

// @f4 0x1411c9470
namespace f4m_1411c9470 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatFindCoverPathSpeedController;
class CombatObjectBase;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase > {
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
class AutoRegisterCreator<CombatFindCoverPathSpeedController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatFindCoverPathSpeedController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9470

// @f4 0x1411c94c0
namespace f4m_1411c94c0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411c94c0

// @f4 0x1411c9510
namespace f4m_1411c9510 {
// Template arguments of the factory (names from the RTTI of its vtable).
class CombatPath;
class CombatObjectBase;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
template <class T> class CombatSharedPathT;
template <class G, class S> class CombatPathRequestGeneric;
template <class P, class R, class D> class CombatPathT;

// Creates a Derived object as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator {
};

// The creator registry for one key type.  src: RTTI
template <class Key, class Base, uint32_t N>
class BSTCreateFactoryManager {
public:
    static BSTCreateFactoryManager* GetSingleton();

    uint64_t unk00;
    uint8_t factories;  // 0x08: the key -> factory map
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 0x200> CombatObjectFactoryManager;

CombatObjectFactoryManager* FUN_140879650();
void FUN_14087d810(void* map, const uint32_t& key, const void* const& factory);

template <>
inline CombatObjectFactoryManager* CombatObjectFactoryManager::GetSingleton()
{
    return FUN_140879650();
}

// A creator that adds itself to the factory manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(const uint32_t& key);
    virtual ~AutoRegisterFactory();
};

template <class Creator, class Manager>
AutoRegisterFactory<Creator, Manager>::AutoRegisterFactory(const uint32_t& key)
{
    const void* factory = this;
    FUN_14087d810(&Manager::GetSingleton()->factories, key, factory);
}

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> CombatPathFindFlankCover;

// src: RTTI (vtable of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<...FindFlankCover...>, CombatObjectBase>, ...>)
template AutoRegisterFactory<BSTDerivedCreator<CombatPathFindFlankCover, CombatObjectBase>, CombatObjectFactoryManager>::AutoRegisterFactory(
    const uint32_t& key);
}   // namespace f4m_1411c9510

// @f4 0x1411c9560
namespace f4m_1411c9560 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411c9560

// @f4 0x1411c95b0
namespace f4m_1411c95b0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411c95b0

// @f4 0x1411c9600
namespace f4m_1411c9600 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindFlankCover;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1411c9600

// @f4 0x1411c9650
namespace f4m_1411c9650 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatChangePositionPathController;
class CombatObjectBase;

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
AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411c9650

// @f4 0x1411c96a0
namespace f4m_1411c96a0 {
// Forward declarations for callees // src: PDB 1.10.155
struct BSTFactoryManager { // src: PDB 1.10.155
    char pad_0[8];
    void* Factories; // offset 8
};

extern "C" BSTFactoryManager* __fastcall FUN_140879650(void); // QInstance // src: PDB 1.10.155
extern "C" void __fastcall FUN_14087d810(void* factories, unsigned int* identifier, void** creator); // SetAtImpl // src: PDB 1.10.155

extern const unsigned char DAT_142d77b90[]; // vftable

// AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>,
//                     BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> constructor // src: PDB 1.10.155
struct AutoRegisterFactory_1411c96a0 {
    const void* __vftable;
};

AutoRegisterFactory_1411c96a0* __fastcall FUN_1411c96a0(
    AutoRegisterFactory_1411c96a0* pThis,
    unsigned int* aIdentifier) // src: PDB 1.10.155
{
    pThis->__vftable = (const void*)DAT_142d77b90;
    AutoRegisterFactory_1411c96a0* thisa = pThis;
    BSTFactoryManager* pManager = FUN_140879650();
    FUN_14087d810(&pManager->Factories, aIdentifier, (void**)&thisa);
    return pThis;
}
}   // namespace f4m_1411c96a0

// @f4 0x1411c96f0
namespace f4m_1411c96f0 {
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1411c96f0

// @f4 0x1411c97b0
namespace f4m_1411c97b0 {
extern const uint8_t DAT_142d77c38;
extern const uint8_t DAT_142d77c78;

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
Factory* FUN_1411c97b0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d77c38;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d77c78;
    return factory;
}
}   // namespace f4m_1411c97b0

// @f4 0x1411c9870
namespace f4m_1411c9870 {
void FUN_141b10d00(void*);

void* FUN_1411c9870(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_1411c9870

// @f4 0x1411c9920
namespace f4m_1411c9920 {
void FUN_141b10d00(void*);

void* FUN_1411c9920(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_1411c9920

// @f4 0x1411c9980
namespace f4m_1411c9980 {
void FUN_1411cabd0(void* apThis);

void* FUN_1411c9980(void* apThis)
{
	FUN_1411cabd0(apThis);
	return apThis;
}
}   // namespace f4m_1411c9980

// @f4 0x1411c99a0
namespace f4m_1411c99a0 {
// src: PC_PDB_2019 0x1411c99a0 (CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatActorHitEvent const>
// constructor, Game/AI/Combat/CombatBehaviorUseCover.cpp)

class CombatDelegateBase;

class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    template <class Behavior, class Event>
    friend class CombatBehaviorEventSink;
};

struct CombatGroup
{
    char pad00[0x68];
    CombatEventSource* pEventSource;  // 68
};

class CombatBehaviorThread
{
public:
    char pad000[0x158];
    CombatGroup* pCombatGroup;  // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;  // the running combat behavior thread

class CombatPtr
{
public:
    CombatPtr* FUN_1409b3c00(CombatBehaviorThread* thread, void* object);

    void* pThread;
    void* pObject;
};

class CombatDelegateBase
{
public:
    CombatPtr Ptr;  // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, Event&);  // 10
};

extern unsigned int DAT_145a594e4;  // CombatActorHitEvent's combat event ID

class CombatActorHitEvent;

template <class Behavior, class Event>
class CombatBehaviorEventSink
{
public:
    CombatBehaviorEventSink();

    static void EvalBehaviorFunction(const CombatPtr& arPtr, const Event& arEvent);
};

class CombatBehavior
{
};

class CombatBehaviorCover
{
};

class CombatBehaviorAttackFromCover : public CombatBehavior, public CombatBehaviorCover,
                                      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>
{
};

template <class Behavior, class Event>
CombatBehaviorEventSink<Behavior, Event>::CombatBehaviorEventSink()
{
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    CombatDelegate<Event> delegate;
    delegate.Ptr.FUN_1409b3c00(thread, static_cast<Behavior*>(this));
    delegate.pFunction = &EvalBehaviorFunction;
    thread->pCombatGroup->pEventSource->Register(DAT_145a594e4, delegate);
}

template CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>::CombatBehaviorEventSink();
}   // namespace f4m_1411c99a0

// @f4 0x1411c9a20
namespace f4m_1411c9a20 {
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
extern int DAT_145a5c970;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_1411d0dd0();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_1411c9a20(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_1411d0dd0;
    FUN_14087a350(context->manager->target, DAT_145a5c970, &request);
    return object;
}
}   // namespace f4m_1411c9a20

// @f4 0x1411c9aa0
namespace f4m_1411c9aa0 {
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
extern int DAT_145a5c970;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_1411d0e20();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_1411c9aa0(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_1411d0e20;
    FUN_14087a350(context->manager->target, DAT_145a5c970, &request);
    return object;
}
}   // namespace f4m_1411c9aa0

// @f4 0x1411c9bd0
namespace f4m_1411c9bd0 {
void FUN_1411cabd0(void* apThis);

void* FUN_1411c9bd0(void* apThis)
{
	FUN_1411cabd0(apThis);
	return apThis;
}
}   // namespace f4m_1411c9bd0

// @f4 0x1411c9bf0
namespace f4m_1411c9bf0 {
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

extern void* DAT_142d792b8[];
void FUN_1410cb900();

Object* FUN_1411c9bf0(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d792b8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1411c9bf0

// @f4 0x1411c9c40
namespace f4m_1411c9c40 {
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

extern void* DAT_142d79378[];
void FUN_1410cb900();

Object* FUN_1411c9c40(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d79378;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1411c9c40

// @f4 0x1411c9c90
namespace f4m_1411c9c90 {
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

extern void* DAT_142d79258[];
void FUN_1410cb900();

Object* FUN_1411c9c90(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d79258;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1411c9c90

// @f4 0x1411c9ce0
namespace f4m_1411c9ce0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78598[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9ce0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9ce0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d78598;
    return this;
}
}   // namespace f4m_1411c9ce0

// @f4 0x1411c9d10
namespace f4m_1411c9d10 {
class CombatBehaviorContextCover {};

struct CoverConditionNode;
typedef bool (CombatBehaviorContextCover::*CoverPredicate)();

struct CoverConditionNode
{
    const void* vtable;
    CoverConditionNode* parent;
    CoverConditionNode* sibling;
    void* behavior;
    uint64_t nodeState;
    CoverPredicate predicate;

    CoverConditionNode* FUN_1411c9d10(const CoverPredicate& condition);
};

extern const void* const DAT_142d78ad8[];
void FUN_1410cb900(CoverConditionNode* node);

CoverConditionNode* CoverConditionNode::FUN_1411c9d10(const CoverPredicate& condition)
{
    FUN_1410cb900(this);
    vtable = DAT_142d78ad8;
    predicate = condition;
    return this;
}
}   // namespace f4m_1411c9d10

// @f4 0x1411c9d50
namespace f4m_1411c9d50 {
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
extern void* DAT_142d791f8[];

Object* FUN_1411c9d50(Object* apThis, Source* apOther)
{
	FUN_1410cb900(apThis, apOther);
	apThis->pVtable = DAT_142d791f8;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411c9d50

// @f4 0x1411c9d90
namespace f4m_1411c9d90 {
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
extern void* DAT_142d78838[];

Object* FUN_1411c9d90(Object* apThis, Source* apOther)
{
	FUN_1410cb900(apThis, apOther);
	apThis->pVtable = DAT_142d78838;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411c9d90

// @f4 0x1411c9dd0
namespace f4m_1411c9dd0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d788f8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9dd0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9dd0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d788f8;
    return this;
}
}   // namespace f4m_1411c9dd0

// @f4 0x1411c9e00
namespace f4m_1411c9e00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78d18[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9e00();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9e00()
{
    FUN_1410cb900(this);
    vftable = DAT_142d78d18;
    return this;
}
}   // namespace f4m_1411c9e00

// @f4 0x1411c9e30
namespace f4m_1411c9e30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d789b8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9e30();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9e30()
{
    FUN_1410cb900(this);
    vftable = DAT_142d789b8;
    return this;
}
}   // namespace f4m_1411c9e30

// @f4 0x1411c9e60
namespace f4m_1411c9e60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78a78[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9e60();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9e60()
{
    FUN_1410cb900(this);
    vftable = DAT_142d78a78;
    return this;
}
}   // namespace f4m_1411c9e60

// @f4 0x1411c9e90
namespace f4m_1411c9e90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78c58[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9e90();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9e90()
{
    FUN_1410cb900(this);
    vftable = DAT_142d78c58;
    return this;
}
}   // namespace f4m_1411c9e90

// @f4 0x1411c9ec0
namespace f4m_1411c9ec0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79198[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9ec0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9ec0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d79198;
    return this;
}
}   // namespace f4m_1411c9ec0

// @f4 0x1411c9ef0
namespace f4m_1411c9ef0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d790d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9ef0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9ef0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d790d8;
    return this;
}
}   // namespace f4m_1411c9ef0

// @f4 0x1411c9f20
namespace f4m_1411c9f20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78f58[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9f20();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9f20()
{
    FUN_1410cb900(this);
    vftable = DAT_142d78f58;
    return this;
}
}   // namespace f4m_1411c9f20

// @f4 0x1411c9f50
namespace f4m_1411c9f50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78e98[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9f50();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9f50()
{
    FUN_1410cb900(this);
    vftable = DAT_142d78e98;
    return this;
}
}   // namespace f4m_1411c9f50

// @f4 0x1411c9f80
namespace f4m_1411c9f80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78dd8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9f80();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9f80()
{
    FUN_1410cb900(this);
    vftable = DAT_142d78dd8;
    return this;
}
}   // namespace f4m_1411c9f80

// @f4 0x1411c9fb0
namespace f4m_1411c9fb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79018[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9fb0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9fb0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d79018;
    return this;
}
}   // namespace f4m_1411c9fb0

// @f4 0x1411c9fe0
namespace f4m_1411c9fe0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78658[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411c9fe0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411c9fe0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d78658;
    return this;
}
}   // namespace f4m_1411c9fe0
