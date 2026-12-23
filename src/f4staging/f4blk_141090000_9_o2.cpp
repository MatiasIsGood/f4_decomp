// src/f4staging/f4blk_141090000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x141099000
namespace f4m_141099000 {
class Class141099000;

extern char DAT_142d64620;
extern char DAT_142d64640;
extern void* FUN_140879650(Class141099000*, void*);
extern void FUN_14087d810(void*, void*, Class141099000**);

// Stand-in for the registered factory object (Q5 flagged until include/ has the class).
class Class141099000 {
public:
    void* vtbl;              // +0x00
};

void* FUN_141099000(Class141099000* self, void* a2)
{
    self->vtbl = &DAT_142d64620;
    Class141099000* tmp = self;
    void* r = FUN_140879650(self, a2);
    FUN_14087d810((char*)r + 8, a2, &tmp);
    self->vtbl = &DAT_142d64640;
    return self;
}
}   // namespace f4m_141099000

// @f4 0x141099050
namespace f4m_141099050 {
class CombatObjectBase;
class CombatPath;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationActor;
template <class Path>
class CombatSharedPathT;
template <class Goal, class Search>
class CombatPathRequestGeneric;
template <class Shared, class Request, class Destination>
class CombatPathT;
template <class Derived, class Base>
struct BSTDerivedCreator;

// Keeps the factories of one object family by id.  src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager {
public:
    typedef Key KeyType;
    typedef Base BaseType;

    // The id-to-factory table.
    struct Table {
        void FUN_14087d810(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140879650();

    void* unk00;
    Table factories;
};

// A factory that adds itself to its manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const typename Manager::KeyType& key)
    {
        void* self = this;
        Manager::FUN_140879650()->factories.FUN_14087d810(key, self);
    }

    virtual typename Manager::BaseType* Create() = 0;
};

// The self-registering factory of one concrete type.  src: RTTI
template <class Type, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Type, typename Manager::BaseType>, Manager> {
public:
    AutoRegisterCreator(const typename Manager::KeyType& key);

    virtual typename Manager::BaseType* Create();
};

// src: RTTI (the two vtables this constructor installs)
template <class Type, class Manager>
AutoRegisterCreator<Type, Manager>::AutoRegisterCreator(const typename Manager::KeyType& key)
    : AutoRegisterFactory<BSTDerivedCreator<Type, typename Manager::BaseType>, Manager>(key)
{
}

template AutoRegisterCreator<
    CombatPathT<CombatSharedPathT<CombatPath>,
                CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>,
                CombatPathDestinationActor>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >::AutoRegisterCreator(const uint32_t& key);
}   // namespace f4m_141099050

// @f4 0x1410990a0
namespace f4m_1410990a0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindTargetLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410990a0

// @f4 0x1410990f0
namespace f4m_1410990f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindTargetLocation;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410990f0

// @f4 0x141099140
namespace f4m_141099140 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d64408[];
extern const void* const DAT_142d64428[];

struct FixedString141099140 {
    const char* data;
};

struct FactoryManager141099140 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager141099140* FUN_14028a410();
// Register a creator under a name.
void FUN_14028ab10(void* factories, const FixedString141099140& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141099140 {
    const void* const* vftable;

    AutoRegisterCreator141099140* FUN_141099140(const FixedString141099140& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141099140* AutoRegisterCreator141099140::FUN_141099140(const FixedString141099140& name)
{
    vftable = DAT_142d64408;
    void* self = this;
    FUN_14028ab10(FUN_14028a410()->factories, name, self);
    vftable = DAT_142d64428;
    return this;
}
}   // namespace f4m_141099140

// @f4 0x141099190
namespace f4m_141099190 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetLocation;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetLocation, CombatObjectBase > {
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
class AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141099190

// @f4 0x1410991e0
namespace f4m_1410991e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetLocationSearch;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase > {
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
class AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410991e0

// @f4 0x141099230
namespace f4m_141099230 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetLocationSearchResult;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase > {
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
class AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141099230

// @f4 0x141099280
namespace f4m_141099280 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindTargetLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141099280

// @f4 0x1410992d0
namespace f4m_1410992d0 {
class CombatObjectBase;
class CombatPath;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationActor;
template <class Path>
class CombatSharedPathT;
template <class Goal, class Search>
class CombatPathRequestGeneric;
template <class Shared, class Request, class Destination>
class CombatPathT;
template <class Derived, class Base>
struct BSTDerivedCreator;

// Keeps the factories of one object family by id.  src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager {
public:
    typedef Key KeyType;
    typedef Base BaseType;

    // The id-to-factory table.
    struct Table {
        void FUN_14087d810(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140879650();

    void* unk00;
    Table factories;
};

// A factory that adds itself to its manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const typename Manager::KeyType& key)
    {
        void* self = this;
        Manager::FUN_140879650()->factories.FUN_14087d810(key, self);
    }

    virtual typename Manager::BaseType* Create() = 0;
};

// src: RTTI (the vtable this constructor installs)
template AutoRegisterFactory<
    BSTDerivedCreator<
        CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationActor>,
        CombatObjectBase>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >::AutoRegisterFactory(const uint32_t& key);
}   // namespace f4m_1410992d0

// @f4 0x141099320
namespace f4m_141099320 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindTargetLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141099320

// @f4 0x141099370
namespace f4m_141099370 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindTargetLocation;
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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141099370

// @f4 0x1410993c0
namespace f4m_1410993c0 {
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
class BSPathingRequest;

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,
    CombatPathingSearchPolicyStandard> FindTargetLocationRequest;

template <class Derived, class Base>
struct BSTDerivedCreator {};

struct PathingFactoryMap;
typedef BSTDerivedCreator<FindTargetLocationRequest, BSPathingRequest> FindTargetLocationCreator;

template <class Product, int BucketCount>
class BSTSmartPointerPathingFactoryManager;

typedef BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> PathingFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory;

typedef AutoRegisterFactory<FindTargetLocationCreator, PathingFactoryManager> FindTargetLocationFactory;

struct PathingFactoryMap
{
    void FUN_14028ab10(const uint32_t& key, FindTargetLocationFactory* const& factory);
};

template <class Product, int BucketCount>
class BSTSmartPointerPathingFactoryManager
{
public:
    const void* dispatch;
    PathingFactoryMap factories;

    static BSTSmartPointerPathingFactoryManager* FUN_14028a410();
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::FUN_14028a410()->factories.FUN_14028ab10(key, this);
    }

    AutoRegisterFactory* FUN_1410993c0(const uint32_t& key);
};

template <>
FindTargetLocationFactory* FindTargetLocationFactory::FUN_1410993c0(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_1410993c0

// @f4 0x141099410
namespace f4m_141099410 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetLocation;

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
AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141099410

// @f4 0x141099460
namespace f4m_141099460 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetLocationSearch;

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
AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141099460

// @f4 0x1410994b0
namespace f4m_1410994b0 {
class CombatTargetLocationSearchResult;
class CombatObjectBase;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t   unk00;
    CreatorMap creators; // 0x08
};

BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512>* FUN_140879650();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& id);
    virtual ~AutoRegisterFactory();
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>,
                            BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > SearchResultCreator;

void FUN_14087d810(CreatorMap* creators, const uint32_t& id, SearchResultCreator** creator);

// Registers this creator with the combat object factory under the given id.
template <>
SearchResultCreator::AutoRegisterFactory(const uint32_t& id)
{
    AutoRegisterFactory* self = this;
    FUN_14087d810(&FUN_140879650()->creators, id, &self);
}
}   // namespace f4m_1410994b0

// @f4 0x141099500
namespace f4m_141099500 {
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_141099500

// @f4 0x1410995c0
namespace f4m_1410995c0 {
extern const uint8_t DAT_142d64408;
extern const uint8_t DAT_142d64448;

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
Factory* FUN_1410995c0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d64408;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d64448;
    return factory;
}
}   // namespace f4m_1410995c0

// @f4 0x141099680
namespace f4m_141099680 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,uint>>: a BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>.
class BSTTupleFloatUintScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatUintScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatUintScrapArray* BSTTupleFloatUintScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTTuple<float,uint>) */);
    return this;
}
}   // namespace f4m_141099680

// @f4 0x1410996f0
namespace f4m_1410996f0 {
void FUN_141b10d00(void* apThis);

void** FUN_1410996f0(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1410996f0

// @f4 0x141099720
namespace f4m_141099720 {
void FUN_141b10d00(void* apThis);

void** FUN_141099720(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141099720

// @f4 0x141099750
namespace f4m_141099750 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>
class BSTTupleFloatUintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatUintScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatUintScrapBSTArray* BSTTupleFloatUintScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTTuple<float,uint>) */);
    return this;
}
}   // namespace f4m_141099750

// @f4 0x1410997c0
namespace f4m_1410997c0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1410997c0: construct the array allocator and base, then return it.
void* FUN_1410997c0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410997c0

// @f4 0x1410997e0
namespace f4m_1410997e0 {
// Constructs the element count of a BSTArray (sets it to zero).
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

// Stand-in: two pointers and a count, followed by an array count block at +0x18.
struct Stand1410997e0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase unk18;

    Stand1410997e0* FUN_1410997e0();
};

Stand1410997e0* Stand1410997e0::FUN_1410997e0()
{
    unk00 = 0;
    unk08 = 0;
    unk10 = 0;
    FUN_141b10d00(&unk18);
    return this;
}
}   // namespace f4m_1410997e0

// @f4 0x141099810
namespace f4m_141099810 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141099810: construct the array allocator and base, then return it.
void* FUN_141099810(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141099810

// @f4 0x141099830
namespace f4m_141099830 {
void FUN_141b10d00(void* apThis);

void** FUN_141099830(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141099830

// @f4 0x141099b20
namespace f4m_141099b20 {
// src: PC_PDB_2019 0x141099b20 (Game/AI/Combat/CombatTargetMap.cpp)

class CombatPathBuilder;
class CombatNavmeshSearch;

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced to what the search setup reads)
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool CheckSearch(CombatNavmeshSearch* apSearch);   // 08 (reasoned name)

};

// src: PC_PDB_2019 (CombatNavmeshSearch, reduced)
class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char m_unk008[0x170 - 0x8];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 170
    char m_unk178[0x1c8 - 0x178];
    int eState;                                                                          // 1c8 (reasoned name)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindTargetLocation, reduced)
class CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicyFindTargetLocation() : pSearch(0), pTargetMap(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;   // 00 (reasoned names)
    char m_unk08[0x28 - 0x08];
    void* pTargetMap;               // 28
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard, reduced)
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pFirst(0), pSecond(0), usCount(0), usStep(1), bDone(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pFirst;            // 00 (reasoned names)
    void* pSecond;           // 08
    unsigned short usCount;  // 10
    unsigned short usStep;   // 12
    bool bDone;              // 14
};

// src: PC_PDB_2019
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw();
    virtual ~CombatNavmeshSearchT();
};

template <class GoalPolicy, class SearchPolicy>
CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw()
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->CheckSearch(this))
        eState = 2;
    GoalPolicy::Setup(this);
    SearchPolicy::Setup(this);
}

template CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
}   // namespace f4m_141099b20

// @f4 0x141099bc0
namespace f4m_141099bc0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141099a60(ConstructedObject* object);

extern const char DAT_142d64d98;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141099bc0(ConstructedObject* object)
{
    FUN_141099a60(object);
    object->vtable = &DAT_142d64d98;
    return object;
}
}   // namespace f4m_141099bc0

// @f4 0x141099bf0
namespace f4m_141099bf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d64c98[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141099bf0();
};
// Base class constructor.
void FUN_1411e5170(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141099bf0()
{
    FUN_1411e5170(this);
    vftable = DAT_142d64c98;
    return this;
}
}   // namespace f4m_141099bf0

// @f4 0x141099c60
namespace f4m_141099c60 {
extern "C" long DAT_145c08e70;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_142d79a04;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(DAT_142d79a04) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(DAT_145c08da0), radius(DAT_142d79a04) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141099c60
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace f4m_141099c60

// @f4 0x141099d30
namespace f4m_141099d30 {
extern "C" long DAT_145c08e70;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_142d79a04;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(DAT_142d79a04) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(DAT_145c08da0), radius(DAT_142d79a04) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141099d30
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace f4m_141099d30

// @f4 0x141099e00
namespace f4m_141099e00 {
extern "C" long DAT_145c08e70;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_142d79a04;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(DAT_142d79a04) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(DAT_145c08da0), radius(DAT_142d79a04) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141099e00
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace f4m_141099e00

// @f4 0x141099ed0
namespace f4m_141099ed0 {
extern "C" long DAT_145c08e70;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_142d79a04;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; Range2_b r28; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0), unk48(0x10000), unk4c(false) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t unk48;
    bool unk4c;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(DAT_142d79a04) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(DAT_145c08da0), radius(DAT_142d79a04) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141099ed0
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace f4m_141099ed0

// @f4 0x141099fb0
namespace f4m_141099fb0 {
extern "C" void FUN_1411ed6e0(void* self);
extern "C" void* DAT_142d647b8;

struct Cls_141099fb0 {
    uint8_t unk00[0x168];
    uint64_t unk168;
    uint64_t unk170;
    uint16_t unk178;
    uint8_t unk17a[6];
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint8_t unk18c[4];
    void* unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
};

struct RefCounted_141099fb0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Param2_141099fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12[6];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    void* unk28;
};

struct Param3_141099fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Cls_141099fb0* FUN_141099fb0(Cls_141099fb0* self, Param2_141099fb0* a2, Param3_141099fb0* a3)
{
    FUN_1411ed6e0(self);
    *reinterpret_cast<void**>(self) = &DAT_142d647b8;
    self->unk168 = a2->unk00;
    self->unk170 = a2->unk08;
    self->unk178 = a2->unk10;
    self->unk180 = a2->unk18;
    self->unk184 = a2->unk1c;
    self->unk188 = a2->unk20;
    self->unk190 = a2->unk28;
    void* rax = a2->unk28;
    if (rax != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_141099fb0*>(rax)->refCount);
    }
    self->unk190 = rax;
    self->unk198 = a3->unk00;
    self->unk1a0 = a3->unk08;
    self->unk1a8 = a3->unk10;
    return self;
}
}   // namespace f4m_141099fb0
